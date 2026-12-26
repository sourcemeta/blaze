#include <sourcemeta/core/preprocessor.h>
#include <sourcemeta/core/regex.h>
#include <sourcemeta/core/unicode.h>

#include "ecma262.h"
#include "iregexp.h"
#include "permissive.h"

#include <pcre2.h> // pcre2_*, PCRE2_*

#include <bit>          // std::popcount
#include <cassert>      // assert
#include <charconv>     // std::from_chars
#include <cstddef>      // std::size_t
#include <cstdint>      // std::uint32_t, std::uint64_t
#include <cstring>      // std::memcpy
#include <limits>       // std::numeric_limits
#include <regex>        // std::regex, std::smatch, std::cmatch,
                        // std::regex_match
#include <string>       // std::string
#include <string_view>  // std::string_view
#include <system_error> // std::errc
#include <variant>      // std::holds_alternative, std::get_if

namespace sourcemeta::core {

namespace {

auto compile_pcre2(const std::string &pattern, const std::uint32_t options)
    -> std::optional<Regex> {
  int pcre2_error_code{0};
  PCRE2_SIZE pcre2_error_offset{0};
  pcre2_code *pcre2_regex_raw{pcre2_compile(
      reinterpret_cast<PCRE2_SPTR>(pattern.c_str()), pattern.size(), options,
      &pcre2_error_code, &pcre2_error_offset, nullptr)};
  if (pcre2_regex_raw == nullptr) {
    return std::nullopt;
  }

  std::shared_ptr<pcre2_code> pcre2_regex{pcre2_regex_raw, pcre2_code_free};
  pcre2_jit_compile(pcre2_regex.get(), PCRE2_JIT_COMPLETE);
  return RegexTypePCRE2{std::shared_ptr<void>(pcre2_regex)};
}

auto to_match_result(const bool matched) -> RegexMatchResult {
  return matched ? RegexMatchResult::Match : RegexMatchResult::NoMatch;
}

// An ECMA-262 dot matches any code point but a line feed, a carriage return,
// a line separator, or a paragraph separator, the last two of which take three
// bytes in UTF-8. Answers how many bytes the one at the given index takes, if
// there is one there
auto line_terminator_length(const std::string_view value,
                            const std::size_t index) -> std::size_t {
  if (value[index] == '\n' || value[index] == '\r') {
    return 1;
  }

  if (static_cast<unsigned char>(value[index]) == 0xE2 &&
      index + 2 < value.size() &&
      static_cast<unsigned char>(value[index + 1]) == 0x80 &&
      (static_cast<unsigned char>(value[index + 2]) == 0xA8 ||
       static_cast<unsigned char>(value[index + 2]) == 0xA9)) {
    return 3;
  }

  return 0;
}

auto contains_other_than_line_terminators(const std::string_view value)
    -> bool {
  std::size_t index{0};
  while (index < value.size()) {
    const auto length{line_terminator_length(value, index)};
    if (length == 0) {
      return true;
    }

    index += length;
  }

  return false;
}

constexpr std::uint64_t LOW_BITS{0x0101010101010101ULL};
constexpr std::uint64_t HIGH_BITS{0x8080808080808080ULL};

// A byte of a word equals another when subtracting from their difference
// borrows, which also flags the byte right after a genuine match, and that is
// harmless when only asking whether the word has a match at all. The separators
// are only ever flagged by the byte they all start with
auto may_hold_line_terminator(const std::uint64_t word) -> bool {
  const auto line_feeds{word ^ (LOW_BITS * '\n')};
  const auto carriage_returns{word ^ (LOW_BITS * '\r')};
  const auto leads{word ^ (LOW_BITS * 0xE2)};
  const auto matches{((line_feeds - LOW_BITS) & ~line_feeds) |
                     ((carriage_returns - LOW_BITS) & ~carriage_returns) |
                     ((leads - LOW_BITS) & ~leads)};
  return (matches & HIGH_BITS) != 0;
}

// The bytes left at the end of a subject fill the low end of a word and the
// rest stays zero, which is neither a line terminator nor a byte that starts
// one or that continues a code point
auto load_partial_word(const std::string_view value, const std::size_t position)
    -> std::uint64_t {
  std::uint64_t word{0};
  for (std::size_t offset = 0; position + offset < value.size(); ++offset) {
    word |= static_cast<std::uint64_t>(
                static_cast<unsigned char>(value[position + offset]))
            << (8U * offset);
  }

  return word;
}

auto contains_line_terminator(const std::string_view value) -> bool {
  const auto size{value.size()};
  std::size_t position{0};
  for (; position + 8 <= size; position += 8) {
    std::uint64_t word{0};
    std::memcpy(&word, value.data() + position, 8);
    if (may_hold_line_terminator(word)) {
      for (std::size_t offset = 0; offset < 8; ++offset) {
        if (line_terminator_length(value, position + offset) > 0) {
          return true;
        }
      }
    }
  }

  if (position == size ||
      !may_hold_line_terminator(load_partial_word(value, position))) {
    return false;
  }

  for (; position < size; ++position) {
    if (line_terminator_length(value, position) > 0) {
      return true;
    }
  }

  return false;
}

// Counts code points in the same pass that looks for line terminators, giving
// up once the count goes past the maximum
auto code_points_without_line_terminators(const std::string_view value,
                                          const std::size_t maximum)
    -> std::optional<std::size_t> {
  const auto size{value.size()};
  std::size_t code_points{0};
  std::size_t position{0};
  for (; position + 8 <= size; position += 8) {
    std::uint64_t word{0};
    std::memcpy(&word, value.data() + position, 8);
    if (may_hold_line_terminator(word)) {
      for (std::size_t offset = 0; offset < 8; ++offset) {
        if (line_terminator_length(value, position + offset) > 0) {
          return std::nullopt;
        }
      }
    }

    // A continuation byte has its highest bit set and the one below it clear,
    // and every other byte starts a code point
    const auto continuations{word & ~(word << 1U) & HIGH_BITS};
    code_points += 8 - static_cast<std::size_t>(std::popcount(continuations));
    if (code_points > maximum) {
      return std::nullopt;
    }
  }

  for (; position < size; ++position) {
    if (line_terminator_length(value, position) > 0) {
      return std::nullopt;
    }

    if (!is_utf8_continuation(static_cast<unsigned char>(value[position]))) {
      code_points += 1;
    }
  }

  if (code_points > maximum) {
    return std::nullopt;
  }

  return code_points;
}

// ECMA-262 "." matches a single code point, not a single byte, so the bounds
// are compared against the number of code points
SOURCEMETA_NOINLINE auto matches_range(const RegexTypeRange &range,
                                       const std::string_view value) -> bool {
  const auto size{value.size()};
  // A code point takes between one and four bytes, so the byte length alone
  // often settles the bounds, leaving only the line terminators to look for
  const auto fewest_code_points{(size + 3) / 4};
  if (size < range.first || fewest_code_points > range.second) {
    return false;
  }

  if (size <= range.second && fewest_code_points >= range.first) {
    return !contains_line_terminator(value);
  }

  const auto code_points{
      code_points_without_line_terminators(value, range.second)};
  return code_points.has_value() && code_points.value() >= range.first;
}

// Only a definite no match is a verdict. Every other way of not matching
// leaves the question open, so a matching resource that runs out, now or in a
// future release of the engine, never reads as an answer the engine never gave
auto classify_pcre2_result(const int match_result) -> RegexMatchResult {
  if (match_result >= 0) {
    return RegexMatchResult::Match;
  }

  return match_result == PCRE2_ERROR_NOMATCH ? RegexMatchResult::NoMatch
                                             : RegexMatchResult::Exhausted;
}

// The just-in-time path answers from a machine stack of a fixed size, so a
// quantifier over a group runs out of frames on a subject that the interpretive
// path, which grows them on the heap, still reaches a verdict on. It also
// declines outright when there is no compiled code to run, which is how an
// expression that the code generator turned down arrives here. Which of the two
// the engine took is no business of a caller, so the answer must not depend on
// it. This stays out of line so that reaching a verdict costs what it did
// before there was anywhere else to go
SOURCEMETA_NOINLINE auto
matches_pcre2_failure(pcre2_code *regex, const std::string_view value,
                      pcre2_match_data *match_data, const int match_result)
    -> RegexMatchResult {
  assert(match_result < 0);
  if (match_result != PCRE2_ERROR_JIT_STACKLIMIT &&
      match_result != PCRE2_ERROR_JIT_BADOPTION) {
    return classify_pcre2_result(match_result);
  }

  return classify_pcre2_result(pcre2_match(
      regex, reinterpret_cast<PCRE2_SPTR>(value.data()), value.size(), 0,
      PCRE2_NO_UTF_CHECK | PCRE2_NO_JIT, match_data, nullptr));
}

// The room an overflow needs is reported back through the length, which stays
// unset when the substitution ran out of memory for something else. Only the
// former can be retried, as the latter would size the buffer from a sentinel
auto overflow_was_reported(const int substitute_result,
                           const PCRE2_SIZE result_size) -> bool {
  return substitute_result == PCRE2_ERROR_NOMEMORY &&
         result_size != PCRE2_UNSET;
}

auto substitute_pcre2(pcre2_code *regex, const std::string_view subject,
                      const std::string_view replacement,
                      const std::uint32_t options, std::string &result) -> int {
  // A replacement that only shortens the subject fits on the first attempt,
  // and anything longer reports what it needs rather than truncating
  result.assign(subject.size() + 1, '\0');
  PCRE2_SIZE result_size{result.size()};
  int substitute_result{pcre2_substitute(
      regex, reinterpret_cast<PCRE2_SPTR>(subject.data()), subject.size(), 0,
      options, nullptr, nullptr,
      reinterpret_cast<PCRE2_SPTR>(replacement.data()), replacement.size(),
      reinterpret_cast<PCRE2_UCHAR *>(result.data()), &result_size)};

  if (overflow_was_reported(substitute_result, result_size)) {
    result.resize(result_size);
    result_size = result.size();
    substitute_result = pcre2_substitute(
        regex, reinterpret_cast<PCRE2_SPTR>(subject.data()), subject.size(), 0,
        options, nullptr, nullptr,
        reinterpret_cast<PCRE2_SPTR>(replacement.data()), replacement.size(),
        reinterpret_cast<PCRE2_UCHAR *>(result.data()), &result_size);
  }

  if (substitute_result >= 0) {
    result.resize(result_size);
  }

  return substitute_result;
}

auto run_pcre2_match(const RegexTypePCRE2 &regex, const std::string_view value,
                     pcre2_match_data *match_data) -> RegexMatchResult {
  auto *pcre2_code_ptr{static_cast<pcre2_code *>(regex.code.get())};
  // An empty view is allowed to carry no pointer at all, and the entry point
  // taken below is the one that does not substitute a readable one of its own
  static constexpr PCRE2_UCHAR EMPTY_SUBJECT{0};
  const PCRE2_SPTR subject{value.empty()
                               ? &EMPTY_SUBJECT
                               : reinterpret_cast<PCRE2_SPTR>(value.data())};
  // This enters the engine past the argument checks and the bookkeeping that
  // the general entry point performs before handing over to the same code,
  // which costs more than reaching a verdict does on a short subject. What
  // those checks establish holds here by construction rather than by
  // inspection: the expression was compiled for complete matching and for
  // input that may not be well formed, the subject comes with a length, the
  // only option asked for is one of the few that carry over, and the start
  // offset is within the subject. A null context still selects the built-in
  // default limits, which guarantee that pathological patterns applied to
  // adversarial inputs terminate
  const int match_result{pcre2_jit_match(pcre2_code_ptr, subject, value.size(),
                                         0, PCRE2_NO_UTF_CHECK, match_data,
                                         nullptr)};
  if (match_result >= 0) {
    return RegexMatchResult::Match;
  }

  return matches_pcre2_failure(pcre2_code_ptr, value, match_data, match_result);
}

SOURCEMETA_NOINLINE auto matches_pcre2(const RegexTypePCRE2 &regex,
                                       const std::string_view value)
    -> RegexMatchResult {
  // Allocated once per thread and reused across calls to avoid
  // allocating every time. It is intentionally never freed, as
  // releasing it on thread exit would make matching unsafe during the
  // destruction of other objects with thread storage duration
  thread_local pcre2_match_data *match_data{
      pcre2_match_data_create(1, nullptr)};
  // Reaching a verdict needs somewhere to record it, and the entry point the
  // match is made through takes the caller's word for having one where the
  // general one checks. Running out of memory for it leaves the question open,
  // the same way that running out of any other matching resource does
  if (match_data == nullptr) [[unlikely]] {
    return RegexMatchResult::Exhausted;
  }

  return run_pcre2_match(regex, value, match_data);
}

} // namespace

auto to_regex(const std::string_view pattern, const RegexDialect dialect,
              const bool optimise_for_match) -> std::optional<Regex> {
  if (dialect != RegexDialect::Permissive) {
    const auto translated{
        translate_iregexp(pattern, dialect == RegexDialect::IRegexp)};
    if (!translated.has_value()) {
      return std::nullopt;
    }

    // Grouping in RFC 9485 carries no capturing semantics, as matching is
    // strictly Boolean, so capturing is disabled altogether
    return compile_pcre2(translated.value(), PCRE2_UTF | PCRE2_UCP |
                                                 PCRE2_NO_AUTO_CAPTURE |
                                                 PCRE2_MATCH_INVALID_UTF);
  }

  // These forms answer whether a subject matches without consulting an engine,
  // but they cannot report what a match covered, so rewriting a subject with
  // one is impossible and they are skipped when the caller needs that
  if (optimise_for_match) {
    if (pattern == ".*" || pattern == "(.*)" || pattern == "[\\s\\S]*" ||
        pattern == "^[\\s\\S]*$") {
      return RegexTypeNoop{};
    }

    if (pattern == ".+" || pattern == ".") {
      return RegexTypeNonEmpty{};
    }

    // Anchored at both ends, a dot has to match every code point of the
    // subject, so these are only a bound on its length
    if (pattern == "^.*$" || pattern == "^(.*)$") {
      return RegexTypeRange{0, std::numeric_limits<std::size_t>::max()};
    }

    if (pattern == "^.+$" || pattern == "^(.+)$") {
      return RegexTypeRange{1, std::numeric_limits<std::size_t>::max()};
    }

    const char *const pattern_data{pattern.empty() ? "" : pattern.data()};

    const std::regex prefix_regex{R"(^\^([a-zA-Z0-9-_/@]+)(\.\*)?)"};
    std::cmatch matches_prefix;
    if (std::regex_match(pattern_data, pattern_data + pattern.size(),
                         matches_prefix, prefix_regex)) {
      return RegexTypePrefix{matches_prefix[1].str()};
    }

    const std::regex range_regex{R"(^\^\.\{(\d+),(\d+)\}\$$)"};
    std::cmatch matches_range;
    if (std::regex_match(pattern_data, pattern_data + pattern.size(),
                         matches_range, range_regex)) {
      const auto minimum_string = matches_range[1].str();
      const auto maximum_string = matches_range[2].str();
      std::size_t minimum{};
      std::size_t maximum{};
      const auto minimum_result = std::from_chars(
          minimum_string.data(), minimum_string.data() + minimum_string.size(),
          minimum);
      const auto maximum_result = std::from_chars(
          maximum_string.data(), maximum_string.data() + maximum_string.size(),
          maximum);
      if (minimum_result.ec != std::errc{} ||
          maximum_result.ec != std::errc{}) {
        return std::nullopt;
      }

      // ECMA-262 defines "numbers out of order in {} quantifier" as a
      // SyntaxError, so such a pattern is not a valid regular expression
      if (minimum > maximum) {
        return std::nullopt;
      }

      return RegexTypeRange{minimum, maximum};
    }
  }

  const auto translated{translate_permissive(std::string{pattern})};
  if (!translated.has_value()) {
    return std::nullopt;
  }

  // Capturing groups are kept enabled so that ECMA-262 numbered
  // backreferences like (a)\1 compile and match, at a small tracking cost
  return compile_pcre2(translated.value(),
                       PCRE2_UTF | PCRE2_UCP | PCRE2_DOLLAR_ENDONLY |
                           PCRE2_NEVER_BACKSLASH_C | PCRE2_MATCH_INVALID_UTF |
                           PCRE2_ALLOW_EMPTY_CLASS);
}

// Clang reads an exhaustive switch as carrying an arm for the value that never
// arrives, which this fold closes by labelling as the default the one arm that
// leaves the switch for the answer below it, so every compiler answers a value
// no enumerator names the same way. The directives sit at file scope, since one
// inside a function takes a region nothing reaches
#if defined(__clang__)
#define SOURCEMETA_CORE_REGEX_LEAVING_CASE(value) default:
#else
#define SOURCEMETA_CORE_REGEX_LEAVING_CASE(value) case value:
#endif

auto matches(const Regex &regex, const std::string_view value)
    -> RegexMatchResult {
  switch (static_cast<RegexIndex>(regex.index())) {
    SOURCEMETA_CORE_REGEX_LEAVING_CASE(RegexIndex::Noop)
    break;
    case RegexIndex::Prefix:
      return to_match_result(
          value.starts_with(*std::get_if<RegexTypePrefix>(&regex)));
    case RegexIndex::NonEmpty:
      return to_match_result(contains_other_than_line_terminators(value));
    case RegexIndex::Range:
      return to_match_result(
          matches_range(*std::get_if<RegexTypeRange>(&regex), value));
    case RegexIndex::PCRE2:
      return matches_pcre2(*std::get_if<RegexTypePCRE2>(&regex), value);
  }

  return RegexMatchResult::Match;
}

#undef SOURCEMETA_CORE_REGEX_LEAVING_CASE

auto replace_all(const Regex &regex, const std::string_view subject,
                 const std::string_view replacement)
    -> std::optional<std::string> {
  assert(std::holds_alternative<RegexTypePCRE2>(regex));
  const RegexTypePCRE2 *pcre2_regex{std::get_if<RegexTypePCRE2>(&regex)};
  auto *pcre2_code_ptr{static_cast<pcre2_code *>(pcre2_regex->code.get())};

  constexpr std::uint32_t REPLACE_OPTIONS{
      PCRE2_SUBSTITUTE_GLOBAL | PCRE2_SUBSTITUTE_LITERAL |
      PCRE2_SUBSTITUTE_OVERFLOW_LENGTH | PCRE2_NO_UTF_CHECK};

  std::string result;
  auto substitute_result{substitute_pcre2(pcre2_code_ptr, subject, replacement,
                                          REPLACE_OPTIONS, result)};
  if (substitute_result == PCRE2_ERROR_JIT_STACKLIMIT) {
    substitute_result =
        substitute_pcre2(pcre2_code_ptr, subject, replacement,
                         REPLACE_OPTIONS | PCRE2_NO_JIT, result);
  }

  // Exhausting a matching resource leaves what to rewrite unknown, which keeps
  // this consistent with how matching treats the same condition
  if (substitute_result < 0) {
    return std::nullopt;
  }

  return result;
}

auto matches_if_valid(const std::string_view pattern,
                      const std::string_view value, const RegexDialect dialect)
    -> std::optional<RegexMatchResult> {
  const auto regex{to_regex(pattern, dialect)};
  if (!regex.has_value()) {
    return std::nullopt;
  }

  return matches(regex.value(), value);
}

auto is_regex_ecma(const std::string_view pattern) -> bool {
  return is_ecma262_pattern(pattern);
}

} // namespace sourcemeta::core
