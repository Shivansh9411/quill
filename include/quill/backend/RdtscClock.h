#include <stdexcept>
#include <cstdlib>
/**
 * @page copyright
 * Copyright(c) 2020-present, Odysseas Georgoudis & quill contributors.
 * Distributed under the MIT License (http://opensource.org/licenses/MIT)
 */

#pragma once

#include "quill/core/Attributes.h"
#include "quill/core/ChronoTimeUtils.h"
#include "quill/core/Common.h"
#include "quill/core/Rdtsc.h"

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <limits>
#include <vector>

QUILL_BEGIN_NAMESPACE

namespace detail
{

#if defined(_WIN32) && defined(_MSC_VER) && !defined(__GNUC__)
  #pragma warning(push)
  #pragma warning(disable : 4324)
#endif

/**
 * Converts tsc ticks to nanoseconds since epoch
 */
class RdtscClock
{
public:
  /**
   * A static class that calculates the rdtsc ticks per second
   */
  class RdtscTicks
  {
  public:
    QUILL_NODISCARD QUILL_EXPORT static RdtscTicks& instance()
    {
    __builtin_trap() /* STUB: not implemented */;
}

    /***/
    QUILL_NODISCARD double ns_per_tick() const noexcept {
    __builtin_trap() /* STUB: not implemented */;
}

  private:
    /**
     * Constructor
     */
    RdtscTicks()
    {
    __builtin_trap() /* STUB: not implemented */;
}

    double _ns_per_tick{0};
  };

  /***/
  explicit RdtscClock(std::chrono::nanoseconds resync_interval)
    : _ns_per_tick(RdtscTicks::instance().ns_per_tick())
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Reconfigures the resync interval and publishes a fresh clock snapshot.
   * This is a single-backend-writer operation and may run concurrently with
   * time_since_epoch_safe().
   */
  void reconfigure(std::chrono::nanoseconds resync_interval) noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /***/
  uint64_t time_since_epoch(uint64_t rdtsc_value) const noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /***/
  uint64_t time_since_epoch_safe(uint64_t rdtsc_value) const noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /***/
  bool resync(uint32_t lag) const noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /***/
  double nanoseconds_per_tick() const noexcept {
    __builtin_trap() /* STUB: not implemented */;
}

protected:
  struct BaseTimeTsc
  {
    BaseTimeTsc() = default;
    std::atomic<int64_t> base_time{0}; /**< Get the initial base time in nanoseconds from epoch */
    std::atomic<uint64_t> base_tsc{0}; /**< Get the initial base tsc time */
  };

  /***/
  QUILL_NODISCARD static uint64_t _fast_average(uint64_t x, uint64_t y) noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}

protected:
  static constexpr uint32_t resync_lag_cycles{50'000};
  mutable int64_t _resync_interval_ticks{0};
  int64_t _resync_interval_original{0}; /**< stores the initial interval value as as if we fail to resync we increase the timer */
  double _ns_per_tick{0};

  alignas(QUILL_CACHE_LINE_ALIGNED) mutable std::atomic<uint32_t> _version{0};
  mutable std::array<BaseTimeTsc, 2> _base{};
};

#if defined(_WIN32) && defined(_MSC_VER) && !defined(__GNUC__)
  #pragma warning(pop)
#endif

} // namespace detail

QUILL_END_NAMESPACE
