#include <stdexcept>
#include <cstdlib>
/**
 * @page copyright
 * Copyright(c) 2020-present, Odysseas Georgoudis & quill contributors.
 * Distributed under the MIT License (http://opensource.org/licenses/MIT)
 */

#pragma once

#if defined(_WIN32)
  #if !defined(WIN32_LEAN_AND_MEAN)
    #define WIN32_LEAN_AND_MEAN
  #endif

  #if !defined(NOMINMAX)
    // Mingw already defines this, so no need to redefine
    #define NOMINMAX
  #endif

  #include <windows.h>
#elif defined(__ANDROID__)
// No lock support on Android (no /tmp)
#else
  #include <cerrno>
  #include <cstring>
  #include <fcntl.h>
  #include <sys/file.h>
  #include <unistd.h>
#endif

#include "quill/core/Attributes.h"
#include "quill/core/QuillError.h"
#include "quill/core/ThreadPrimitives.h"

#include <string>

QUILL_BEGIN_NAMESPACE

namespace detail
{
/**
 * @brief Ensures that only one instance of the backend worker is active.
 *
 * This class provides a mechanism to prevent multiple instances of the backend worker
 * from running within the same process. This can occur due to inconsistent linkage
 * (e.g., mixing static and shared libraries), potentially leading to duplicate backend
 * worker threads and unexpected behavior.
 *
 * On Windows, it utilizes a named mutex. On POSIX systems (Linux, macOS), it uses
 * flock() on a lock file in /tmp. The kernel automatically releases the lock when the
 * process exits, even on kill -9, so no stale locks are left behind.
 *
 * Disabled on Android, which lacks /tmp.
 */
class BackendWorkerLock
{
public:
  /***/
  explicit BackendWorkerLock(std::string const& pid)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /***/
  ~BackendWorkerLock()
  {
#if defined(_WIN32)
    if (_handle != nullptr)
    {
      ReleaseMutex(_handle);
      CloseHandle(_handle);
      _handle = nullptr;
    }
#elif defined(__ANDROID__)
    // disabled
#else
    if (_fd != -1)
    {
      // Unlink while the lock is still held so the file is removed before anyone else
      // can acquire the same path. On kill -9 the kernel releases the flock but the
      // file remains on disk — harmless, /tmp is cleaned on reboot.
      unlink(_path.data());

      // Closing the fd releases the flock automatically.
      close(_fd);
      _fd = -1;
    }
#endif
  }

  // Disable copy and assignment.
  BackendWorkerLock(BackendWorkerLock const&) = delete;
  BackendWorkerLock& operator=(BackendWorkerLock const&) = delete;

private:
#if defined(_WIN32)
  HANDLE _handle{nullptr};
#elif defined(__ANDROID__)
  // disabled
#else
  int _fd{-1};
  std::string _path;
#endif
};
} // namespace detail

QUILL_END_NAMESPACE
