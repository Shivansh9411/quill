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
#include "quill/core/Filesystem.h"
#include "quill/core/LogLevel.h"
#include "quill/core/QuillError.h"
#include "quill/core/TimeUtilities.h"
#include "quill/sinks/FileSink.h"
#include "quill/sinks/StreamSink.h"

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <ctime>
#include <deque>
#include <limits>
#include <string>
#include <string_view>
#include <system_error>
#include <utility>
#include <vector>

QUILL_BEGIN_NAMESPACE

/** Forward Declaration **/
QUILL_BEGIN_EXPORT

class MacroMetadata;

/**
 * @brief The configuration options for the RotatingSink
 */
class RotatingFileSinkConfig : public FileSinkConfig
{
public:
  /**
   * @brief The frequency of log file rotation
   */
  enum class RotationFrequency : uint8_t
  {
    Disabled,
    Daily,
    Hourly,
    Minutely
  };

  /**
   * @brief The naming scheme for rotated log files
   */
  enum class RotationNamingScheme : uint8_t
  {
    Index,
    Date,
    DateAndTime
  };

  /**
   * @brief Constructs a new RotatingFileSinkConfig object.
   */
  RotatingFileSinkConfig() : _daily_rotation_time{_disabled_daily_rotation_time()} {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * @brief Sets the maximum file size for rotation.
   * @param value The maximum file size in bytes per file
   */
  QUILL_ATTRIBUTE_COLD void set_rotation_max_file_size(size_t value)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * @brief Sets the frequency and interval of file rotation.
   * @param frequency The frequency of file rotation ('M' for minutes, 'H' for hours)
   * @param interval The rotation interval
   */
  QUILL_ATTRIBUTE_COLD void set_rotation_frequency_and_interval(char frequency, uint32_t interval)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * @brief Sets the time of day for daily log file rotation.
   * @param daily_rotation_time_str The time of day for rotation (format: "HH:MM")
   */
  QUILL_ATTRIBUTE_COLD void set_rotation_time_daily(std::string const& daily_rotation_time_str)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * @brief Sets the maximum number of log files to keep.
   * When the sink starts in append mode, rotated files left behind by previous runs are also
   * counted towards this limit and the oldest ones are removed on startup, unless
   * set_overwrite_rolled_files() is set to false.
   * @param value The maximum number of log files
   */
  QUILL_ATTRIBUTE_COLD void set_max_backup_files(uint32_t value) {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * @brief Sets whether the oldest rolled logs should be overwritten when the maximum backup count
   * is reached. If set to false, the oldest logs will not be overwritten when the maximum backup
   * count is reached, and log file rotation will stop. The default value is true.
   * @param value True to overwrite the oldest logs, false otherwise.
   */
  QUILL_ATTRIBUTE_COLD void set_overwrite_rolled_files(bool value)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * @brief Sets whether previous rotated log files should be removed on process start up.
   * @note This option works only when using the mode="w"
   * This is useful to avoid conflicting file names when the process restarts and
   * FilenameAppendOption::StartDateTime was not set. The default value is true.
   * @param value True to remove old log files, false otherwise.
   */
  QUILL_ATTRIBUTE_COLD void set_remove_old_files(bool value) {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * @brief Sets the naming scheme for the rotated files.
   * The default value is 'Index'.
   * @param value The naming scheme to set.
   */
  QUILL_ATTRIBUTE_COLD void set_rotation_naming_scheme(RotationNamingScheme value)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * @brief Sets whether to force rotation on file sink creation/startup.
   * When enabled, if a log file with the same name exists on startup, it will be rotated
   * according to the RotationNamingScheme before starting to write new logs.
   * This allows creating a new log file for every program run. The default value is false.
   * @param value True to force rotation on creation, false otherwise.
   */
  QUILL_ATTRIBUTE_COLD void set_rotation_on_creation(bool value) {
    __builtin_trap() /* STUB: not implemented */;
}

  /** Getter methods **/
  QUILL_NODISCARD size_t rotation_max_file_size() const noexcept {
    __builtin_trap() /* STUB: not implemented */;
}
  QUILL_NODISCARD uint32_t max_backup_files() const noexcept {
    __builtin_trap() /* STUB: not implemented */;
}
  QUILL_NODISCARD bool overwrite_rolled_files() const noexcept {
    __builtin_trap() /* STUB: not implemented */;
}
  QUILL_NODISCARD bool remove_old_files() const noexcept {
    __builtin_trap() /* STUB: not implemented */;
}
  QUILL_NODISCARD RotationFrequency rotation_frequency() const noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}
  QUILL_NODISCARD uint32_t rotation_interval() const noexcept {
    __builtin_trap() /* STUB: not implemented */;
}
  QUILL_NODISCARD std::pair<std::chrono::hours, std::chrono::minutes> daily_rotation_time() const noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}
  QUILL_NODISCARD RotationNamingScheme rotation_naming_scheme() const noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}
  QUILL_NODISCARD bool rotation_on_creation() const noexcept {
    __builtin_trap() /* STUB: not implemented */;
}

private:
  /***/
  static std::pair<std::chrono::hours, std::chrono::minutes> _disabled_daily_rotation_time() noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /***/
  static std::pair<std::chrono::hours, std::chrono::minutes> _parse_daily_rotation_time(std::string const& daily_rotation_time_str)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /***/
  static uint32_t _parse_two_digit_time_component(std::string const& token)
  {
    __builtin_trap() /* STUB: not implemented */;
}

private:
  std::pair<std::chrono::hours, std::chrono::minutes> _daily_rotation_time;
  size_t _rotation_max_file_size{0};                                  // 0 means disabled
  uint32_t _max_backup_files{(std::numeric_limits<uint32_t>::max)()}; // max means disabled
  uint32_t _rotation_interval{0};                                     // 0 means disabled
  RotationFrequency _rotation_frequency{RotationFrequency::Disabled};
  RotationNamingScheme _rotation_naming_scheme{RotationNamingScheme::Index};
  bool _overwrite_rolled_files{true};
  bool _remove_old_files{true};
  bool _rotation_on_creation{false};
};

