#include <stdexcept>
#include <cstdlib>
/**
 * @page copyright
 * Copyright(c) 2020-present, Odysseas Georgoudis & quill contributors.
 * Distributed under the MIT License (http://opensource.org/licenses/MIT)
 */

#pragma once

#include "quill/core/Attributes.h"
#include "quill/core/BoundedSPSCQueue.h"
#include "quill/core/Common.h"
#include "quill/core/MathUtilities.h"
#include "quill/core/QuillError.h"

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <string>

QUILL_BEGIN_NAMESPACE

namespace detail
{

#if defined(_WIN32) && defined(_MSC_VER) && !defined(__GNUC__)
  #pragma warning(push)
  #pragma warning(disable : 4324)
#endif

/**
 * A single-producer single-consumer FIFO circular buffer
 *
 * The buffer allows producing and consuming objects
 *
 * Production is wait free.
 *
 * When the internal circular buffer becomes full a new one will be created and the production
 * will continue in the new buffer.
 *
 * Consumption is wait free. If not data is available a special value is returned. If a new
 * buffer is created from the producer the consumer first consumes everything in the old
 * buffer and then moves to the new buffer.
 */
class UnboundedSPSCQueue
{
private:
  /**
   * A node has a buffer and a pointer to the next node
   */
  struct Node
  {
    /**
     * Constructor
     * @param bounded_queue_capacity the capacity of the fixed buffer
     * @param huge_pages_policy enables huge pages
     */
    explicit Node(size_t bounded_queue_capacity, HugePagesPolicy huge_pages_policy)
      : bounded_queue(bounded_queue_capacity, huge_pages_policy)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    /** members */
    std::atomic<Node*> next{nullptr};
    BoundedSPSCQueue bounded_queue;
  };

public:
  struct WriteReservation
  {
    std::byte* write_buffer{nullptr};
    size_t writer_pos{0};
    BoundedSPSCQueue* bounded_queue{nullptr};
  };

  struct ReadResult
  {
    explicit ReadResult(std::byte* read_position) : read_pos(read_position) {
    __builtin_trap() /* STUB: not implemented */;
}

    std::byte* read_pos;
    size_t previous_capacity{0};
    size_t new_capacity{0};
    bool allocation{false};
  };

  /**
   * Constructor
   */
  UnboundedSPSCQueue(size_t initial_bounded_queue_capacity, size_t max_capacity,
                     HugePagesPolicy huge_pages_policy = quill::HugePagesPolicy::Never)
    : _max_capacity(next_power_of_two(max_capacity)),
      _producer(new Node(initial_bounded_queue_capacity, huge_pages_policy)),
      _consumer(_producer)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Deleted
   */
  UnboundedSPSCQueue(UnboundedSPSCQueue const&) = delete;
  UnboundedSPSCQueue& operator=(UnboundedSPSCQueue const&) = delete;

  /**
   * Destructor
   */
  ~UnboundedSPSCQueue()
  {
    // Get the current consumer node
    Node const* current_node = _consumer;

    // Look for extra nodes to delete
    while (current_node != nullptr)
    {
      auto const to_delete = current_node;
      current_node = current_node->next;
      delete to_delete;
    }
  }

  /**
   * Reserve contiguous space for the producer without
   * making it visible to the consumer.
   * @return a valid point to the buffer
   */
  QUILL_NODISCARD QUILL_ATTRIBUTE_HOT std::byte* prepare_write(size_t nbytes)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  QUILL_NODISCARD QUILL_ATTRIBUTE_HOT WriteReservation prepare_write_reserve_cached(size_t nbytes) noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Complement to reserve producer space that makes nbytes starting
   * from the return of reserve producer space visible to the consumer.
   */
  QUILL_ATTRIBUTE_HOT void finish_write(size_t nbytes) noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Commit write to notify the consumer bytes are ready to read
   */
  QUILL_ATTRIBUTE_HOT void commit_write() noexcept {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Finish and commit write as a single function
   */
  QUILL_ATTRIBUTE_HOT void finish_and_commit_write(size_t nbytes) noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}

  QUILL_ATTRIBUTE_HOT void finish_and_commit_write_reservation(size_t new_writer_pos) noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Return the current buffer's capacity
   * @note: producer only
   * @return capacity
   */
  QUILL_NODISCARD size_t producer_capacity() const noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Shrinks the queue if capacity is a valid smaller power of 2.
   * @param capacity New target capacity.
   * @note: producer (frontend) is safe to call this - Do not call on the consumer (the backend worker)
   */
  void shrink(size_t capacity)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Prepare to read from the buffer
   * @return first: pointer to buffer or nullptr, second: a pair of new_capacity, previous_capacity if an allocation
   */
  QUILL_NODISCARD QUILL_ATTRIBUTE_HOT ReadResult prepare_read()
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Consumes the next nbytes in the buffer and frees it back
   * for the producer to reuse.
   */
  QUILL_ATTRIBUTE_HOT void finish_read(size_t nbytes) noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Commit the read to indicate that the bytes are read and are now free to be reused
   */
  QUILL_ATTRIBUTE_HOT void commit_read() noexcept {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Return the current buffer's capacity
   * @note: consumer only
   * @return capacity
   */
  QUILL_NODISCARD size_t capacity() const noexcept {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * checks if the queue is empty
   * @note consumer only
   * @return true if empty, false otherwise
   */
  QUILL_NODISCARD QUILL_ATTRIBUTE_HOT bool empty() const noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}

private:
  /***/
  QUILL_NODISCARD std::byte* _handle_full_queue(size_t nbytes)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /***/
  QUILL_NODISCARD ReadResult _read_next_queue(Node* next_node)
  {
    __builtin_trap() /* STUB: not implemented */;
}

private:
  size_t _max_capacity;

  /** Modified by either the producer or consumer but never both */
  alignas(QUILL_CACHE_LINE_ALIGNED) Node* _producer{nullptr};
  alignas(QUILL_CACHE_LINE_ALIGNED) Node* _consumer{nullptr};
};

#if defined(_WIN32) && defined(_MSC_VER) && !defined(__GNUC__)
  #pragma warning(pop)
#endif

} // namespace detail

QUILL_END_NAMESPACE
