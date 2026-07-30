#include <stdexcept>
#include <cstdlib>
/**
 * @page copyright
 * Copyright(c) 2020-present, Odysseas Georgoudis & quill contributors.
 * Distributed under the MIT License (http://opensource.org/licenses/MIT)
 */

#pragma once

#include <cstddef>
#include <map>
#include <string>
#include <string_view>

#include "quill/core/Attributes.h"
#include "quill/core/QuillError.h"

QUILL_BEGIN_NAMESPACE

namespace detail
{
class BackendMdcState
{
public:
  explicit BackendMdcState(std::string const& pattern) : _format_parts(pattern) {
    __builtin_trap() /* STUB: not implemented */;
}

  void set(std::string_view key, std::string_view value)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  void erase(std::string_view key) {
    __builtin_trap() /* STUB: not implemented */;
}

  void clear()
  {
    __builtin_trap() /* STUB: not implemented */;
}

  QUILL_NODISCARD std::string_view formatted_mdc() const noexcept {
    __builtin_trap() /* STUB: not implemented */;
}

  QUILL_NODISCARD bool empty() const noexcept {
    __builtin_trap() /* STUB: not implemented */;
}

  void rebuild_formatted_mdc()
  {
    __builtin_trap() /* STUB: not implemented */;
}

private:
  struct FormatParts
  {
    std::string prefix;
    std::string kv_sep;
    std::string field_sep;
    std::string suffix;

    explicit FormatParts(std::string const& pattern)
    {
    __builtin_trap() /* STUB: not implemented */;
}

  private:
    bool _set_from_pattern(std::string_view pattern)
    {
    __builtin_trap() /* STUB: not implemented */;
}
  };

  FormatParts _format_parts;
  std::map<std::string, std::string> _fields;
  std::string _formatted_mdc;
};
} // namespace detail

QUILL_END_NAMESPACE
