#include <stdexcept>
#include <cstdlib>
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

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <new>
#include <type_traits>
#include <utility>

QUILL_BEGIN_NAMESPACE

#if defined(_WIN32) && defined(_MSC_VER)
  // silence msvc warning C4702: unreachable code
  #pragma warning(push)
  #pragma warning(disable : 4702)
#endif

/**
 * @brief Provides serialization (codec) functionality for complex user-defined types.
 *
 * This codec minimizes overhead on the hot-path by directly using std::memcpy or
 * placement new to serialize objects into the SPSC buffer,
 *
 * This approach avoids expensive string formatting on the hot path.
 *
 * Non-trivially-copyable types require a publicly accessible copy or move constructor. A
 * `friend struct quill::DeferredFormatCodec<T>` declaration can make a private default
 * constructor available for the trivially-copyable memcpy recipe, but it does not make private
 * copy or move constructors usable by the backend's format-argument store.
 *
 * @warning For non-trivially-copyable types, copy/move constructors used during encoding or
 *          decoding, and the destructor, must not throw. A failed record remains uncommitted, but
 *          Quill cannot destroy an earlier deferred argument from that record.
 *
 * Thread-Safety for non trivially copyable types:
 * It is the user's responsibility to ensure that an non trivially copyable type remains
 * thread-safe after being copied. For example, if the object contains a `shared_ptr`, ensure that
 * its underlying value will not be modified.
 *
 * Example usage:
 *
 * \code{.cpp}
 * class User
 * {
 * public:
 *   User(std::string name, std::string surname, uint32_t age)
 *     : name(std::move(name)), surname(std::move(surname)), age(age)
 *   {
 *     favorite_colors.push_back("red");
 *     favorite_colors.push_back("blue");
 *     favorite_colors.push_back("green");
 *   };
 *
 *   std::string name;
 *   std::string surname;
 *   uint32_t age;
 *   std::vector<std::string> favorite_colors;
 * };
 *
 * template <>
 * struct fmtquill::formatter<User>
 * {
 *   constexpr auto parse(format_parse_context& ctx) { return ctx.begin(); }
 *
 *   auto format(::User const& user, format_context& ctx) const
 *   {
 *     return fmtquill::format_to(ctx.out(), "Name: {}, Surname: {}, Age: {}, Favorite Colors: {}",
 *                                user.name, user.surname, user.age, user.favorite_colors);
 *   }
 * };
 *
 * template <>
 * struct quill::Codec<User> : quill::DeferredFormatCodec<User>
 * {
 * };
 *
 * int main()
 * {
 *   // ... init code
 *   User user_1{"Super", "User", 1};
 *   LOG_INFO(logger, "User is [{}]", user_1);
 * }
 * \endcode
 */

QUILL_BEGIN_EXPORT

template <typename T>
struct DeferredFormatCodec
{
private:
  // This check takes a `friend struct quill::DeferredFormatCodec<T>` declaration into account,
  // unlike std::is_default_constructible. It supports the documented trivially-copyable recipe
  // whose default constructor is private.
  template <typename U>
  static auto is_default_constructible(int) -> decltype(U(), std::true_type{});

  template <typename>
  static auto is_default_constructible(...) -> std::false_type;

public:
  static constexpr bool use_memcpy =
    std::conjunction_v<std::is_trivially_copyable<T>, decltype(is_default_constructible<T>(0))>;

  static size_t compute_encoded_size(detail::SizeCacheVector&, T const&) noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}

  template <typename Arg>
  static void encode(std::byte*& buffer, detail::SizeCacheVector const&, uint32_t&, Arg&& arg)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  static T decode_arg(std::byte*& buffer)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  static void decode_and_store_arg(std::byte*& buffer, DynamicFormatArgStore* args_store)
  {
    __builtin_trap() /* STUB: not implemented */;
}

private:
  static std::byte* align_pointer(void* pointer, size_t alignment) noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}
};

QUILL_END_EXPORT

#if defined(_WIN32) && defined(_MSC_VER)
  #pragma warning(pop)
#endif

QUILL_END_NAMESPACE
