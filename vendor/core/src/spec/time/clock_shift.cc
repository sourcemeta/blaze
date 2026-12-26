#include <sourcemeta/core/time.h>

#include <algorithm> // std::min
#include <chrono> // std::chrono::system_clock, std::chrono::seconds, std::chrono::duration_cast

namespace {

using Clock = std::chrono::system_clock;

// A second must be a whole number of ticks, so that a span of seconds converts
// to ticks exactly, piece by piece, and the clock's widest span in seconds is a
// division rather than a multiplication that overflows
static_assert(Clock::period::num == 1);

// The widest span, in whole seconds, that the clock can hold as ticks, which
// must be positive for a shift to make progress
constexpr auto LIMIT{
    std::chrono::duration_cast<std::chrono::seconds>(Clock::duration::max())};
static_assert(LIMIT > std::chrono::seconds::zero());

} // namespace

namespace sourcemeta::core {

// A span can exceed what the clock counts in ticks while the instant it leads
// to is still one the clock holds, such as a long span from an instant before
// the epoch, so the span is applied in pieces the clock can hold until it is
// used up or the shift saturates
auto clock_shift_backward(const std::chrono::system_clock::time_point time,
                          const std::chrono::seconds span) noexcept
    -> std::chrono::system_clock::time_point {
  auto result{time};
  auto remaining{span};
  while (remaining > std::chrono::seconds::zero()) {
    const auto piece{std::min(remaining, LIMIT)};
    const auto ticks{std::chrono::duration_cast<Clock::duration>(piece)};
    if (result.time_since_epoch() < Clock::duration::min() + ticks) {
      return Clock::time_point{Clock::duration::min()};
    }

    result -= ticks;
    remaining -= piece;
  }

  return result;
}

auto clock_shift_forward(const std::chrono::system_clock::time_point time,
                         const std::chrono::seconds span) noexcept
    -> std::chrono::system_clock::time_point {
  auto result{time};
  auto remaining{span};
  while (remaining > std::chrono::seconds::zero()) {
    const auto piece{std::min(remaining, LIMIT)};
    const auto ticks{std::chrono::duration_cast<Clock::duration>(piece)};
    if (result.time_since_epoch() > Clock::duration::max() - ticks) {
      return Clock::time_point{Clock::duration::max()};
    }

    result += ticks;
    remaining -= piece;
  }

  return result;
}

} // namespace sourcemeta::core
