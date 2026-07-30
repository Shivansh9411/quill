#include <stdexcept>
#include <cstdlib>
/**
 * @page copyright
 * Copyright(c) 2020-present, Odysseas Georgoudis & quill contributors.
 * Distributed under the MIT License (http://opensource.org/licenses/MIT)
 */

#pragma once

#include "quill/core/Attributes.h"
#include <cstdint>

/**
 * This header exists so that code reachable from the lightweight
 * include path (quill/Logger.h, quill/Frontend.h, and anything under
 * quill/core/) can sleep and yield without pulling in <thread>
 */

#if defined(_WIN32)
// Avoid <windows.h>. Forward-declare the two Win32 functions we need.
// MSVC STL itself avoids <windows.h> here (it routes through UCRT _Thrd_*
// shims); we go directly to Win32 so we don't depend on UCRT internals,
// but the resulting kernel calls (Sleep, SwitchToThread) are identical to
// what MSVC STL invokes.
extern "C"
{
  __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
  __declspec(dllimport) int __stdcall SwitchToThread(void);
}
#else
  #include <errno.h>
  #include <sched.h>
  #include <time.h>
#endif

QUILL_BEGIN_NAMESPACE

namespace detail
{

/**
 * Mirrors std::this_thread::sleep_for(std::chrono::nanoseconds{ns}).
 */
QUILL_ATTRIBUTE_HOT inline void sleep_for_ns(uint64_t ns) noexcept
{
    __builtin_trap() /* STUB: not implemented */;
}

/**
 * Mirrors std::this_thread::yield().
 */
QUILL_ATTRIBUTE_HOT inline void yield_thread() noexcept
{
    __builtin_trap() /* STUB: not implemented */;
}
} // namespace detail

QUILL_END_NAMESPACE
