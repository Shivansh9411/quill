#include <stdexcept>
#include <cstdlib>
/**
 * @page copyright
 * Copyright(c) 2020-present, Odysseas Georgoudis & quill contributors.
 * Distributed under the MIT License (http://opensource.org/licenses/MIT)
 */

#pragma once

#include "quill/core/Metric.h"
#include "quill/core/Spinlock.h"
#include "quill/sinks/Sink.h"

#include <prometheus/check_names.h>
#include <prometheus/counter.h>
#include <prometheus/exposer.h>
#include <prometheus/family.h>
#include <prometheus/gauge.h>
#include <prometheus/histogram.h>
#include <prometheus/labels.h>
#include <prometheus/metric_type.h>
#include <prometheus/registry.h>
#include <prometheus/summary.h>

#include <chrono>
#include <cstddef>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <tuple>
#include <type_traits>
#include <unordered_map>
#include <utility>
#include <variant>
#include <vector>

QUILL_BEGIN_NAMESPACE

QUILL_BEGIN_EXPORT

/**
 * @brief Optional sink that forwards Quill metric samples to a prometheus-cpp registry.
 *
 * Only translation units including this header require prometheus-cpp headers and linking against
 * `prometheus-cpp::core` and `prometheus-cpp::pull`. Quill itself does not depend on
 * prometheus-cpp.
 */
class PrometheusSink final : public Sink
{
public:
  using Registry = prometheus::Registry;
  using Exposer = prometheus::Exposer;
  using Labels = prometheus::Labels;
  using HistogramBuckets = std::vector<double>;

  /**
   * Returns `count` linearly-spaced bucket boundaries starting at `start` with step `width`.
   *
   * Example: linear_buckets(0.0, 5.0, 5) -> {0, 5, 10, 15, 20}
   *
   * `start` may be negative. `width` must be > 0 so the sequence is strictly increasing, as
   * Prometheus requires.
   */
  QUILL_NODISCARD static HistogramBuckets linear_buckets(double start, double width, size_t count)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Returns `count` exponentially-spaced bucket boundaries: `start, start*factor, start*factor^2, ...`.
   *
   * Example: exponential_buckets(1.0, 2.0, 5) -> {1, 2, 4, 8, 16}
   * Example: exponential_buckets(0.001, 10.0, 4) -> {0.001, 0.01, 0.1, 1}
   *
   * Use this for quantities that span several orders of magnitude (latencies, sizes). `start` must
   * be > 0 and `factor` must be > 1 so the sequence is strictly increasing, as Prometheus requires.
   */
  QUILL_NODISCARD static HistogramBuckets exponential_buckets(double start, double factor, size_t count)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  struct ExposerConfiguration
  {
    std::string bind_address{"127.0.0.1:8080"};
    size_t num_threads{1};
    std::vector<std::string> server_options;
    std::string uri{"/metrics"};
    CivetCallbacks const* callbacks{nullptr};
  };

  struct Options
  {
    Registry::InsertBehavior insert_behavior{Registry::InsertBehavior::Merge};
    std::optional<ExposerConfiguration> exposer;
  };

  /**
   * A single quantile target for a summary metric.
   *
   * `quantile` is the target rank in [0, 1] (e.g. 0.5 for the median, 0.99 for p99).
   * `error` is the allowed absolute error around that rank used by the CKMS streaming algorithm:
   * smaller `error` produces more accurate quantiles but uses more memory and CPU.
   *
   * Common defaults: `{0.5, 0.05}`, `{0.9, 0.01}`, `{0.99, 0.001}` — these mirror what
   * prometheus-cpp and the official Prometheus client libraries suggest, and match the typical
   * cost/accuracy trade-off (looser error at the median, tighter at the tails).
   */
  struct SummaryQuantile
  {
    double quantile;
    double error;
  };

  using SummaryQuantiles = std::vector<SummaryQuantile>;

