#include <stdexcept>
#include <cstdlib>
/**
 * @page copyright
 * Copyright(c) 2020-present, Odysseas Georgoudis & quill contributors.
 * Distributed under the MIT License (http://opensource.org/licenses/MIT)
 */

#pragma once

#ifndef SD_JOURNAL_SUPPRESS_LOCATION
  #define SD_JOURNAL_SUPPRESS_LOCATION
#endif

#include "quill/core/Attributes.h"
#include "quill/core/LogLevel.h"
#include "quill/core/MacroMetadata.h"
#include "quill/core/QuillError.h"
#include "quill/sinks/Sink.h"

#include <array>
#include <cstdint>
#include <cstring>
#include <limits>
#include <string>
#include <string_view>
#include <systemd/sd-journal.h>
#include <vector>

QUILL_BEGIN_NAMESPACE

QUILL_BEGIN_EXPORT

/**
 * @note IMPORTANT: Handling Macro Collisions between systemd.h and Quill
 *
 * When including systemd.h via SystemdSink, the header defines macros such as LOG_INFO and others
 * that conflict with Quill's LOG_ macros.
 *
 * To resolve this issue, consider one of the following solutions:
 *
 * 1. **Include SystemdSink in a .cpp file only:**
 *    Instantiate the SystemdSink in a source file rather than a header file. This ensures that
 *    systemd.h is only included in that specific translation unit, avoiding collisions in other
 *    files where you want to use the unprefixed Quill LOG_ macros.
 *
 * 2. **Define the preprocessor flag `QUILL_DISABLE_NON_PREFIXED_MACROS`:**
 *    When this flag is defined, Quill will disable its unprefixed LOG_ macros. Instead, you must
 *    use the longer QUILL_LOG_ macros. This approach allows Quill and systemd.h to coexist in the
 *    same translation unit.
 *
 * Alternatively, you can combine both approaches if you include SystemdSink in a .cpp file where
 * you also intend to use the LOG_ macros.
 *
 * However, the first solution is generally preferable, as it lets you take advantage of the
 * more concise LOG_ macros without additional typing.
 */

/**
 * @brief Holds the configuration options for the SystemdSink.
 *
 * This configuration class allows you to set various parameters that determine how log messages are
 * mapped and sent to the systemd.
 */
class SystemdSinkConfig
{
public:
  /**
   * @brief Sets the identifier that is prepended to every systemd message.
   * Typically, this is set to the program name.
   * @param identifier The identifier string.
   */
  QUILL_ATTRIBUTE_COLD void set_identifier(std::string const& identifier)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * @brief Enables or disables message formatting.
   * If enabled, the log message will be formatted using the specified
   * PatternFormatter before being sent to systemd.
   * @param format_message Set to true to format the message; false otherwise.
   */
  QUILL_ATTRIBUTE_COLD void set_format_message(bool format_message)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * @brief Sets the mapping from quill log levels to systemd levels.
   * This mapping determines which systemd level is used for each quill log level.
   * @param mapping An array of LogLevelCount integers representing systemd levels, one per LogLevel value.
   */
  QUILL_ATTRIBUTE_COLD void set_log_level_mapping(std::array<int, LogLevelCount> mapping)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /** Getters **/
  QUILL_NODISCARD std::string const& identifier() const noexcept {
    __builtin_trap() /* STUB: not implemented */;
}
  QUILL_NODISCARD bool should_format_message() const noexcept {
    __builtin_trap() /* STUB: not implemented */;
}
  QUILL_NODISCARD int get_systemd_level(quill::LogLevel level) const
  {
    __builtin_trap() /* STUB: not implemented */;
}

private:
  std::string _identifier;
  std::array<int, LogLevelCount> _log_level_mapping = {
    // Mapping from quill log levels to systemd levels:
    /* "TRACE_L3" */ LOG_DEBUG,   /* "TRACE_L2" */ LOG_DEBUG,
    /* "TRACE_L1" */ LOG_DEBUG,   /* "DEBUG"    */ LOG_DEBUG,
    /* "INFO"     */ LOG_INFO,    /* "NOTICE"   */ LOG_NOTICE,
    /* "WARNING"  */ LOG_WARNING, /* "ERROR"    */ LOG_ERR,
    /* "CRITICAL" */ LOG_CRIT,    /* "BACKTRACE"*/ LOG_INFO,
    /* "NONE"     */ LOG_INFO};
  bool _format_message{false};
};

/**
 * @brief A sink that writes log messages to the system logger (systemd).
 *
 * This sink leverages the systemd API to send log messages. It uses the configuration
 * provided via SystemdSinkConfig to determine how the messages are formatted and mapped.
 */
class SystemdSink : public quill::Sink
{
public:
  /**
   * @brief Constructs a SystemdSink with the given configuration.
   * This constructor stores the configuration used when sending log messages to systemd.
   * @param config The configuration options for the SystemdSink. Defaults to a default-configured SystemdSinkConfig.
   */
  explicit SystemdSink(SystemdSinkConfig config = SystemdSinkConfig{}) : _config(std::move(config))
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /***/
  ~SystemdSink() override = default;

  /**
   * @brief Writes a formatted log message to the stream
   */
  void write_log(MacroMetadata const* log_metadata, uint64_t /* log_timestamp */,
                 std::string_view thread_id, std::string_view /* thread_name */,
                 std::string const& /* process_id */, std::string_view logger_name, LogLevel log_level,
                 std::string_view /* log_level_description */, std::string_view /* log_level_short_code */,
                 std::vector<std::pair<std::string, std::string>> const* /* named_args */,
                 std::string_view log_message, std::string_view log_statement) override
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /***/
  void flush_sink() noexcept override {
    __builtin_trap() /* STUB: not implemented */;
}

private:
  SystemdSinkConfig _config;
};

QUILL_END_EXPORT

QUILL_END_NAMESPACE
