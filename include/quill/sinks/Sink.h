#include <stdexcept>
#include <cstdlib>
/**
 * @page copyright
 * Copyright(c) 2020-present, Odysseas Georgoudis & quill contributors.
 * Distributed under the MIT License (http://opensource.org/licenses/MIT)
 */

#pragma once

#include "quill/core/Attributes.h"
#include "quill/core/Common.h"
#include "quill/core/LogLevel.h"
#include "quill/core/PatternFormatterOptions.h"
#include "quill/core/QuillError.h"
#include "quill/core/Spinlock.h"
#include "quill/filters/Filter.h"

#include <algorithm>
#include <atomic>
#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

QUILL_BEGIN_NAMESPACE

namespace detail
{
class BackendWorker;
}

/** Forward Declarations **/
QUILL_BEGIN_EXPORT

class MacroMetadata;
class MetricMetadata;
class PatternFormatter;

QUILL_END_EXPORT

QUILL_BEGIN_EXPORT
/**
 * Base class for sinks
 */
class Sink
{
public:
  /**
   * Constructor
   * Uses the default pattern formatter
   */
  explicit Sink(std::optional<PatternFormatterOptions> override_pattern_formatter_options = std::nullopt)
    : _override_pattern_formatter_options(std::move(override_pattern_formatter_options))
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Destructor
   */
  virtual ~Sink() = default;

  Sink(Sink const&) = delete;
  Sink& operator=(Sink const&) = delete;

  /**
   * @brief Sets a log level filter on the sink.
   * @note Thread safe.
   * @param log_level The log level severity.
   */
  void set_log_level_filter(LogLevel log_level)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * @brief Returns the current log level filter set on the sink.
   * @note Thread safe.
   * @return The current log level filter.
   */
  QUILL_NODISCARD LogLevel get_log_level_filter() const noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * @brief Adds a new filter to the sink.
   * @note Thread safe.
   * @param filter Unique pointer to the filter instance.
   */
  void add_filter(std::unique_ptr<Filter> filter)
  {
    __builtin_trap() /* STUB: not implemented */;
}

protected:
  /**
   * @brief Logs a formatted log message to the sink.
   * @note Accessor for backend processing.
   * @param log_metadata Pointer to the macro metadata.
   * @param log_timestamp Timestamp of the log event.
   * @param thread_id ID of the thread.
   * @param thread_name Name of the thread.
   * @param process_id Process Id
   * @param logger_name Name of the logger.
   * @param log_level Log level of the message.
   * @param log_level_description Description of the log level.
   * @param log_level_short_code Short code representing the log level.
   * @param named_args Vector of key-value pairs of named args
   * @param log_message The log message.
   * @param log_statement The log statement.
   */
  QUILL_ATTRIBUTE_HOT virtual void write_log(
    MacroMetadata const* log_metadata, uint64_t log_timestamp, std::string_view thread_id,
    std::string_view thread_name, std::string const& process_id, std::string_view logger_name,
    LogLevel log_level, std::string_view log_level_description, std::string_view log_level_short_code,
    std::vector<std::pair<std::string, std::string>> const* named_args,
    std::string_view log_message, std::string_view log_statement) = 0;

  /**
   * @brief Publishes a metric sample to the sink.
   * @note Accessor for backend processing.
   *
   * The default implementation ignores metric events so existing log-only sinks do not need to
   * implement metrics support.
   */
  QUILL_ATTRIBUTE_HOT virtual void write_metric(MetricMetadata const* /* metric_metadata */,
                                                uint64_t /* log_timestamp */, std::string_view /* thread_id */,
                                                std::string_view /* thread_name */,
                                                std::string const& /* process_id */,
                                                std::string_view /* logger_name */, double /* value */)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * @brief Flushes the sink, synchronizing the associated sink with its controlled output sequence.
   */
  QUILL_ATTRIBUTE_HOT virtual void flush_sink() = 0;

  /**
   * @brief Flushes the sink with the reason for the backend flush request.
   */
  QUILL_ATTRIBUTE_HOT virtual void flush_sink(QUILL_MAYBE_UNUSED SinkFlushReason flush_reason)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * @brief Executes periodic tasks by the backend thread, providing an opportunity for the user
   * to perform custom tasks. For example, batch committing to a database, or any other
   * desired periodic operations.
   * @note It is recommended to avoid heavy operations within this function as it may affect performance of the backend thread.
   * @note In exception-enabled builds, exceptions are forwarded to the configured backend error notifier.
   */
  QUILL_ATTRIBUTE_HOT virtual void run_periodic_tasks() {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * @brief Applies all registered filters to the log record.
   * @note Called internally by the backend worker thread.
   * @param log_metadata Pointer to the macro metadata.
   * @param log_timestamp Timestamp of the log event.
   * @param thread_id ID of the thread.
   * @param thread_name Name of the thread.
   * @param logger_name Name of the logger.
   * @param log_level Log level of the message.
   * @param log_message The log message.
   * @param log_statement The log message.
   * @return True if the log record passes all filters, false otherwise.
   */
  QUILL_NODISCARD bool apply_all_filters(MacroMetadata const* log_metadata, uint64_t log_timestamp,
                                         std::string_view thread_id, std::string_view thread_name,
                                         std::string_view logger_name, LogLevel log_level,
                                         std::string_view log_message, std::string_view log_statement)
  {
    __builtin_trap() /* STUB: not implemented */;
}

private:
  friend class detail::BackendWorker;

  struct RegisteredFilter
  {
    RegisteredFilter(std::string filter_name_arg, std::unique_ptr<Filter> filter_arg)
      : filter_name(std::move(filter_name_arg)), filter(std::move(filter_arg))
    {
    __builtin_trap() /* STUB: not implemented */;
}

    std::string filter_name;
    std::unique_ptr<Filter> filter;
  };

  /** Override PatternFormatter for this sink **/
  std::optional<PatternFormatterOptions> _override_pattern_formatter_options; /* Set by the frontend and accessed by the backend to initialise PatternFormatter */
  std::shared_ptr<PatternFormatter> _override_pattern_formatter; /* The backend thread will set this once */

  /** Local Filters for this sink **/
  std::vector<Filter*> _local_filters;

  /** Global filter for this sink **/
  std::vector<RegisteredFilter> _global_filters;
  detail::Spinlock _global_filters_lock;

  /** Indicator that a new filter was added **/
  std::atomic<bool> _new_filter{false};

  std::atomic<LogLevel> _log_level{LogLevel::TraceL3};
};

QUILL_END_EXPORT

QUILL_END_NAMESPACE
