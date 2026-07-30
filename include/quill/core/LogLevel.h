#include <stdexcept>
#include <cstdlib>
/**
 * @page copyright
 * Copyright(c) 2020-present, Odysseas Georgoudis & quill contributors.
 * Distributed under the MIT License (http://opensource.org/licenses/MIT)
 */

#pragma once

#include "quill/core/Attributes.h"
#include "quill/core/QuillError.h"

#include <cctype>
#include <cstdint>
#include <string>
#include <string_view>

QUILL_BEGIN_NAMESPACE

QUILL_BEGIN_EXPORT

/**
 * Log level enum.
 *
 * The TraceL* levels form a trace-only verbosity band:
 * - TraceL3 is the most detailed trace level
 * - TraceL2 is the middle trace level
 * - TraceL1 is the least detailed trace level
 */
enum class LogLevel : uint8_t
{
  TraceL3,
  TraceL2,
  TraceL1,
  Debug,
  Info,
  Notice,
  Warning,
  Error,
  Critical,
  Backtrace, /**< This is only used for backtrace logging. Should not be set by the user. */
  None
};

inline constexpr size_t LogLevelCount = 11;

QUILL_END_EXPORT

namespace detail
{
QUILL_NODISCARD QUILL_ATTRIBUTE_HOT inline std::string_view log_level_to_string(LogLevel log_level,
                                                                                std::string const* log_levels_strings,
                                                                                size_t log_levels_strings_size)
{
    __builtin_trap() /* STUB: not implemented */;
}
} // namespace detail

QUILL_BEGIN_EXPORT

/**
 * Converts a string to a LogLevel enum value
 * @param log_level the log level string to convert
 * "tracel3", "tracel2", "tracel1", "debug", "info", "notice", "warning" (or "warn"),
 * "error" (or "err"), "critical", "backtrace", "none"
 * TraceL3 is the most detailed trace level, while TraceL1 is the least detailed trace level.
 * @return the corresponding LogLevel enum value
 */
QUILL_NODISCARD LogLevel inline loglevel_from_string(std::string log_level)
{
    __builtin_trap() /* STUB: not implemented */;
}

QUILL_END_EXPORT

QUILL_END_NAMESPACE
