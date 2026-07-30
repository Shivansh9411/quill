#include <stdexcept>
/**
 * @page copyright
 * Copyright(c) 2020-present, Odysseas Georgoudis & quill contributors.
 * Distributed under the MIT License (http://opensource.org/licenses/MIT)
 */

#pragma once

#include "quill/core/Attributes.h"
#include "quill/core/Common.h"
#include "quill/core/LogLevel.h"
#include "quill/core/LoggerBase.h"
#include "quill/core/PatternFormatterOptions.h"
#include "quill/core/QuillError.h"
#include "quill/core/Spinlock.h"

#include <algorithm>
#include <atomic>
#include <cstdlib>
#include <initializer_list>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

QUILL_BEGIN_NAMESPACE

/** Forward Declarations **/
QUILL_BEGIN_EXPORT

class Sink;
class UserClockSource;

QUILL_END_EXPORT

namespace detail
{
class LoggerManager
{
public:
  LoggerManager(LoggerManager const&) = delete;
  LoggerManager& operator=(LoggerManager const&) = delete;

  /***/
  QUILL_EXPORT static LoggerManager& instance() noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /***/
  QUILL_NODISCARD LoggerBase* get_logger(std::string const& logger_name) const
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /***/
  QUILL_NODISCARD std::vector<LoggerBase*> get_all_loggers() const
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /***/
  QUILL_NODISCARD LoggerBase* get_valid_logger(std::string_view exclude_logger_substr = {}) const
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /***/
  QUILL_NODISCARD LoggerBase* get_valid_logger(std::vector<std::string> const& exclude_logger_substrs) const
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /***/
  QUILL_NODISCARD size_t get_number_of_loggers() const noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * For backend use only
   */
  template <typename TCallback>
  void for_each_logger(TCallback cb) const
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * @brief Creates a new logger with the given name.
   * @throws QuillError if a logger with the same name already exists.
   */
  template <typename TLogger>
  LoggerBase* create_logger(std::string const& logger_name, std::vector<std::shared_ptr<Sink>> sinks,
                            PatternFormatterOptions const& pattern_formatter_options,
                            ClockSourceType clock_source, UserClockSource* user_clock)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * @brief Creates a new logger or returns an existing one with the given name.
   * @note If a logger with the specified name already exists, the existing logger is returned
   * and the provided sinks, pattern, clock source, and user clock parameters are ignored.
   */
  template <typename TLogger>
  LoggerBase* create_or_get_logger(std::string const& logger_name, std::vector<std::shared_ptr<Sink>> sinks,
                                   PatternFormatterOptions const& pattern_formatter_options,
                                   ClockSourceType clock_source, UserClockSource* user_clock)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /***/
  template <typename TLogger>
  LoggerBase* create_or_get_logger(std::string const& logger_name, LoggerBase* source_logger)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /***/
  void remove_logger(LoggerBase* logger)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /***/
  template <typename TCheckQueuesEmpty>
  void cleanup_invalidated_loggers(TCheckQueuesEmpty check_queues_empty, std::vector<std::string>& removed_loggers)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /***/
  QUILL_NODISCARD bool has_invalidated_loggers() const noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}

  QUILL_ATTRIBUTE_COLD void parse_log_level_from_env()
  {
    __builtin_trap() /* STUB: not implemented */;
}

private:
  LoggerManager() = default;

  ~LoggerManager() = default;

  /***/
  QUILL_ATTRIBUTE_COLD void _ensure_env_log_level_parsed()
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /***/
  void _insert_logger(std::unique_ptr<LoggerBase> logger)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /***/
  QUILL_NODISCARD LoggerBase* _find_logger(std::string const& target) const noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}

private:
  std::vector<std::unique_ptr<LoggerBase>> _loggers;
  std::optional<LogLevel> _env_log_level;
  mutable Spinlock _spinlock;
  std::atomic<bool> _has_invalidated_loggers{false};
  bool _env_log_level_parsed{false};
};
} // namespace detail

QUILL_END_NAMESPACE
