#include <stdexcept>
#include <cstdlib>
/**
 * @page copyright
 * Copyright(c) 2020-present, Odysseas Georgoudis & quill contributors.
 * Distributed under the MIT License (http://opensource.org/licenses/MIT)
 */

#pragma once

#include "quill/backend/TransitEvent.h"
#include "quill/bundled/fmt/format.h" // for assert_fail
#include "quill/core/Attributes.h"
#include "quill/core/MathUtilities.h"
#include "quill/core/QuillError.h"

#include <cstddef>
#include <vector>

QUILL_BEGIN_NAMESPACE

namespace detail
{

class TransitEventBuffer
{
public:
  explicit TransitEventBuffer(size_t initial_capacity)
    : _initial_capacity(next_power_of_two(initial_capacity)), _mask(_initial_capacity - 1u), _storage(_initial_capacity)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  TransitEventBuffer(TransitEventBuffer const&) = delete;
  TransitEventBuffer& operator=(TransitEventBuffer const&) = delete;

  // Move constructor
  TransitEventBuffer(TransitEventBuffer&& other) noexcept
    : _initial_capacity(other._initial_capacity),
      _mask(other._mask),
      _reader_pos(other._reader_pos),
      _writer_pos(other._writer_pos),
      _shrink_requested(other._shrink_requested),
      _storage(std::move(other._storage))
  {
    other._mask = 0;
    other._reader_pos = 0;
    other._writer_pos = 0;
    other._shrink_requested = false;
  }

  // Move assignment operator
  TransitEventBuffer& operator=(TransitEventBuffer&& other) noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}

  QUILL_NODISCARD QUILL_ATTRIBUTE_HOT TransitEvent* front() noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}

  QUILL_ATTRIBUTE_HOT void pop_front() noexcept {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Expands the buffer when full, so it can throw on allocation failure
   */
  QUILL_NODISCARD QUILL_ATTRIBUTE_HOT TransitEvent* back()
  {
    __builtin_trap() /* STUB: not implemented */;
}

  QUILL_ATTRIBUTE_HOT void push_back() noexcept {
    __builtin_trap() /* STUB: not implemented */;
}

  QUILL_NODISCARD QUILL_ATTRIBUTE_HOT size_t size() const noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}

  QUILL_NODISCARD QUILL_ATTRIBUTE_HOT size_t capacity() const noexcept {
    __builtin_trap() /* STUB: not implemented */;
}

  QUILL_NODISCARD QUILL_ATTRIBUTE_HOT bool empty() const noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}

  void request_shrink() noexcept {
    __builtin_trap() /* STUB: not implemented */;
}

  void try_shrink()
  {
    __builtin_trap() /* STUB: not implemented */;
}

private:
  void _expand()
  {
    __builtin_trap() /* STUB: not implemented */;
}

  size_t _initial_capacity;
  size_t _mask;
  size_t _reader_pos{0};
  size_t _writer_pos{0};
  bool _shrink_requested{false};

  // _storage is used as a fixed-size array of ring capacity elements (always a power of two,
  // with _mask being capacity - 1). It is never resized in place; expansion and shrinking
  // replace it with a new vector
  std::vector<TransitEvent> _storage;
};

} // namespace detail

QUILL_END_NAMESPACE
