#include <stdexcept>
#include <cstdlib>
/**
 * @page copyright
 * Copyright(c) 2020-present, Odysseas Georgoudis & quill contributors.
 * Distributed under the MIT License (http://opensource.org/licenses/MIT)
 */

#pragma once

#include "quill/UserClockSource.h"
#include "quill/core/Attributes.h"
#include "quill/core/ChronoTimeUtils.h"
#include "quill/core/Codec.h"
#include "quill/core/Common.h"
#include "quill/core/FrontendOptions.h"
#include "quill/core/LogLevel.h"
#include "quill/core/LoggerBase.h"
#include "quill/core/MacroMetadata.h"
#include "quill/core/Metric.h"
#include "quill/core/Rdtsc.h"
#include "quill/core/ThreadPrimitives.h"

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <memory>
#include <string>
#include <vector>

QUILL_BEGIN_NAMESPACE

#if defined(_WIN32) && defined(_MSC_VER)
  // silence msvc warning C4702: unreachable code
  #pragma warning(push)
  #pragma warning(disable : 4702)
#endif

/** Forward Declarations **/
QUILL_BEGIN_EXPORT

class Sink;

QUILL_END_EXPORT

namespace detail
{
class LoggerManager;

class BackendWorker;
} // namespace detail

QUILL_BEGIN_EXPORT

/**
 * @brief Thread safe logger.
 *
 * Logger must be obtained from create_or_get_logger(), therefore, constructors are private
 */
template <typename TFrontendOptions>
class LoggerImpl : public detail::LoggerBase
{
public:
  using frontend_options_t = TFrontendOptions;

  static constexpr bool using_unbounded_queue =
    (frontend_options_t::queue_type == QueueType::UnboundedBlocking) ||
    (frontend_options_t::queue_type == QueueType::UnboundedDropping);

  using queue_t =
    std::conditional_t<using_unbounded_queue, detail::UnboundedSPSCQueue, detail::BoundedSPSCQueue>;

  /***/
  LoggerImpl(LoggerImpl const&) = delete;

  LoggerImpl& operator=(LoggerImpl const&) = delete;

  ~LoggerImpl() override = default;

