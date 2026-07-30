#include <stdexcept>
#include <cstdlib>
/**
 * @page copyright
 * Copyright(c) 2020-present, Odysseas Georgoudis & quill contributors.
 * Distributed under the MIT License (http://opensource.org/licenses/MIT)
 */

#pragma once

#include "quill/core/Attributes.h"
#include "quill/core/QuillError.h"

#include <cstdint>
#include <cstring>
#include <string>
#include <system_error>
#include <vector>

#if defined(_WIN32)
  #if !defined(WIN32_LEAN_AND_MEAN)
    #define WIN32_LEAN_AND_MEAN
  #endif

  #if !defined(NOMINMAX)
    // Mingw already defines this, so no need to redefine
    #define NOMINMAX
  #endif

  #include <windows.h>

  #include "quill/backend/ThreadUtilities.h"
#elif defined(__APPLE__)
  #include <mach/mach_error.h>
  #include <mach/thread_act.h>
  #include <mach/thread_policy.h>
  #include <pthread.h>
  #include <unistd.h>
#elif defined(__CYGWIN__)
  #include <sched.h>
  #include <unistd.h>
#elif defined(__FreeBSD__) || defined(__DragonFly__) || defined(__OpenBSD__)
  #include <pthread.h>
  #include <pthread_np.h>
  #include <sched.h>
  #include <unistd.h>
#else
  // linux, anything else
  #include <pthread.h>
  #include <sched.h>
  #include <unistd.h>
#endif

QUILL_BEGIN_NAMESPACE

namespace detail
{
// These helpers are used during backend worker setup and run on the backend worker thread.
// They are not part of the normal multi-threaded frontend logging hot path.
/***/
QUILL_ATTRIBUTE_COLD inline void set_cpu_affinity(QUILL_MAYBE_UNUSED std::vector<uint16_t> const& cpu_ids)
{
    __builtin_trap() /* STUB: not implemented */;
}

/***/
QUILL_ATTRIBUTE_COLD inline void set_thread_name(char const* name)
{
    __builtin_trap() /* STUB: not implemented */;
}

/***/
QUILL_NODISCARD QUILL_ATTRIBUTE_COLD inline uint32_t get_process_id() noexcept
{
    __builtin_trap() /* STUB: not implemented */;
}
} // namespace detail

QUILL_END_NAMESPACE
