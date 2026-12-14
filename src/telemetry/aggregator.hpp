#pragma once

#include "src/core/sample.hpp"
#include "src/filters/signal_filter.hpp"

#include <string>
#include <vector>

namespace lab::telemetry {

struct TelemetrySummary {
    std::size_t sample_count{0};
    double raw_mean{0.0};
    double raw_min{0.0};
    double raw_max{0.0};
    double smoothed_final{0.0};
};

class TelemetryAggregator {
public:
    TelemetryAggregator(std::size_t window_size, double alpha);

    void ingest(const std::vector<lab::core::SensorSample>& batch);
    [[nodiscard]] TelemetrySummary summarize() const noexcept;
    [[nodiscard]] std::string to_json() const;

private:
    lab::core::RingBuffer buffer_;
    lab::filters::ExponentialSmoother smoother_;
    std::size_t total_ingested_{0};
};

}  // namespace lab::telemetry
