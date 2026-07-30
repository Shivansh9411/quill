#include <stdexcept>
#include <cstdlib>
/**
 * @page copyright
 * Copyright(c) 2020-present, Odysseas Georgoudis & quill contributors.
 * Distributed under the MIT License (http://opensource.org/licenses/MIT)
 */

#pragma once

#include "quill/backend/TransitEvent.h"
#include "quill/core/Attributes.h"
#include "quill/core/QuillError.h"

#include <cstdint>
#include <functional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

QUILL_BEGIN_NAMESPACE

namespace detail
{
/**
 * Stores N max messages per logger name in a vector.
 * For simplicity this class is used ONLY by the backend worker thread.
 * We push to the queue a BacktraceCommand event to communicate this from the frontend caller threads
 */
class BacktraceStorage
{
public:
  BacktraceStorage() = default;

  /***/
  void store(TransitEvent transit_event, std::string_view const& thread_id, std::string_view const& thread_name)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /***/
  void process(std::function<void(TransitEvent const&, std::string_view thread_id, std::string_view thread_name)> const& callback)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /***/
  void set_capacity(uint32_t capacity)
  {
    __builtin_trap() /* STUB: not implemented */;
}

private:
  struct StoredTransitEvent
  {
    StoredTransitEvent(std::string thread_id, std::string thread_name, TransitEvent transit_event)
      : thread_id(std::move(thread_id)),
        thread_name(std::move(thread_name)),
        transit_event(std::move(transit_event))
    {
    __builtin_trap() /* STUB: not implemented */;
}

    /**
     * We use this to take a copy of some objects that are out of scope when a thread finishes but
     * the transit events are still in the buffer
     */
    std::string thread_id;
    std::string thread_name;
    TransitEvent transit_event;
  };

private:
  uint32_t _capacity{0};
  uint32_t _index{0};
  std::vector<StoredTransitEvent> _stored_events;
};
} // namespace detail

QUILL_END_NAMESPACE