  /**
   * Controls how a gauge applies the sample value it receives.
   *
   * - `Set`: replace the gauge with the sample value (the value is the current reading).
   * - `Add`: increment the gauge by the sample value (the value is a delta; pass a negative
   *   sample to subtract).
   * - `Sub`: decrement the gauge by the sample value (the value is a positive magnitude
   *   to remove; equivalent to `Add` with a negated sample).
   */
  enum class GaugeUpdateMode
  {
    Add,
    Set,
    Sub
  };

  explicit PrometheusSink(Registry::InsertBehavior insert_behavior = Registry::InsertBehavior::Merge)
    : _registry(insert_behavior)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  explicit PrometheusSink(ExposerConfiguration const& exposer_config,
                          Registry::InsertBehavior insert_behavior = Registry::InsertBehavior::Merge)
    : _registry(insert_behavior)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  QUILL_NODISCARD Registry& registry() noexcept {
    __builtin_trap() /* STUB: not implemented */;
}

  QUILL_NODISCARD Registry const& registry() const noexcept {
    __builtin_trap() /* STUB: not implemented */;
}

  QUILL_NODISCARD Exposer* exposer() noexcept {
    __builtin_trap() /* STUB: not implemented */;
}

  QUILL_NODISCARD Exposer const* exposer() const noexcept {
    __builtin_trap() /* STUB: not implemented */;
}

  QUILL_NODISCARD std::string const& exposer_scrape_endpoint() const noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}

  QUILL_NODISCARD std::vector<int> exposer_listening_ports() const
  {
    __builtin_trap() /* STUB: not implemented */;
}

  QUILL_NODISCARD bool has_metric(std::string const& metric_key) const
  {
    __builtin_trap() /* STUB: not implemented */;
}

  void register_counter(MetricMetadata const* metric_metadata, std::string help, Labels constant_labels = {})
  {
    __builtin_trap() /* STUB: not implemented */;
}

  void register_gauge(MetricMetadata const* metric_metadata, std::string help,
                      GaugeUpdateMode update_mode = GaugeUpdateMode::Set, Labels constant_labels = {})
  {
    __builtin_trap() /* STUB: not implemented */;
}

  void register_histogram(MetricMetadata const* metric_metadata, std::string help,
                          HistogramBuckets bucket_boundaries, Labels constant_labels = {})
  {
    __builtin_trap() /* STUB: not implemented */;
}

  void register_summary(MetricMetadata const* metric_metadata, std::string help, SummaryQuantiles quantiles,
                        std::chrono::milliseconds max_age = std::chrono::seconds{60},
                        int age_buckets = 5, Labels constant_labels = {})
  {
    __builtin_trap() /* STUB: not implemented */;
}

  bool unregister_metric(MetricMetadata const* metric_metadata)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  bool unregister_metric(std::string const& metric_key)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  void write_log(MacroMetadata const*, uint64_t, std::string_view, std::string_view,
                 std::string const&, std::string_view, LogLevel, std::string_view, std::string_view,
                 std::vector<std::pair<std::string, std::string>> const*, std::string_view, std::string_view) override
  {
    __builtin_trap() /* STUB: not implemented */;
}

  void write_metric(MetricMetadata const* metric_metadata, uint64_t, std::string_view,
                    std::string_view, std::string const&, std::string_view, double value) override
  {
    __builtin_trap() /* STUB: not implemented */;
}

  void flush_sink() noexcept override {
    __builtin_trap() /* STUB: not implemented */;
}

  void run_periodic_tasks() noexcept override {
    __builtin_trap() /* STUB: not implemented */;
}

