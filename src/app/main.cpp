#include "src/telemetry/aggregator.hpp"

#include <cmath>
#include <iostream>
#include <vector>

int main() {
    lab::telemetry::TelemetryAggregator aggregator(/*window_size=*/64, /*alpha=*/0.25);

    std::vector<lab::core::SensorSample> batch;
    batch.reserve(100);
    for (int i = 0; i < 100; ++i) {
        const double val = 50.0 + 10.0 * std::sin(static_cast<double>(i) * 0.1);
        batch.push_back(lab::core::SensorSample{
            .timestamp_ms = static_cast<std::uint64_t>(i * 10),
            .value = val,
            .sensor_id = "ecu_temp_01",
        });
    }

    aggregator.ingest(batch);
    std::cout << aggregator.to_json() << '\n';
    return 0;
}