/**
 * @brief The RotatingSink class
 */
template <typename TBase>
class RotatingSink : public TBase
{
public:
  using base_type = TBase;

  /**
   * @brief Constructor.
   *
   * Creates a new instance of the RotatingSink class.
   *
   * @param filename The base file name to be used for logs.
   * @param config The sink configuration.
   * @param file_event_notifier file event notifier
   * @param start_time start time
   */
  RotatingSink(fs::path const& filename, RotatingFileSinkConfig const& config,
               FileEventNotifier file_event_notifier = FileEventNotifier{},
               std::chrono::system_clock::time_point start_time = std::chrono::system_clock::now())
    : base_type(filename, static_cast<FileSinkConfig const&>(config),
                std::move(file_event_notifier), false, start_time),
      _config(config)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  ~RotatingSink() override = default;

  /**
   * @brief Writes a formatted log message to the stream
   * @param log_metadata The metadata of the log message
   * @param log_timestamp The timestamp of the log message
   * @param thread_id The ID of the thread that generated the log message
   * @param thread_name The name of the thread that generated the log message
   * @param process_id Process Id
   * @param logger_name logger name
   * @param log_level Log level of the message.
   * @param log_level_description Description of the log level.
   * @param log_level_short_code Short code representing the log level.
   * @param named_args Structured key-value pairs associated with the log message
   * @param log_message The log message to write
   * @param log_statement The full log statement
   */
  QUILL_ATTRIBUTE_HOT void write_log(MacroMetadata const* log_metadata, uint64_t log_timestamp,
                                     std::string_view thread_id, std::string_view thread_name,
                                     std::string const& process_id, std::string_view logger_name,
                                     LogLevel log_level, std::string_view log_level_description,
                                     std::string_view log_level_short_code,
                                     std::vector<std::pair<std::string, std::string>> const* named_args,
                                     std::string_view log_message, std::string_view log_statement) override
  {
    __builtin_trap() /* STUB: not implemented */;
}

protected:
  /**
   * Used in regression tests
   */
  virtual bool rename_file(fs::path const& previous_file, fs::path const& new_file) noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}