  /**
   * Push a log message to the spsc queue to be logged by the backend thread.
   * One spsc queue per caller thread. This function is enabled only when all arguments are
   * fundamental types.
   * This is the fastest way possible to log
   * @note This function is thread-safe.
   * @param macro_metadata metadata of the log message
   * @param fmt_args arguments
   *
   * @return true if the message is written to the queue, false if it is dropped
   */
  template <bool enable_immediate_flush, typename... Args>
  QUILL_ATTRIBUTE_HOT bool log_statement(MacroMetadata const* macro_metadata, Args&&... fmt_args)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Push a compact metric sample to the spsc queue to be processed by the backend thread.
   * The queue stores only the value. Static metric identity and labels are carried by
   * MetricMetadata via the existing MacroMetadata pointer in the event header.
   *
   * Metrics never participate in logger immediate-flush behavior; sinks decide their own flush
   * or batching strategy on the backend thread.
   *
   * @note This function is thread-safe.
   * @param metric_metadata metadata of the metric event
   * @param value metric value
   *
   * @return true if the metric sample is written to the queue, false if it is dropped
   */
  QUILL_ATTRIBUTE_HOT bool publish_metric(MetricMetadata const* metric_metadata, double value)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Sets or replaces one or more MDC fields for the calling thread.
   *
   * The supplied fields are propagated asynchronously to the backend thread and then appended to
   * subsequent log messages from the same frontend thread until erased or cleared.
   *
   * This operation is not on the hot path. On frontend threads, if a dropping queue is configured
   * and is temporarily full, this function retries until the control event is queued.
   */
  template <typename... Args>
  void set_mdc(Args&&... args)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Erases one or more MDC fields for the calling thread.
   *
   * Missing keys are ignored. On frontend threads, the operation retries until queued when a
   * dropping queue is temporarily full.
   */
  template <typename... Keys>
  void erase_mdc(Keys&&... keys)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Clears all MDC fields for the calling thread.
   *
   * On frontend threads, the operation retries until queued when a dropping queue is temporarily
   * full.
   */
  void clear_mdc()
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * @brief Push a log message with runtime metadata to the spsc queue to be logged by the backend thread.
   *
   * Similar to log_statement but allows passing metadata that is only available at runtime.
   *
   * @note This function is thread-safe.
   * @param macro_metadata Metadata of the log message
   * @param fmt Format string for the log message
   * @param file_path Source file path where the log statement was called
   * @param function_name Function name where the log statement was called
   * @param tags Optional tags associated with the log message
   * @param line_number Line number in the source file
   * @param log_level Severity level of the log message
   * @param fmt_args Format arguments for the log message
   *
   * @return true if the message is written to the queue, false if it is dropped
   */
  template <bool enable_immediate_flush, typename... Args>
  QUILL_ATTRIBUTE_HOT bool log_statement_runtime_metadata(MacroMetadata const* macro_metadata,
                                                          char const* fmt, char const* file_path,
                                                          char const* function_name,
                                                          char const* tags, uint32_t line_number,
                                                          LogLevel log_level, Args&&... fmt_args)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Init a backtrace for this logger.
   * Stores messages logged with LOG_BACKTRACE in a ring buffer and displays them later on demand.
   * @param max_capacity The max number of messages to store in the backtrace
   * @param flush_level If this logger logs any message higher or equal to this severity level, the backtrace will also get flushed.
   * Default level is None meaning the user has to call flush_backtrace explicitly
   */
  void init_backtrace(uint32_t max_capacity, LogLevel flush_level = LogLevel::None)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Dump any stored backtrace messages
   */
  void flush_backtrace()
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Blocks the calling thread until all log messages up to the current timestamp are flushed.
   *
   * The backend thread will invoke the write operation on all sinks for all loggers up to the point
   * (timestamp) when this function is invoked.
   *
   * @param sleep_duration_ns The duration in nanoseconds to sleep between retries when the
   * blocking queue is full, and between checks for the flush completion. Default is 100 nanoseconds.
   *
   * @warning Do not call this function from the destructor of a static object. This may lead to application crashes if the thread-local ThreadContext is destroyed before the static object invoking `flush_log`.
   * @note This function should only be called when the backend worker is running after Backend::start(...)
   * @note This function will block the calling thread until the flush message is processed by the backend thread.
   *       The calling thread can block for up to backend_options.sleep_duration. If you configure a custom
   *       long sleep duration on the backend thread, e.g., backend_options.sleep_duration = std::chrono::minutes{1},
   *       then you should ideally avoid calling this function as you can block for long period of times unless
   *       you use another thread that calls Backend::notify()
   */
  void flush_log(uint32_t sleep_duration_ns = 100)
  {
    __builtin_trap() /* STUB: not implemented */;
}

private:
  friend class detail::LoggerManager;
  friend class detail::BackendWorker;

  /***/
  struct PackedQword
  {
    uint64_t lo;
    uint64_t hi;
  };

  static_assert(sizeof(detail::FormatArgsDecoder) == sizeof(uintptr_t),
                "FormatArgsDecoder must fit in uintptr_t for packed header encoding");
  static_assert(sizeof(uintptr_t) <= sizeof(uint64_t),
                "Packed header encoding requires pointers to fit in 64 bits");
  static_assert(
    sizeof(double) == sizeof(uint64_t),
    "publish_metric packs a double into the uint64_t decoder slot of the packed header");

  static constexpr size_t s_packed_header_size = 2 * sizeof(PackedQword);

