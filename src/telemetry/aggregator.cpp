#include "src/telemetry/aggregator.hpp"

#include <sstream>

namespace lab::telemetry {

TelemetryAggregator::TelemetryAggregator(std::size_t window_size, double alpha)
    : buffer_(window_size), smoother_(alpha) {}

void TelemetryAggregator::ingest(const std::vector<lab::core::SensorSample>& batch) {
    const auto cleaned = lab::filters::clamp_outliers(batch, -1000.0, 1000.0);
    for (const auto& sample : cleaned) {
        buffer_.push(sample);
        (void)smoother_.update(sample);
        ++total_ingested_;
    }
}

TelemetrySummary TelemetryAggregator::summarize() const noexcept {
    return TelemetrySummary{
        .sample_count = total_ingested_,
        .raw_mean = buffer_.mean(),
        .raw_min = buffer_.min_value(),
        .raw_max = buffer_.max_value(),
        .smoothed_final = smoother_.current(),
    };
}

std::string TelemetryAggregator::to_json() const {
    const auto s = summarize();
    std::ostringstream oss;
    oss << "{"
        << "\"sample_count\":" << s.sample_count << ","
        << "\"raw_mean\":" << s.raw_mean << ","
        << "\"raw_min\":" << s.raw_min << ","
        << "\"raw_max\":" << s.raw_max << ","
        << "\"smoothed_final\":" << s.smoothed_final
        << "}";
    return oss.str();
}

}  // namespace lab::telemetry
