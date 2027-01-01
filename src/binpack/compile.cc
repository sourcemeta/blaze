#include <sourcemeta/blaze/alterschema.h>
#include <sourcemeta/blaze/binpack.h>
#include <sourcemeta/blaze/canonicalizer.h>
#include <sourcemeta/core/json.h>
#include <sourcemeta/core/jsonpointer.h>
#include <sourcemeta/core/jsonschema.h>
#include <sourcemeta/core/numeric.h>

#include <cassert>     // assert
#include <map>         // std::map
#include <optional>    // std::optional, std::nullopt
#include <set>         // std::set
#include <string>      // std::string
#include <string_view> // std::string_view
#include <type_traits> // std::true_type
#include <utility>     // std::pair
#include <vector>      // std::vector

namespace {

constexpr auto ENCODING_V1{"tag:sourcemeta.com,2024:jsonbinpack/encoding/v1"};

auto make_encoding_resolver(const sourcemeta::core::SchemaResolver &fallback)
    -> auto {
  return [&fallback](std::string_view identifier)
             -> sourcemeta::core::SchemaResolverResult {
    if (identifier == ENCODING_V1) {
      static const auto SCHEMA{sourcemeta::core::parse_json(R"JSON({
        "$id": "tag:sourcemeta.com,2024:jsonbinpack/encoding/v1",
        "$schema": "https://json-schema.org/draft/2020-12/schema",
        "$vocabulary": {
          "https://json-schema.org/draft/2020-12/vocab/core": true,
          "tag:sourcemeta.com,2024:jsonbinpack/encoding/v1": true
        }
      })JSON")};
      return SCHEMA;
    }

    return fallback(identifier);
  };
}

auto make_encoding(sourcemeta::core::JSON &document,
                   const std::string &encoding,
                   const sourcemeta::core::JSON &options) -> void {
  document.into_object();
  document.assign("$schema", sourcemeta::core::JSON{ENCODING_V1});
  document.assign("binpackEncoding", sourcemeta::core::JSON{encoding});
  document.assign("binpackOptions", options);
}

/// The container the graph form lifts every subschema into, and the reference
/// that names one of its entries
constexpr auto GRAPH_CONTAINER{"$defs"};
constexpr auto GRAPH_ENTRY_PREFIX{"#/$defs/"};

/// Which entry a reference names, if it names one at all
auto referenced_entry(const sourcemeta::core::JSON &reference)
    -> std::optional<std::string_view> {
  if (!reference.is_string()) {
    return std::nullopt;
  }

  const std::string_view target{reference.to_string()};
  if (!target.starts_with(GRAPH_ENTRY_PREFIX)) {
    return std::nullopt;
  }

  return target.substr(std::string_view{GRAPH_ENTRY_PREFIX}.size());
}

/// Which entry a subschema is an edge to, if it is one at all. An edge is a
/// reference and nothing else, which is what tells it apart from a subschema
/// that merely states one
auto graph_entry_of(const sourcemeta::core::JSON &schema)
    -> std::optional<std::string_view> {
  if (!schema.is_object() || schema.size() != 1) {
    return std::nullopt;
  }

  const auto *reference{schema.try_at("$ref")};
  if (reference == nullptr) {
    return std::nullopt;
  }

  return referenced_entry(*reference);
}

/// Whether anything within the given value refers to the given entry. Only what
/// a reference is written under counts, so a string that merely reads like one
/// is not one, and neither is a schema asking for that string. A reference
/// carrying more beside it counts even though no edge is shaped that way, and
/// so does a schema asking for the object a reference is written as, since
/// nothing here tells those apart: answering wider than the truth keeps an
/// entry where it stands, which is the direction that cannot go wrong
auto names_entry(const sourcemeta::core::JSON &value,
                 const std::string_view entry) -> bool {
  if (value.is_array()) {
    for (const auto &item : value.as_array()) {
      if (names_entry(item, entry)) {
        return true;
      }
    }

    return false;
  }

  if (!value.is_object()) {
    return false;
  }

  const auto *reference{value.try_at("$ref")};
  if (reference != nullptr && referenced_entry(*reference) == entry) {
    return true;
  }

  for (const auto &member : value.as_object()) {
    if (names_entry(member.second, entry)) {
      return true;
    }
  }

  return false;
}

/// The entries that are reachable from themselves. Putting one of those back
/// where it is named would never end, so those alone stay in the container
auto recursive_entries(const sourcemeta::core::JSON &container)
    -> std::set<std::string_view> {
  std::map<std::string_view, std::set<std::string_view>> reaching;
  for (const auto &entry : container.as_object()) {
    for (const auto &other : container.as_object()) {
      if (names_entry(entry.second, other.first)) {
        reaching[entry.first].insert(other.first);
      }
    }
  }

  for (const auto &through : container.as_object()) {
    for (auto &from : reaching) {
      if (!from.second.contains(through.first)) {
        continue;
      }

      const auto beyond{reaching.find(through.first)};
      if (beyond != reaching.cend()) {
        from.second.insert(beyond->second.cbegin(), beyond->second.cend());
      }
    }
  }

  std::set<std::string_view> result;
  for (const auto &from : reaching) {
    if (from.second.contains(from.first)) {
      result.insert(from.first);
    }
  }

  return result;
}

/// Put the body of every entry back where an edge names it, for one level of
/// the graph. An edge is a subschema with nothing else in it, so no two of them
/// sit inside one another and the sites can all be written in one go
auto inline_graph_entries(sourcemeta::core::JSON &schema,
                          const sourcemeta::core::SchemaWalker &walker,
                          const sourcemeta::core::SchemaResolver &resolver,
                          const std::string_view default_dialect,
                          const std::set<std::string_view> &recursive) -> bool {
  const sourcemeta::core::SchemaFrame frame{
      sourcemeta::core::SchemaFrame::Mode::Locations, schema, walker, resolver,
      default_dialect};

  std::vector<std::pair<sourcemeta::core::Pointer, std::string_view>> sites;
  frame.for_each_subschema(
      [&schema, &recursive, &sites](
          const sourcemeta::core::SchemaFrame::Location &location) -> void {
        const auto entry{
            graph_entry_of(sourcemeta::core::get(schema, location.pointer))};
        if (entry.has_value() && !recursive.contains(entry.value())) {
          sites.emplace_back(sourcemeta::core::to_pointer(location.pointer),
                             entry.value());
        }
      });

  // An edge whose entry is not there is left alone, and saying so is what ends
  // the loop above: reporting the site instead would have it ask again forever
  const auto &container{schema.at(GRAPH_CONTAINER)};
  auto inlined{false};
  for (const auto &site : sites) {
    const auto *body{container.try_at(std::string{site.second})};
    if (body == nullptr) {
      continue;
    }

    sourcemeta::core::set(schema, site.first, *body);
    inlined = true;
  }

  return inlined;
}

/// Read the graph form back as the nesting it was lifted out of. The mappers
/// below read a schema where it stands, and the graph states every shape once
/// in a container of its own with a reference in its place, so nothing of what
/// they read is where they look for it
auto inline_graph(sourcemeta::core::JSON &schema,
                  const sourcemeta::core::SchemaWalker &walker,
                  const sourcemeta::core::SchemaResolver &resolver,
                  const std::string_view default_dialect) -> void {
  if (!schema.is_object() || !schema.defines(GRAPH_CONTAINER) ||
      !schema.at(GRAPH_CONTAINER).is_object()) {
    return;
  }

  const auto recursive{recursive_entries(schema.at(GRAPH_CONTAINER))};
  auto inlining{true};
  while (inlining) {
    inlining = inline_graph_entries(schema, walker, resolver, default_dialect,
                                    recursive);
  }

  for (const auto &entry : schema.at(GRAPH_CONTAINER).as_object()) {
    if (!recursive.contains(entry.first)) {
      continue;
    }

    return;
  }

  schema.erase(GRAPH_CONTAINER);

  // What the graph wraps its one entry in says nothing of its own, so what the
  // entry holds stands for the document once the edge is gone
  if (!schema.defines("allOf") || !schema.at("allOf").is_array() ||
      schema.at("allOf").size() != 1 || !schema.at("allOf").at(0).is_object()) {
    return;
  }

  auto body{schema.at("allOf").at(0)};
  schema.erase("allOf");
  for (const auto &member : body.as_object()) {
    if (!schema.defines(member.first)) {
      schema.assign(member.first, member.second);
    }
  }
}

auto transformer_callback_noop(
    [[maybe_unused]] const sourcemeta::core::Pointer &pointer,
    [[maybe_unused]] const std::string_view name,
    [[maybe_unused]] const std::string_view message,
    [[maybe_unused]] const sourcemeta::blaze::SchemaTransformRule::Result
        &result,
    [[maybe_unused]] const bool applied) -> void {
  assert(applied);
}

} // namespace