private:
  QUILL_NODISCARD static std::optional<std::string> _resolve_scrape_bind_address(ExposerConfiguration const& exposer_config)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  QUILL_NODISCARD static std::optional<std::string> _extract_listening_ports_option(std::vector<std::string> const& server_options)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  QUILL_NODISCARD static bool _can_form_scrape_endpoint(std::string const& bind_address) noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}

  QUILL_NODISCARD static bool _bind_address_uses_ephemeral_port(std::string const& bind_address) noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}

  static void _replace_bind_address_port(std::string& bind_address, int port)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  using counter_family_t = prometheus::Family<prometheus::Counter>;
  using gauge_family_t = prometheus::Family<prometheus::Gauge>;
  using histogram_family_t = prometheus::Family<prometheus::Histogram>;
  using summary_family_t = prometheus::Family<prometheus::Summary>;

  struct FamilyKey
  {
    prometheus::MetricType type;
    std::string metric_name;
    Labels constant_labels;
  };

  struct RegisteredCounter
  {
    FamilyKey family_key;
    prometheus::Counter* metric;
  };

  struct RegisteredGauge
  {
    FamilyKey family_key;
    prometheus::Gauge* metric;
    GaugeUpdateMode update_mode;
  };

  struct RegisteredHistogram
  {
    FamilyKey family_key;
    prometheus::Histogram* metric;
  };

  struct RegisteredSummary
  {
    FamilyKey family_key;
    prometheus::Summary* metric;
  };

  using family_variant_t =
    std::variant<counter_family_t*, gauge_family_t*, histogram_family_t*, summary_family_t*>;

  using metric_variant_t =
    std::variant<RegisteredCounter, RegisteredGauge, RegisteredHistogram, RegisteredSummary>;

  struct FamilyHandle
  {
    std::string help;
    size_t metric_count{0};
    family_variant_t family;
  };

private:
  bool _unregister_metric(MetricMetadata const* metric_metadata)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  void _erase_metric(std::unordered_map<std::string, MetricMetadata const*>::iterator metric_key_it,
                     std::unordered_map<MetricMetadata const*, metric_variant_t>::iterator metric_it)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  friend bool operator<(FamilyKey const& lhs, FamilyKey const& rhs) noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}

  static MetricMetadata const& _validate_metric_metadata(MetricMetadata const* metric_metadata)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  void _ensure_metric_not_registered(std::string const& metric_key) const
  {
    __builtin_trap() /* STUB: not implemented */;
}

  template <typename TFamily, typename TAdder>
  void _register_metric(MetricMetadata const* metric_metadata, prometheus::MetricType metric_type,
                        std::string help, Labels constant_labels, TAdder adder)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  static Labels _make_metric_labels(MetricMetadata const& metric_metadata)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  static void _validate_prometheus_metadata(prometheus::MetricType metric_type, std::string const& metric_name,
                                            Labels const& constant_labels, Labels const& metric_labels)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  static prometheus::Summary::Quantiles _to_prometheus_quantiles(SummaryQuantiles const& quantiles)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  template <typename TFamily>
  FamilyHandle& _get_or_create_family(FamilyKey const& family_key, std::string help)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  static void _remove_metric_from_family(FamilyHandle& family_handle, RegisteredCounter const& registered_metric)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  static void _remove_metric_from_family(FamilyHandle& family_handle, RegisteredGauge const& registered_metric)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  static void _remove_metric_from_family(FamilyHandle& family_handle, RegisteredHistogram const& registered_metric)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  static void _remove_metric_from_family(FamilyHandle& family_handle, RegisteredSummary const& registered_metric)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  static void _apply_sample(RegisteredCounter& registered_metric, double value)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  static void _apply_sample(RegisteredGauge& registered_metric, double value)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  static void _apply_sample(RegisteredHistogram& registered_metric, double value)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  static void _apply_sample(RegisteredSummary& registered_metric, double value)
  {
    __builtin_trap() /* STUB: not implemented */;
}

private:
  Registry _registry;
  std::shared_ptr<prometheus::Collectable> _registry_collectable{
    &_registry, [](prometheus::Collectable*) noexcept {}};
  std::unique_ptr<Exposer> _exposer;
  std::string _exposer_scrape_endpoint;
  mutable detail::Spinlock _spinlock;
  std::map<FamilyKey, FamilyHandle> _families;
  std::unordered_map<MetricMetadata const*, metric_variant_t> _metrics;
  std::unordered_map<std::string, MetricMetadata const*> _metric_keys;
};

QUILL_END_EXPORT

QUILL_END_NAMESPACE
