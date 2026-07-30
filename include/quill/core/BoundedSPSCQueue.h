#include <stdexcept>
#include <cstdlib>
#pragma once

#include "quill/core/Attributes.h"
#include "quill/core/Common.h"
#include "quill/core/MathUtilities.h"
#include "quill/core/QuillError.h"

#include <atomic>
#include <cerrno>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>

#if defined(_WIN32)
  #include <malloc.h>
#else
  #include <sys/mman.h>
  #if defined(__linux__)
    // MAP_HUGE_2MB can be missing from older libc headers; construct it from the kernel ABI
    // values (page size log2, shifted by MAP_HUGE_SHIFT)
    #if !defined(MAP_HUGE_SHIFT)
      #define MAP_HUGE_SHIFT 26
    #endif
    #if !defined(MAP_HUGE_2MB)
      #define MAP_HUGE_2MB (21 << MAP_HUGE_SHIFT)
    #endif
  #endif
#endif

#if defined(QUILL_X86ARCH)
  #if defined(_WIN32)
    #include <intrin.h>
  #else
    #if __has_include(<x86gprintrin.h>)
      #if defined(__GNUC__) && __GNUC__ > 10
        #include <emmintrin.h>
        #include <x86gprintrin.h>
      #elif defined(__clang_major__)
      // clang needs immintrin for _mm_clflushopt
        #include <immintrin.h>
      #endif
    #else
      #include <immintrin.h>
      #include <x86intrin.h>
    #endif
  #endif
#endif

QUILL_BEGIN_NAMESPACE

namespace detail
{

#if defined(_WIN32) && defined(_MSC_VER) && !defined(__GNUC__)
  #pragma warning(push)
  #pragma warning(disable : 4324)
#endif

/**
 * A bounded single producer single consumer ring buffer.
 */
template <typename T>
class BoundedSPSCQueueImpl
{
public:
  using integer_type = T;

  static_assert(integer_type{0} < static_cast<integer_type>(~integer_type{0}),
                "BoundedSPSCQueueImpl integer_type must be unsigned");

  struct WriteReservation
  {
    std::byte* write_buffer{nullptr};
    integer_type writer_pos{0};
    BoundedSPSCQueueImpl* bounded_queue{nullptr};
  };

  QUILL_ATTRIBUTE_HOT explicit BoundedSPSCQueueImpl(integer_type capacity,
                                                    HugePagesPolicy huge_pages_policy = HugePagesPolicy::Never,
                                                    integer_type reader_store_percent = 5)
    : _capacity(_validate_capacity(capacity)),
      _mask(_capacity - 1),
      _bytes_per_batch(static_cast<integer_type>(
        (static_cast<double>(_capacity) * static_cast<double>(reader_store_percent)) / 100.0)),
      _storage(static_cast<std::byte*>(_alloc_aligned(
        2u * static_cast<size_t>(_capacity), QUILL_CACHE_LINE_ALIGNED, huge_pages_policy))),
      _huge_pages_policy(huge_pages_policy)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  ~BoundedSPSCQueueImpl() { _free_aligned(_storage); }

  /**
   * Deleted
   */
  BoundedSPSCQueueImpl(BoundedSPSCQueueImpl const&) = delete;
  BoundedSPSCQueueImpl& operator=(BoundedSPSCQueueImpl const&) = delete;

  QUILL_NODISCARD QUILL_ATTRIBUTE_HOT std::byte* prepare_write(integer_type n) noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}

