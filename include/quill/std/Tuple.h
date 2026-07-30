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
#include "quill/bundled/fmt/ranges.h"

#include <cstddef>
#include <cstdint>
#include <tuple>
#include <type_traits>
#include <utility>

QUILL_BEGIN_NAMESPACE

QUILL_BEGIN_EXPORT

template <typename... Types>
struct Codec<std::tuple<Types...>>
{
private:
  using DecodedTuple =
    std::tuple<decltype(Codec<detail::remove_cvref_t<Types>>::decode_arg(std::declval<std::byte*&>()))...>;

  template <size_t... Indices>
  static auto decode_arg_impl(std::byte*& buffer, std::index_sequence<Indices...>)
  {
    // Strip cv qualifiers so const-qualified element types (e.g. std::tuple<int const, ...>)
    // decode through the underlying element codecs, matching compute_encoded_size()/encode()
    // which already decay the element types
    // Brace initialization preserves left-to-right evaluation of the decode calls.
    return DecodedTuple{((void)Indices, Codec<detail::remove_cvref_t<Types>>::decode_arg(buffer))...};
  }

public:
  static size_t compute_encoded_size(detail::SizeCacheVector& conditional_arg_size_cache,
                                     std::tuple<Types...> const& arg)
  {
    size_t total_size{0};

    std::apply(
      [&total_size, &conditional_arg_size_cache](auto const&... elems)
      {
        ((total_size += Codec<std::decay_t<decltype(elems)>>::compute_encoded_size(conditional_arg_size_cache, elems)),
         ...);
      },
      arg);

    return total_size;
  }

  template <typename Arg>
  static void encode(std::byte*& buffer, detail::SizeCacheVector const& conditional_arg_size_cache,
                     uint32_t& conditional_arg_size_cache_index, Arg&& arg)
  { __builtin_trap() /* STUB: not implemented */; }

  static auto decode_arg(std::byte*& buffer)
  { __builtin_trap() /* STUB: not implemented */; }

  static void decode_and_store_arg(std::byte*& buffer, DynamicFormatArgStore* args_store)
  { __builtin_trap() /* STUB: not implemented */; }
};

QUILL_END_EXPORT

QUILL_END_NAMESPACE
