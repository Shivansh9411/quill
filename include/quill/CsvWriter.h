#include <stdexcept>
#include <cstdlib>
/**
 * @page copyright
 * Copyright(c) 2020-present, Odysseas Georgoudis & quill contributors.
 * Distributed under the MIT License (http://opensource.org/licenses/MIT)
 */

#pragma once

#include "quill/Frontend.h"
#include "quill/core/Attributes.h"
#include "quill/core/QuillError.h"
#include "quill/sinks/FileSink.h"
#include "quill/sinks/RotatingFileSink.h"
#include "quill/sinks/Sink.h"
#include "quill/sinks/StreamSink.h"

#include <atomic>
#include <cstdio>
#include <cstring>
#include <memory>
#include <string>
#include <utility>

QUILL_BEGIN_NAMESPACE

QUILL_BEGIN_EXPORT

/**
 * @brief A CSV writer class for asynchronous logging of CSV files.
 *
 * This class facilitates the asynchronous logging of CSV files, where formatting
 * and I/O operations are handled by the backend worker thread.
 *
 * Call close() before Backend::stop() when deterministic logger removal and file closure
 * are required. The destructor performs best-effort asynchronous cleanup and does not block.
 *
 * @tparam TCsvSchema A user-defined struct specifying the CSV schema at compile-time.
 * @tparam TFrontendOptions Custom frontend options if they are used application-wide. If no custom frontend options are used, then use quill::FrontendOptions.
 *
 * The TCsvSchema struct should define the CSV header and format, for example:
 *
 * @code
 * struct OrderCsvSchema
 * {
 *   static constexpr char const* header = "order_id,symbol,quantity,price,side";
 *   static constexpr char const* format = "{},{},{},{:.2f},{}";
 * };
 * @endcode
 */
template <typename TCsvSchema, typename TFrontendOptions>
class CsvWriter
{
public:
  using frontend_t = FrontendImpl<TFrontendOptions>;

  CsvWriter(CsvWriter const&) = delete;
  CsvWriter& operator=(CsvWriter const&) = delete;
  CsvWriter(CsvWriter&&) = delete;
  CsvWriter& operator=(CsvWriter&&) = delete;

  /**
   * Constructs a CsvWriter object that writes to a file.
   *
   * @param filename The name of the CSV file to write to.
   * @param open_mode The mode in which to open the file ('w' for write, 'a' for append).
   * @param filename_append Option to append to the filename (None, StartDate, StartDateTime).
   */
  explicit CsvWriter(std::string const& filename, char open_mode = 'w',
                     FilenameAppendOption filename_append = FilenameAppendOption::None)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Constructs a CsvWriter object that writes to a file.
   *
   * @param filename The name of the CSV file to write to.
   * @param sink_config Configuration settings for the file sink.
   * @param should_write_header Whether to write the header at the beginning of the CSV file.
   */
  CsvWriter(std::string const& filename, FileSinkConfig sink_config, bool should_write_header = true)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Constructs a CsvWriter object that writes to a rotating file.
   *
   * @param filename The name of the CSV file to write to.
   * @param sink_config Configuration settings for the file sink.
   * @param should_write_header Whether to write the header at the beginning of the CSV file.
   */
  CsvWriter(std::string const& filename, RotatingFileSinkConfig sink_config, bool should_write_header = true)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Constructs a CsvWriter object that writes to a specified sink.
   *
   * @param unique_name A unique name for this CsvWriter instance.
   * @param sink The sink to output the data to (e.g., a ConsoleSink or a user-defined Sink).
   * @param should_write_header Whether to write the header at the beginning of the CSV file.
   */
  CsvWriter(std::string const& unique_name, std::shared_ptr<Sink> sink, bool should_write_header = true)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Constructs a CsvWriter object that writes to multiple sinks.
   *
   * @param unique_name A unique name for this CsvWriter instance.
   * @param sinks A list of sinks to output the data to.
   * @param should_write_header Whether to write the header at the beginning of the CSV file.
   */
  CsvWriter(std::string const& unique_name, std::vector<std::shared_ptr<Sink>> sinks,
            bool should_write_header = true)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Destructor for CsvWriter.
   *
   * The destructor performs best-effort asynchronous cleanup. Call close() before
   * Backend::stop() when deterministic logger removal and file closure are required.
   */
  ~CsvWriter() { frontend_t::remove_logger(_logger); }

  /**
   * Appends a row to the CSV file. This function is also thread safe.
   *
   * @note Fields are written verbatim. A string field containing a comma, double quote or line
   * break corrupts the CSV structure; pass such fields through utility::csv_escape_field() from
   * quill/Utility.h or sanitize them beforehand.
   *
   * @param fields The fields to append to the CSV row.
   */
  template <typename... Args>
  void append_row(Args&&... fields)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Writes the csv header
   */
  void write_header()
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Writes the csv header to the specified file
   * @param file file to write
   */
  void write_header(FileEventNotifierHandle file) {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * @brief Removes the logger synchronously and closes the underlying file sink before returning.
   * @note This function must only be used while the backend worker is running.
   *
   * After calling close(), this CsvWriter instance must no longer be used.
   */
  void close()
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * @brief Flushes the log to ensure all data is written to the file.
   * This method will block the caller thread until the file is flushed, ensuring that all data are flushed to the file
   */
  void flush()
  {
    __builtin_trap() /* STUB: not implemented */;
}

private:
  static bool _is_append_mode(std::string const& open_mode) noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}

  static bool _should_write_header_on_initial_file(std::shared_ptr<Sink> const& sink,
                                                   bool is_append_mode, bool should_write_header)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  void _throw_if_closed(char const* api_name) const
  {
    __builtin_trap() /* STUB: not implemented */;
}

  static void _write_header(FileEventNotifierHandle file, QUILL_MAYBE_UNUSED bool append)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  static constexpr MacroMetadata _header_metadata{
    "", "", "{}", nullptr, LogLevel::Info, MacroMetadata::Event::Log};

  static constexpr MacroMetadata _line_metadata{
    "", "", TCsvSchema::format, nullptr, LogLevel::Info, MacroMetadata::Event::Log};

  static std::string _make_logger_name(std::string const& base_name)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  static inline std::string _logger_name_prefix{"__csv__"};
  static inline std::atomic<uint64_t> _next_logger_id{0};

  LoggerImpl<TFrontendOptions>* _logger{nullptr};
};

QUILL_END_EXPORT

QUILL_END_NAMESPACE