  QUILL_NODISCARD QUILL_ATTRIBUTE_HOT WriteReservation prepare_write_reserve_cached(integer_type n) noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}

  QUILL_ATTRIBUTE_HOT void finish_write(integer_type n) noexcept {
    __builtin_trap() /* STUB: not implemented */;
}

  QUILL_ATTRIBUTE_HOT void commit_write() noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Finish and commit write as a single function
   */
  QUILL_ATTRIBUTE_HOT void finish_and_commit_write(integer_type n) noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}

  QUILL_ATTRIBUTE_HOT void finish_and_commit_write_reservation(integer_type new_writer_pos) noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}

  QUILL_NODISCARD QUILL_ATTRIBUTE_HOT std::byte* prepare_read() noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}

  QUILL_ATTRIBUTE_HOT void finish_read(integer_type n) noexcept {
    __builtin_trap() /* STUB: not implemented */;
}

  QUILL_ATTRIBUTE_HOT void commit_read() noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Only meant to be called by the reader
   * @return true if the queue is empty
   */
  QUILL_NODISCARD QUILL_ATTRIBUTE_HOT bool empty() const noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}

  QUILL_NODISCARD integer_type capacity() const noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}

  QUILL_NODISCARD HugePagesPolicy huge_pages_policy() const noexcept {
    __builtin_trap() /* STUB: not implemented */;
}

private:
#if defined(QUILL_X86ARCH)
  QUILL_ATTRIBUTE_HOT void _flush_cachelines(integer_type& last, integer_type offset)
  {
    integer_type last_diff = last - (last & QUILL_CACHE_LINE_MASK);
    integer_type const cur_diff = offset - (offset & QUILL_CACHE_LINE_MASK);

    if (cur_diff > last_diff)
    {
      do
      {
        _mm_clflushopt(_storage + (last_diff & _mask));
        last_diff += QUILL_CACHE_LINE_SIZE;
      } while (cur_diff > last_diff);

      last = last_diff;
    }
  }
#endif

  /**
   * align a pointer to the given alignment
   * @param pointer a pointer the object
   * @param alignment a pointer the object
   * @return an aligned pointer for the given object
   */
  QUILL_NODISCARD static std::byte* _align_pointer(void* pointer, size_t alignment) noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Aligned alloc
   * @param size number of bytes to allocate. An integral multiple of alignment
   * @param alignment specifies the alignment. Must be a valid alignment supported by the implementation.
   * @param huge_pages_policy allocate huge pages, only supported on linux
   * @return On success, returns the pointer to the beginning of newly allocated memory.
   * To avoid a memory leak, the returned pointer must be deallocated with _free_aligned().
   * @throws QuillError on failure
   */

  /**
   * Validate the requested capacity before any allocation happens. Called from the member
   * initialiser list so that a bad argument throws before mmap/aligned_malloc leaks memory.
   * The 1024-byte minimum exists on x86 because the constructor warms up cache lines via
   * _mm_prefetch and assumes the backing region is at least that large.
   */
  static integer_type _validate_capacity(QUILL_MAYBE_UNUSED integer_type capacity)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  QUILL_NODISCARD static void* _alloc_aligned(size_t size, size_t alignment,
                                              QUILL_MAYBE_UNUSED HugePagesPolicy huge_pages_policy)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Free aligned memory allocated with _alloc_aligned
   * @param ptr address to aligned memory
   */
  void static _free_aligned(void* ptr) noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}

private:
  static constexpr integer_type QUILL_CACHE_LINE_MASK{QUILL_CACHE_LINE_SIZE - 1};

  integer_type const _capacity;
  integer_type const _mask;
  integer_type const _bytes_per_batch;
  std::byte* const _storage{nullptr};
  HugePagesPolicy const _huge_pages_policy;

  alignas(QUILL_CACHE_LINE_ALIGNED) std::atomic<integer_type> _atomic_writer_pos{0};
  alignas(QUILL_CACHE_LINE_ALIGNED) integer_type _writer_pos{0};
  integer_type _reader_pos_cache_plus_capacity{0};
  integer_type _last_flushed_writer_pos{0};

  alignas(QUILL_CACHE_LINE_ALIGNED) std::atomic<integer_type> _atomic_reader_pos{0};
  alignas(QUILL_CACHE_LINE_ALIGNED) integer_type _reader_pos{0};
  mutable integer_type _writer_pos_cache{0};
  integer_type _last_flushed_reader_pos{0};
};

using BoundedSPSCQueue = BoundedSPSCQueueImpl<size_t>;

#if defined(_WIN32) && defined(_MSC_VER) && !defined(__GNUC__)
  #pragma warning(pop)
#endif

} // namespace detail

QUILL_END_NAMESPACE
