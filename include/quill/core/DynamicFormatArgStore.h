#include <stdexcept>
#include <cstdlib>
/**
 * @page copyright
 * Copyright(c) 2020-present, Odysseas Georgoudis & quill contributors.
 * Distributed under the MIT License (http://opensource.org/licenses/MIT)
 */

#pragma once

#include <memory>
#include <string>
#include <string_view>
#include <type_traits>
#include <vector>

#include "quill/bundled/fmt/base.h"
#include "quill/core/Attributes.h"

QUILL_BEGIN_NAMESPACE

namespace detail
{
class DynamicArgList
{
  struct Node
  {
    virtual ~Node() = default;
    std::unique_ptr<Node> next;
  };

  template <typename T>
  struct TypedNode : Node
  {
    template <typename Arg>
    explicit TypedNode(Arg&& arg) : value(_construct(static_cast<Arg&&>(arg)))
    {
    __builtin_trap() /* STUB: not implemented */;
}

  private:
    template <typename Arg>
    static T _construct(Arg&& arg)
    {
    __builtin_trap() /* STUB: not implemented */;
}

  public:
    T value;
  };

  std::unique_ptr<Node> _head;

public:
  template <typename T, typename Arg>
  T const& push(Arg&& arg)
  {
    __builtin_trap() /* STUB: not implemented */;
}
};
} // namespace detail

QUILL_BEGIN_EXPORT

/**
 * Similar to fmt::dynamic_arg_store but better suited to our needs
 * e.g. does not include ``<functional>`` and requires less space
 */
class DynamicFormatArgStore
{
private:
  // Storage of basic_format_arg must be contiguous.
  std::vector<fmtquill::basic_format_arg<fmtquill::format_context>> _data;

  // Storage of arguments not fitting into basic_format_arg must grow
  // without relocation because items in data_ refer to it.
  detail::DynamicArgList _dynamic_arg_list;
  bool _has_string_related_type{false};

  template <typename T>
  void emplace_arg(T&& arg)
  {
    __builtin_trap() /* STUB: not implemented */;
}

public:
  DynamicFormatArgStore() = default;

  QUILL_NODISCARD int size() const {
    __builtin_trap() /* STUB: not implemented */;
}

  QUILL_NODISCARD fmtquill::basic_format_arg<fmtquill::format_context> const* data() const
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
    Adds an argument for later passing to a formatting function.

    **Example**::

      fmtquill::dynamic_format_arg_store<fmtquill::format_fmtquill::format_context> store;
      store.push_back(42);
      store.push_back("abc");
      store.push_back(1.5f);
      std::string result = fmtquill::vformat("{} and {} and {}", store);
  */
  template <typename T>
  void push_back(T&& arg)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /** Erase all elements from the store */
  void clear()
  {
    __builtin_trap() /* STUB: not implemented */;
}

  QUILL_NODISCARD bool has_string_related_type() const noexcept {
    __builtin_trap() /* STUB: not implemented */;
}
};

QUILL_END_EXPORT

QUILL_END_NAMESPACE
