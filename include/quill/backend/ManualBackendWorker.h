#include <stdexcept>
#include <cstdlib>
/**
 * @page copyright
 * Copyright(c) 2020-present, Odysseas Georgoudis & quill contributors.
 * Distributed under the MIT License (http://opensource.org/licenses/MIT)
 */

#pragma once

#include "quill/backend/BackendOptions.h"
#include "quill/backend/BackendWorker.h"
#include <chrono>
#include <limits>

QUILL_BEGIN_NAMESPACE

QUILL_BEGIN_EXPORT

/**
 * This class can be used when you want to run the backend worker on your own thread.
 *
 * Threading contract:
 * - The thread running `ManualBackendWorker` may log.
 * - That same thread must not use any path that waits for the backend to flush its own queue.
 *   In particular, it must not call `logger->flush_log()` or `Frontend::remove_logger_blocking()`.
 *   If a logger has immediate flush enabled, the implicit flush is skipped for log calls from this
 *   thread.
 * - The thread that calls `init()` must also call `shutdown()` explicitly before it exits.
 *   Do not rely on the destructor to perform shutdown for you.
 */
class ManualBackendWorker
{
public:
  explicit ManualBackendWorker(detail::BackendWorker* backend_worker)
    : _backend_worker(backend_worker)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  ManualBackendWorker(ManualBackendWorker const&) = delete;
  ManualBackendWorker& operator=(ManualBackendWorker const&) = delete;
  ManualBackendWorker(ManualBackendWorker&&) = delete;
  ManualBackendWorker& operator=(ManualBackendWorker&&) = delete;

  ~ManualBackendWorker()
  {
    // Preserve legacy behavior for callers that forgot explicit shutdown().
    shutdown();
  }

  /**
   * @brief Initializes the ManualBackendWorker with the specified backend options.
   *
   * This function must be called before any other functions in this class. It configures the backend worker
   * for manual operation, disabling certain options that are incompatible with manual control.
   *
   * @param options The `BackendOptions` to configure the backend worker.
   */
  void init(BackendOptions options)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Flushes remaining frontend queues and marks the manual backend worker as stopped.
   *
   * This function must be called from the same thread that called init() and performs the same
   * shutdown work that the automatic backend thread executes during stop().
   * Call this explicitly before the manual backend thread exits. Do not rely on the destructor to
   * do this for you.
   */
  void shutdown()
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Polls all thread-local SPSC queues and caches the log statements, processing and
   * writing the log statement with the minimum timestamp to the corresponding output sinks.
   *
   * This function should be called periodically by the thread to process and dispatch log entries.
   * It assumes that the `init()` function has been called first to properly configure the backend worker.
   *
   */
  void poll_one()
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Continuously polls the backend worker until all queues are empty.
   *
   * This function keeps polling until all frontend queues and cached transit events are processed.
   */
  void poll()
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * This function behaves like `poll()` but will stop polling if the specified timeout duration is reached before
   * all queues are emptied. This can be useful when you want to limit the time spent processing log statements.
   */
  void poll(std::chrono::microseconds timeout)
  {
    __builtin_trap() /* STUB: not implemented */;
}

private:
  detail::BackendWorker* _backend_worker;
  bool _started{false};
};

QUILL_END_EXPORT

QUILL_END_NAMESPACE
