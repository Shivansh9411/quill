/**
 * @page copyright
 * Copyright(c) 2020-present, Odysseas Georgoudis & quill contributors.
 * Distributed under the MIT License (http://opensource.org/licenses/MIT)
 */

#pragma once

#include "quill/core/Attributes.h"
#include "quill/core/Codec.h"
#include "quill/core/DynamicFormatArgStore.h"
#include "quill/core/InlinedVector.h"

#include "quill/bundled/fmt/format.h"
#include "quill/bundled/fmt/std.h"

#include <bitset>
#include <cstddef>
#include <cstdint>

QUILL_BEGIN_NAMESPACE

QUILL_BEGIN_EXPORT

template <size_t N>
struct Codec<std::bitset<N>>
{
private:
  static constexpr size_t encoded_size = (N + 7u) / 8u;

public:
  static size_t compute_encoded_size(detail::SizeCacheVector& conditional_arg_size_cache,
                                     std::bitset<N> const& arg) noexcept
  {
    (void)conditional_arg_size_cache;
    (void)arg;
    return encoded_size;
  }

  static void encode(std::byte*& buffer, detail::SizeCacheVector const& conditional_arg_size_cache,
                     uint32_t& conditional_arg_size_cache_index, std::bitset<N> const& arg) noexcept
  { __builtin_trap() /* STUB: not implemented */; }

  static std::bitset<N> decode_arg(std::byte*& buffer)
  { __builtin_trap() /* STUB: not implemented */; }

  static void decode_and_store_arg(std::byte*& buffer, DynamicFormatArgStore* args_store)
  { __builtin_trap() /* STUB: not implemented */; }
};

QUILL_END_EXPORT

QUILL_END_NAMESPACE
