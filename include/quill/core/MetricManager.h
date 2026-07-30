#include <stdexcept>
#include <cstdlib>
/**
 * @page copyright
 * Copyright(c) 2020-present, Odysseas Georgoudis & quill contributors.
 * Distributed under the MIT License (http://opensource.org/licenses/MIT)
 */

#pragma once

#include "quill/core/Attributes.h"
#include "quill/core/Metric.h"
#include "quill/core/QuillError.h"
#include "quill/core/Spinlock.h"

#include <algorithm>
#include <memory>
#include <string>
#include <vector>

QUILL_BEGIN_NAMESPACE

namespace detail
{
class MetricManager
{
public:
  MetricManager(MetricManager const&) = delete;
  MetricManager& operator=(MetricManager const&) = delete;

  /***/
  QUILL_EXPORT static MetricManager& instance() noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Creates a new metric.
   *
   * `metric_key` must be unique. `metric_name` must be non-empty but does not need to be unique.
   * Throws if a metric with the same key already exists.
   */
  QUILL_NODISCARD MetricMetadata const* create_metric(std::string const& metric_key, std::string const& metric_name,
                                                      std::vector<MetricLabel> const& labels)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Returns the metric with `metric_key`, creating it from the supplied arguments if it does not
   * yet exist.
   *
   * `metric_key` is the unique identifier. `metric_name` must be non-empty but is not required to
   * be unique.
   *
   * If a metric with the same `metric_key` already exists, the existing metadata is returned as-is
   * and `metric_name` and `labels` are ignored. Callers that need strict matching should use
   * `create_metric()` and handle the throw themselves.
   */
  QUILL_NODISCARD MetricMetadata const* create_or_get_metric(std::string const& metric_key,
                                                             std::string const& metric_name,
                                                             std::vector<MetricLabel> const& labels)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Returns the metric with `metric_key`. Throws if no such metric exists.
   */
  QUILL_NODISCARD MetricMetadata const* get_metric(std::string const& metric_key)
  {
    __builtin_trap() /* STUB: not implemented */;
}

private:
  MetricManager() = default;
  ~MetricManager() = default;

  /***/
  static void _validate_key_and_name(std::string const& metric_key, std::string const& metric_name)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /***/
  QUILL_NODISCARD MetricMetadata const* _insert_metric(std::string const& metric_key, std::string const& metric_name,
                                                       std::vector<MetricLabel> const& labels)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /***/
  QUILL_NODISCARD MetricMetadata const* _find_metric(std::string const& metric_key) const noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}

private:
  std::vector<std::unique_ptr<MetricMetadata>> _metrics;
  mutable Spinlock _spinlock;
};
} // namespace detail

QUILL_END_NAMESPACE
