#include <stdexcept>
/**
 * @page copyright
 * Copyright(c) 2020-present, Odysseas Georgoudis & quill contributors.
 * Distributed under the MIT License (http://opensource.org/licenses/MIT)
 */

#pragma once

#include "quill/bundled/fmt/format.h"
#include "quill/core/Attributes.h"
#include "quill/core/Common.h"
#include "quill/core/QuillError.h"
#include "quill/core/TimeUtilities.h"

#include <array>
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <ctime>
#include <map>
#include <string>
#include <utility>
#include <vector>

QUILL_BEGIN_NAMESPACE

namespace detail
{
/**
 * A class that converts a timestamp to a string based on the given format.
 * It works exactly the same as strftime() but it caches the string on it's creation
 * and only modifies the parts of the string that need to change.
 * This is much more efficient than calling strftime as we just need to calculate the different
 * between the cached and the requested timestamp and modify our preformatted string.
 *
 * 1) We take a format string eg "%Y-%m-%dT%H:%M:%SZ".
 * 2) We split it into several parts (_initial_parts) where we separate the time modifiers.
 * e.g "%Y-%m-%dT", "%H", ":", "%M", ":", "%S", Z".
 * 3) We cache the current timestamp and current h/m/s in seconds and on each part above
 * we call strftime() and we create a preformatted string.
 * 4) While calling stftime in 3) we can manually check for any time modifiers and store
 * their index in the final pre-formatted string.
 * 5) Next time we want to calculate the timestamp we will just calculate the difference
 * in seconds between the current and the cache timestamp.
 * Then we add this value to the cached seconds and then convert the seconds
 * to hh::mm::ss and replace in our pre-formatted string using the stored indexes.
 * 6) We re-calculate the pre-formatted string every midnight and noon.
 */
class StringFromTime
{
public:
  /***/
  QUILL_ATTRIBUTE_COLD void init(std::string timestamp_format, Timezone timezone)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /***/
  QUILL_NODISCARD QUILL_ATTRIBUTE_HOT std::string const& format_timestamp(time_t timestamp)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /***/
  QUILL_NODISCARD static size_t _find_unescaped_modifier(std::string const& timestamp_format,
                                                         std::string const& modifier) noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /***/
  QUILL_NODISCARD static bool _is_escaped_percent(std::string const& timestamp_format, size_t percent_pos) noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}

protected:
  enum class format_type : uint8_t
  {
    H,
    M,
    S,
    I,
    k,
    l,
    s
  };

  /***/
  QUILL_ATTRIBUTE_COLD void _populate_initial_parts(std::string timestamp_format)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /***/
  void _populate_pre_formatted_string_and_cached_indexes(time_t timestamp)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /***/
  std::pair<std::string, std::string> static _split_timestamp_format_once(std::string& timestamp_format)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /***/
  QUILL_NODISCARD static std::vector<char> _safe_strftime(char const* format_string, time_t timestamp, Timezone timezone)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /***/
  static void _replace_unescaped_modifier(std::string& str, std::string const& old_value, std::string const& new_value)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /***/
  QUILL_NODISCARD static time_t _nearest_quarter_hour_timestamp(time_t timestamp) noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /***/
  QUILL_NODISCARD static time_t _next_quarter_hour_timestamp(time_t timestamp) noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /***/
  QUILL_NODISCARD static time_t _next_noon_or_midnight_timestamp(time_t timestamp) noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /***/
  QUILL_NODISCARD static size_t _decimal_width(time_t timestamp) noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}

private:
  /** Contains the timestamp_format broken down into parts. We call use those parts to
   * create a pre-formatted string */
  std::vector<std::string> _initial_parts;

  /** Contains stored indexes of the _pre_formatted_ts for each format time modifier*/
  std::vector<std::pair<size_t, format_type>> _cached_indexes;

  /** The format request format of the timestamp. This can be slightly modified in constructor so we store it. */
  std::string _timestamp_format;

  /** The pre-formatted timestamp string */
  std::string _pre_formatted_ts;

  /** This is only used only when we fallback to strftime */
  std::string _fallback_formatted;

  /** The timestamp of the next noon, or midnight, we use this to resync */
  time_t _next_recalculation_timestamp{0};

  /** The timestamp of value of our pre-formated string */
  time_t _cached_timestamp{0};

  /** The seconds of hh:mm:ss of the pre-formatted string this is after using gmtime or localtime on cached_timestamp */
  uint32_t _cached_seconds{0};

  /** Previous time components for change detection */
  uint32_t _prev_hours{0};
  uint32_t _prev_minutes{0};
  uint32_t _prev_seconds{0};

  /** gmtime or localtime */
  Timezone _time_zone{Timezone::GmtTime};
  size_t _cached_epoch_seconds_width{0};
};
} // namespace detail

QUILL_END_NAMESPACE
