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

#include <cerrno>
#include <cstring>
#include <ctime>
#include <string>

QUILL_BEGIN_NAMESPACE

namespace detail
{
/**
 * Portable gmtime_r or _s per operating system
 * @param timer to a time_t object to convert
 * @param buf to a struct tm object to store the result
 * @return copy of the buf pointer, or throws on error
 * @throws std::system_error on failure
 */
inline tm* gmtime_rs(time_t const* timer, tm* buf)
{
    __builtin_trap() /* STUB: not implemented */;
}

/**
 * Portable localtime_r or _s per operating system
 * @param timer to a time_t object to convert
 * @param buf to a struct tm object to store the result
 * @return copy of the buf pointer, or throws on error
 * @throws std::system_error on failure
 */
inline tm* localtime_rs(time_t const* timer, tm* buf)
{
    __builtin_trap() /* STUB: not implemented */;
}

/**
 * inverses of gmtime
 * @param tm struct tm to convert
 * @throws on invalid input
 */
inline time_t timegm(tm* tm)
{
    __builtin_trap() /* STUB: not implemented */;
}
} // namespace detail

QUILL_END_NAMESPACE
