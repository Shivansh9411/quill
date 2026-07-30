#include <stdexcept>
#include <cstdlib>
/**
 * @page copyright
 * Copyright(c) 2020-present, Odysseas Georgoudis & quill contributors.
 * Distributed under the MIT License (http://opensource.org/licenses/MIT)
 */

#pragma once

#include "quill/core/Attributes.h"
#include "quill/core/LogLevel.h"
#include "quill/sinks/Sink.h"

#include <array>
#include <cstdint>
#include <limits>
#include <string>
#include <string_view>
#include <vector>

#include <android/log.h>

QUILL_BEGIN_NAMESPACE

QUILL_BEGIN_EXPORT

/**
 * @brief Holds the configuration options for the AndroidSink.
 *
 * This configuration class allows you to set various parameters that determine how log messages are
 * mapped and sent to the Android log system.
 */
class AndroidSinkConfig
{
public:
  /**
   * @brief Sets the tag that is prepended to every Android log message.
   * Typically, this is set to the program name.
   * @param tag The tag string.
   */
  QUILL_ATTRIBUTE_COLD void set_tag(std::string const& tag) {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * @brief Enables or disables message formatting.
   * If enabled, the log message will be formatted using the specified
   * PatternFormatter before being sent to the Android log system.
   * @param format_message Set to true to format the message; false otherwise.
   */
  QUILL_ATTRIBUTE_COLD void set_format_message(bool format_message)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * @brief Sets the mapping from quill log levels to Android log levels.
   * This mapping determines which Android log level is used for each quill log level.
   * @param mapping An array of LogLevelCount integers representing Android log levels, one per LogLevel value.
   */
  QUILL_ATTRIBUTE_COLD void set_log_level_mapping(std::array<int, LogLevelCount> mapping)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /** Getters **/
  QUILL_NODISCARD std::string const& tag() const noexcept {
    __builtin_trap() /* STUB: not implemented */;
}
  QUILL_NODISCARD bool should_format_message() const noexcept {
    __builtin_trap() /* STUB: not implemented */;
}
  QUILL_NODISCARD int get_android_level(quill::LogLevel level) const
  {
    __builtin_trap() /* STUB: not implemented */;
}

private:
  std::string _tag{"quill"};
  std::array<int, LogLevelCount> _log_level_mapping = {
    // Mapping from quill log levels to Android log levels:
    /* "TRACE_L3" */ ANDROID_LOG_VERBOSE, /* "TRACE_L2" */ ANDROID_LOG_VERBOSE,
    /* "TRACE_L1" */ ANDROID_LOG_VERBOSE, /* "DEBUG"    */ ANDROID_LOG_DEBUG,
    /* "INFO"     */ ANDROID_LOG_INFO,    /* "NOTICE"   */ ANDROID_LOG_INFO,
    /* "WARNING"  */ ANDROID_LOG_WARN,    /* "ERROR"    */ ANDROID_LOG_ERROR,
    /* "CRITICAL" */ ANDROID_LOG_FATAL,   /* "BACKTRACE"*/ ANDROID_LOG_INFO,
    /* "NONE"     */ ANDROID_LOG_INFO};
  bool _format_message{false};
};

/**
 * @brief A sink that writes log messages to the Android logging system (logcat).
 *
 * This sink leverages the Android log API to send log messages. It uses the configuration
 * provided via AndroidSinkConfig to determine how the messages are formatted and mapped.
 */
class AndroidSink : public quill::Sink
{
public:
  /**
   * @brief Constructs an AndroidSink with the given configuration.
   * @param config The configuration options for the AndroidSink. Defaults to a default-configured AndroidSinkConfig.
   */
  explicit AndroidSink(AndroidSinkConfig config = AndroidSinkConfig{}) : _config(std::move(config))
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /***/
  ~AndroidSink() override = default;

  /**
   * @brief Writes a formatted log message to the Android logging system.
   */
  void write_log(MacroMetadata const* /* log_metadata */, uint64_t /* log_timestamp */,
                 std::string_view /* thread_id */, std::string_view /* thread_name */,
                 std::string const& /* process_id */, std::string_view /* logger_name */, LogLevel log_level,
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
  AndroidSinkConfig _config;
};

QUILL_END_EXPORT

QUILL_END_NAMESPACE
