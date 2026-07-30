#include <stdexcept>
#include <cstdlib>
/**
 * @page copyright
 * Copyright(c) 2020-present, Odysseas Georgoudis & quill contributors.
 * Distributed under the MIT License (http://opensource.org/licenses/MIT)
 */

#pragma once

#include "quill/core/Attributes.h"
#include "quill/core/Filesystem.h"
#include "quill/core/LogLevel.h"
#include "quill/core/QuillError.h"
#include "quill/sinks/Sink.h"

#include <cerrno>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <functional>
#include <optional>
#include <string>
#include <string_view>
#include <system_error>
#include <utility>
#include <vector>

#if defined(_WIN32)
  #if !defined(WIN32_LEAN_AND_MEAN)
    #define WIN32_LEAN_AND_MEAN
  #endif

  #if !defined(NOMINMAX)
    // Mingw already defines this, so no need to redefine
    #define NOMINMAX
  #endif

  #include <io.h>
  #include <windows.h>
#endif

QUILL_BEGIN_NAMESPACE

#if defined(_WIN32) && defined(_MSC_VER) && !defined(__GNUC__)
  #pragma warning(push)
  #pragma warning(disable : 4996)
#endif

QUILL_BEGIN_EXPORT

/** Forward Declaration **/
class MacroMetadata;

#if defined(_WIN32)
using FileEventNotifierHandle = HANDLE;
#else
using FileEventNotifierHandle = FILE*;
#endif

/**
 * @brief Notifies on file events by calling the appropriate callback.
 *
 * @note `before_write` executes as part of the normal log write path.
 *       `before_open`, `after_open`, `before_close`, and `after_close` execute on the thread
 *       performing the file open/close operation. Different callbacks, and different invocations
 *       of the same callback, may therefore run on different threads over the sink lifetime.
 *       Callbacks must be thread-safe and must not assume a single calling thread.
 *
 * @note When `before_write` changes the message size, size-based rotation
 *       (`rotation_max_file_size`) evaluates its threshold using the pre-transform size of the
 *       current message, so a rotation can trigger up to one transformed message later or
 *       earlier than the exact limit. The tracked file size itself stays accurate.
 */
struct FileEventNotifier
{
  std::function<void(fs::path const& file_path)> before_open;
  std::function<void(fs::path const& file_path, FileEventNotifierHandle f)> after_open;
  std::function<void(fs::path const& file_path, FileEventNotifierHandle f)> before_close;
  std::function<void(fs::path const& file_path)> after_close;
  std::function<std::string(std::string_view message)> before_write;
};

/**
 * @brief StreamSink class for handling log messages
 */
class StreamSink : public Sink
{
public:
  /**
   * @brief Constructor for StreamSink
   * @param stream The stream type (stdout, stderr, or file)
   * @param override_pattern_formatter_options override the logger pattern formatter
   * @param file File pointer for file-based stream
   * @param file_event_notifier Notifies on file events
   * @throws QuillError if an invalid parameter is provided
   */
  explicit StreamSink(fs::path stream, FILE* file = nullptr,
                      std::optional<PatternFormatterOptions> const& override_pattern_formatter_options = std::nullopt,
                      FileEventNotifier file_event_notifier = FileEventNotifier{})
    : Sink(override_pattern_formatter_options),
      _filename(std::move(stream)),
      _file(file),
      _file_event_notifier(std::move(file_event_notifier))
  {
    __builtin_trap() /* STUB: not implemented */;
}

  ~StreamSink() override = default;

  /**
   * @brief Writes a formatted log message to the stream
   */
  QUILL_ATTRIBUTE_HOT void write_log(MacroMetadata const* /* log_metadata */,
                                     uint64_t /* log_timestamp */, std::string_view /* thread_id */,
                                     std::string_view /* thread_name */, std::string const& /* process_id */,
                                     std::string_view /* logger_name */, LogLevel /* log_level */,
                                     std::string_view /* log_level_description */,
                                     std::string_view /* log_level_short_code */,
                                     std::vector<std::pair<std::string, std::string>> const* /* named_args */,
                                     std::string_view /* log_message */, std::string_view log_statement) override
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Flushes the stream
   */
  QUILL_ATTRIBUTE_HOT void flush_sink() override
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * @brief Returns the name of the file
   * @return The name of the file
   */
  QUILL_NODISCARD virtual fs::path const& get_filename() const noexcept {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * @brief Checks if the stream is null
   * @return True if the stream is null, false otherwise
   */
  QUILL_NODISCARD bool is_null() const noexcept {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * @brief Writes data safely to the stream
   * @param ptr Pointer to the data to be written
   * @param size Size of each element to be written
   * @param count Number of elements to write
   * @param stream The stream to write to
   */
  QUILL_ATTRIBUTE_HOT static void safe_fwrite(void const* ptr, size_t size, size_t count, FILE* stream)
  {
    __builtin_trap() /* STUB: not implemented */;
}

protected:
  QUILL_NODISCARD virtual size_t estimate_write_size(
    MacroMetadata const* /* log_metadata */, uint64_t /* log_timestamp */,
    std::string_view /* thread_id */, std::string_view /* thread_name */,
    std::string const& /* process_id */, std::string_view /* logger_name */, LogLevel /* log_level */,
    std::string_view /* log_level_description */, std::string_view /* log_level_short_code */,
    std::vector<std::pair<std::string, std::string>> const* /* named_args */,
    std::string_view /* log_message */, std::string_view log_statement)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Discards any state estimate_write_size() may have cached for the write that follows it.
   * Called when that write is abandoned (e.g. an exception during file rotation) so a later,
   * unrelated record cannot consume the stale cached state.
   */
  void discard_write_estimate() noexcept {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Writes an already transformed statement without invoking before_write again.
   */
  QUILL_ATTRIBUTE_HOT void _write_statement(std::string_view statement)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Flushes the stream
   */
  QUILL_ATTRIBUTE_HOT void flush()
  {
    __builtin_trap() /* STUB: not implemented */;
}

protected:
  fs::path _filename;
  FILE* _file{nullptr};
  size_t _file_size{0}; /**< The current file size */
  FileEventNotifier _file_event_notifier;
  bool _is_null{false};
  bool _write_occurred{false};
};

QUILL_END_EXPORT

#if defined(_WIN32) && defined(_MSC_VER) && !defined(__GNUC__)
  #pragma warning(pop)
#endif

QUILL_END_NAMESPACE