namespace sourcemeta::blaze {

auto binpack_canonicalize(sourcemeta::core::JSON &schema,
                          const sourcemeta::core::SchemaWalker &walker,
                          const sourcemeta::core::SchemaResolver &resolver,
                          const std::string_view default_dialect) -> void {
  sourcemeta::blaze::canonicalize(
      schema, walker, make_encoding_resolver(resolver), default_dialect);
  inline_graph(schema, walker, make_encoding_resolver(resolver),
               default_dialect);
}

#include "mapper/enum_8_bit.h"
#include "mapper/enum_8_bit_top_level.h"
#include "mapper/enum_arbitrary.h"
#include "mapper/enum_singleton.h"
#include "mapper/integer_bounded_8_bit.h"
#include "mapper/integer_bounded_greater_than_8_bit.h"
#include "mapper/integer_bounded_multiplier_8_bit.h"
#include "mapper/integer_bounded_multiplier_greater_than_8_bit.h"
#include "mapper/integer_lower_bound.h"
#include "mapper/integer_lower_bound_multiplier.h"
#include "mapper/integer_unbound.h"
#include "mapper/integer_unbound_multiplier.h"
#include "mapper/integer_upper_bound.h"
#include "mapper/integer_upper_bound_multiplier.h"
#include "mapper/number_arbitrary.h"

auto binpack_compile(sourcemeta::core::JSON &schema,
                     const sourcemeta::core::SchemaWalker &walker,
                     const sourcemeta::core::SchemaResolver &resolver,
                     const std::string_view default_dialect) -> void {
  sourcemeta::blaze::binpack_canonicalize(schema, walker, resolver,
                                          default_dialect);

  sourcemeta::blaze::SchemaTransformer mapper;

  // Enums
  mapper.add<Enum8Bit>();
  mapper.add<Enum8BitTopLevel>();
  mapper.add<EnumArbitrary>();
  mapper.add<EnumSingleton>();

  // Integers
  mapper.add<IntegerBounded8Bit>();
  mapper.add<IntegerBoundedMultiplier8Bit>();
  mapper.add<IntegerBoundedGreaterThan8Bit>();
  mapper.add<IntegerBoundedMultiplierGreaterThan8Bit>();
  mapper.add<IntegerLowerBound>();
  mapper.add<IntegerLowerBoundMultiplier>();
  mapper.add<IntegerUpperBound>();
  mapper.add<IntegerUpperBoundMultiplier>();
  mapper.add<IntegerUnbound>();
  mapper.add<IntegerUnboundMultiplier>();

  // Numbers
  mapper.add<NumberArbitrary>();

  [[maybe_unused]] const auto mapper_result =
      mapper.apply(schema, walker, make_encoding_resolver(resolver),
                   transformer_callback_noop, default_dialect);
  assert(mapper_result.first);

  // The "any" encoding is always the last resort
  const auto *declared{schema.is_object() ? schema.try_at("$schema") : nullptr};
  const auto dialect{declared != nullptr && declared->is_string()
                         ? declared->to_string()
                         : std::string_view{}};
  if (dialect.empty() || dialect != ENCODING_V1) {
    make_encoding(schema, "ANY_PACKED_TYPE_TAG_BYTE_PREFIX",
                  sourcemeta::core::JSON::make_object());
  }
}

} // namespace sourcemeta::blaze