  /***/
  LoggerImpl(std::string logger_name, std::vector<std::shared_ptr<Sink>> sinks,
             PatternFormatterOptions pattern_formatter_options, ClockSourceType clock_source,
             UserClockSource* user_clock)
    : detail::LoggerBase(static_cast<std::string&&>(logger_name),
                         static_cast<std::vector<std::shared_ptr<Sink>>&&>(sinks),
                         static_cast<PatternFormatterOptions&&>(pattern_formatter_options),
                         user_clock ? ClockSourceType::User : clock_source, user_clock)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Slow path for publish_metric. Mirrors _log_statement_noinline but uses a decoder that simply
   * consumes the queued metric value without involving the fmt argument store.
   */
  QUILL_NODISCARD QUILL_NOINLINE bool _publish_metric_noinline(MetricMetadata const* metric_metadata,
                                                               uint64_t current_timestamp, double value)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Slow path for log_statement. Handles all cold conditions: non-TSC clock,
   * thread_context initialization, and queue cache miss.
   * Kept NOINLINE so log_statement's hot path avoids a full stack frame.
   * If current_timestamp is 0, a non-TSC timestamp is fetched.
   */
  template <bool enable_immediate_flush, typename... OriginalArgs, typename... Args>
  QUILL_NODISCARD QUILL_NOINLINE bool _log_statement_noinline(MacroMetadata const* macro_metadata,
                                                              uint64_t current_timestamp, Args&&... fmt_args)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * @brief Non-TSC timestamp path, kept noinline so that the compiler does not pull
   * the System/UserClock loads and branches into the caller.
   */
  QUILL_NODISCARD QUILL_NOINLINE uint64_t _get_non_tsc_timestamp() const
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Reserve space in the thread's SPSC queue for a log message
   * @param queue Reference to the SPSC queue to reserve space in
   * @param total_size The total size in bytes needed for the log message
   * @param macro_metadata Metadata of the log message, used to increment failure counter if needed
   * @param thread_context The thread context, used to increment failure counter if needed
   * @return std::byte* Pointer to the reserved space in the queue, or nullptr if space cannot be allocated
   */
  QUILL_NODISCARD QUILL_ATTRIBUTE_HOT std::byte* _reserve_queue_space(queue_t& queue, size_t total_size,
                                                                      MacroMetadata const* macro_metadata,
                                                                      detail::ThreadContext* thread_context)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Commit a log statement to the queue and optionally flush it.
   *
   * `enable_immediate_flush` is intentionally a runtime parameter (not a template) to avoid
   * one template instantiation per TU per value. At every call site it is a compile-time
   * constant (a non-type template parameter on the caller), so the optimizer constant-folds
   * the branch and emits the same code as the templated version.
   *
   * @param queue Reference to the SPSC queue to commit to
   * @param total_size The total size in bytes of the committed log message
   * @param enable_immediate_flush Whether to honor per-logger immediate-flush thresholds
   */
  QUILL_ATTRIBUTE_HOT inline void _commit_log_statement(queue_t& queue, size_t total_size, bool enable_immediate_flush)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Commit a log statement using the reservation-based API.
   * Uses finish_and_commit_write_reservation which takes the new writer position directly,
   * avoiding a re-read of _writer_pos.
   *
   * Takes the BoundedSPSCQueue* cached in the reservation instead of going through
   * UnboundedSPSCQueue::_producer. This saves a pointer reload after the encode stores:
   * the compiler cannot prove the encode does not alias _producer, so without this it
   * re-reads _producer from the ThreadContext at the commit site.
   *
   * See `_commit_log_statement` for why `enable_immediate_flush` is a runtime parameter.
   */
  QUILL_ATTRIBUTE_HOT inline void _commit_log_statement_reservation(detail::BoundedSPSCQueue* bounded_queue,
                                                                    size_t new_writer_pos, bool enable_immediate_flush)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Applies the per-logger immediate-flush policy after a log statement has been committed.
   *
   * Backend callbacks are allowed to log, but the backend thread cannot wait for itself to process
   * a flush event. In that case the message remains queued and is processed after the callback
   * returns to the backend loop.
   */
  QUILL_ATTRIBUTE_HOT inline void _flush_after_log_statement_if_needed(bool enable_immediate_flush)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Encodes header information into the write buffer.
   *
   * Header fields are passed as PackedQword pairs (16 bytes each) so that on x86-64 the
   * System V ABI delivers them in XMM registers, enabling the compiler to emit vmovdqu/movups
   * stores instead of individual 8-byte movs.
   *
   * @return Updated pointer to the write buffer after encoding the header.
   */
  QUILL_NODISCARD QUILL_ATTRIBUTE_HOT static std::byte* _encode_header(std::byte* write_buffer, PackedQword ts_meta,
                                                                       PackedQword logger_decoder) noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}
};

using Logger = LoggerImpl<FrontendOptions>;

QUILL_END_EXPORT

#if defined(_WIN32) && defined(_MSC_VER)
  #pragma warning(pop)
#endif

QUILL_END_NAMESPACE