private:
  /***/
  QUILL_NODISCARD bool _rotation_enabled() const noexcept {
    __builtin_trap() /* STUB: not implemented */;
}

  /***/
  QUILL_NODISCARD bool _time_rotation(uint64_t record_timestamp_ns)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /***/
  void _size_rotation(size_t log_msg_size, uint64_t record_timestamp_ns)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /***/
  void _rotate_files(uint64_t record_timestamp_ns)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /***/
  void _rotate_closed_file(uint64_t record_timestamp_ns)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /***/
  QUILL_NODISCARD bool _clean_and_recover_files(fs::path const& filename, std::string const& open_mode,
                                                uint64_t today_timestamp_ns)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /***/
  QUILL_NODISCARD static size_t _get_file_size(fs::path const& filename)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  struct ParsedRotatedFileInfo
  {
    uint32_t index{0};
    std::string date_time;
  };

  QUILL_NODISCARD static bool _parse_uint32(std::string_view value, uint32_t& parsed_value) noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}

  QUILL_NODISCARD bool _try_parse_rotated_file(fs::path const& base_filename, fs::path const& candidate_filename,
                                               ParsedRotatedFileInfo& parsed_file_info) const
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /***/
  static void _remove_file(fs::path const& filename) noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /***/
  QUILL_NODISCARD static std::string _reopen_mode_after_failed_rotation(std::string const& open_mode)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /***/
  bool static _rename_file(fs::path const& previous_file, fs::path const& new_file) noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /***/
  QUILL_NODISCARD static fs::path _append_index_to_filename(fs::path const& filename, uint32_t index)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /***/
  QUILL_NODISCARD static fs::path _append_string_to_filename(fs::path const& filename, std::string const& text)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /***/
  QUILL_NODISCARD static time_t _timestamp_ns_to_time_t(uint64_t timestamp_ns) noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /***/
  QUILL_NODISCARD static uint64_t _calculate_next_daily_rotation_tp(time_t reference_time,
                                                                    RotatingFileSinkConfig const& config)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /***/
  static uint64_t _calculate_initial_rotation_tp(uint64_t start_time_ns, RotatingFileSinkConfig const& config)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /***/
  static uint64_t _calculate_rotation_tp(uint64_t previous_rotation_tp, uint64_t record_timestamp_ns,
                                         RotatingFileSinkConfig const& config)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /***/
  static fs::path _get_filename(fs::path filename, uint32_t index, std::string const& date_time)
  {
    __builtin_trap() /* STUB: not implemented */;
}

protected:
  struct FileInfo
  {
    FileInfo(fs::path base_filename, uint32_t index, std::string date_time)
      : base_filename{std::move(base_filename)}, date_time{std::move(date_time)}, index{index}
    {
    __builtin_trap() /* STUB: not implemented */;
}

    fs::path base_filename;
    std::string date_time;
    uint32_t index;
  };

  struct RenameRecord
  {
    fs::path original;
    fs::path renamed;
    size_t created_files_idx;
    uint32_t new_index;
    std::string new_date_time;
  };

  std::deque<FileInfo> _created_files; /**< We store in a queue the filenames we created, first: index, second: date/datetime, third: base_filename */
  uint64_t _next_rotation_time{0};     /**< The next rotation time point */
  uint64_t _open_file_timestamp{0};    /**< The timestamp of the currently open file */
  RotatingFileSinkConfig _config;
};

QUILL_END_EXPORT

QUILL_END_NAMESPACE
