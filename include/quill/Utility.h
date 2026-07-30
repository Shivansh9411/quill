#include <stdexcept>
#include <cstdlib>
/**
 * @page copyright
 * Copyright(c) 2020-present, Odysseas Georgoudis & quill contributors.
 * Distributed under the MIT License (http://opensource.org/licenses/MIT)
 */

#pragma once

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>

#include "quill/core/Attributes.h"
#include "quill/core/QuillError.h"

QUILL_BEGIN_NAMESPACE

QUILL_BEGIN_EXPORT

namespace utility
{
/**
 * @brief Escapes a single CSV field according to RFC 4180.
 *
 * CsvWriter::append_row() writes fields verbatim; a string field containing a comma, double
 * quote or line break would corrupt the CSV structure. This opt-in helper wraps such a field
 * in double quotes and doubles any embedded double quotes. Fields without special characters
 * are returned unchanged.
 *
 * @note The helper returns a new std::string; when used on the hot path prefer calling it only
 * for fields that can actually contain special characters.
 *
 * @param field The field value to escape.
 * @return The escaped field value.
 */
QUILL_NODISCARD inline std::string csv_escape_field(std::string_view field)
{
    __builtin_trap() /* STUB: not implemented */;
}

/**
 * @brief Formats the given buffer to hexadecimal representation.
 *
 * This function converts the contents of the input buffer to a hexadecimal string.
 *
 * @param buffer Pointer to the input buffer.
 * @param size Size of the input buffer.
 * @param uppercase If true, use uppercase hex characters (A-F); if false, use lowercase (a-f).
 * @param space_delim If true, adds space between each byte in the output; if false, outputs continuous hex string.
 * @return A string containing the hexadecimal representation of the given buffer.
 */
template <typename T>
QUILL_NODISCARD std::string to_hex(T const* buffer, size_t size, bool uppercase = true, bool space_delim = true)
{
    __builtin_trap() /* STUB: not implemented */;
}
} // namespace utility

QUILL_END_EXPORT

QUILL_END_NAMESPACE

#ifndef QUILL_DEFINE_SEQUENTIAL_THREAD_ID
  #if defined(QUILL_USE_SEQUENTIAL_THREAD_ID)
    #define QUILL_DEFINE_SEQUENTIAL_THREAD_ID                                                      \
      QUILL_BEGIN_NAMESPACE                                                                        \
      namespace detail                                                                             \
      {                                                                                            \
      std::atomic<uint32_t> g_next_thread_id{0};                                                   \
      QUILL_THREAD_LOCAL uint32_t g_cached_thread_id{0};                                           \
      }                                                                                            \
      QUILL_END_NAMESPACE
  #else
    #define QUILL_DEFINE_SEQUENTIAL_THREAD_ID
  #endif
#endif
