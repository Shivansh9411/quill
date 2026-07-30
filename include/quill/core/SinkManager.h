#include <stdexcept>
#include <cstdlib>
/**
 * @page copyright
 * Copyright(c) 2020-present, Odysseas Georgoudis & quill contributors.
 * Distributed under the MIT License (http://opensource.org/licenses/MIT)
 */

#pragma once

#include "quill/core/Attributes.h"
#include "quill/core/Filesystem.h"
#include "quill/core/QuillError.h"
#include "quill/core/Spinlock.h"
#include "quill/core/ThreadPrimitives.h"

#include <algorithm>
#include <cstdint>
#include <memory>
#include <string>
#include <type_traits>
#include <vector>

QUILL_BEGIN_NAMESPACE

QUILL_BEGIN_EXPORT

/** Forward declarations **/
class FileSink;
class Sink;

QUILL_END_EXPORT

namespace detail
{
class SinkManager
{
private:
  struct SinkInfo
  {
    explicit SinkInfo() = default;
    SinkInfo(std::string sid, std::weak_ptr<Sink> sptr)
      : sink_id(static_cast<std::string&&>(sid)), sink_ptr(static_cast<std::weak_ptr<Sink>&&>(sptr)) {
    __builtin_trap() /* STUB: not implemented */;
};

    std::string sink_id;
    std::weak_ptr<Sink> sink_ptr;
  };

public:
  SinkManager(SinkManager const&) = delete;
  SinkManager& operator=(SinkManager const&) = delete;

  /***/
  QUILL_EXPORT static SinkManager& instance() noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /***/
  QUILL_NODISCARD std::shared_ptr<Sink> get_sink(std::string const& sink_name) const
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * @brief Creates a new sink with the given name.
   * @throws QuillError if a sink with the same name already exists.
   */
  template <typename TSink, typename... Args>
  std::shared_ptr<Sink> create_sink(std::string const& sink_name, Args&&... args)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * @brief Creates a new sink or returns an existing one with the given name.
   * @note If a compatible sink with the specified name already exists, it is returned and the
   *       provided constructor arguments are ignored.
   * @throws QuillError if an incompatible sink exists and RTTI is enabled.
   * @warning Without RTTI the type mismatch cannot be diagnosed; callers must keep sink names and
   *          requested types compatible.
   */
  template <typename TSink, typename... Args>
  std::shared_ptr<Sink> create_or_get_sink(std::string const& sink_name, Args&&... args)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /***/
  uint32_t cleanup_unused_sinks()
  {
    __builtin_trap() /* STUB: not implemented */;
}

private:
  template <typename TSink>
  static std::string _normalized_sink_name(std::string const& sink_name)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  SinkManager() = default;
  ~SinkManager() = default;

  QUILL_NODISCARD std::shared_ptr<Sink> _reserve_sink_id_for_creation(std::string const& sink_name,
                                                                      std::string const& sink_id, bool return_existing)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  template <typename TSink, typename... Args>
  std::shared_ptr<Sink> _create_reserved_sink(std::string const& sink_id, Args&&... args)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  template <typename TSink, typename... Args>
  static std::shared_ptr<Sink> _create_sink_instance(std::string const& sink_id, Args&&... args)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  void _publish_created_sink(std::string const& sink_id, std::shared_ptr<Sink> const& sink)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  void _remove_pending_sink(std::string const& sink_id) noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /***/
  void _insert_sink(std::string const& sink_name, std::shared_ptr<Sink> const& sink)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  QUILL_NODISCARD bool _try_mark_sink_pending(std::string const& sink_name)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  void _erase_pending_sink(std::string const& sink_name) noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /***/
  QUILL_NODISCARD std::shared_ptr<Sink> _find_sink(std::string const& target) const noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}

private:
  std::vector<SinkInfo> _sinks;
  std::vector<std::string> _pending_sink_ids;
  mutable Spinlock _spinlock;
};
} // namespace detail

QUILL_END_NAMESPACE
