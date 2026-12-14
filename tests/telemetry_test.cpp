#include <gtest/gtest.h>

#include "src/core/sample.hpp"
#include "src/filters/signal_filter.hpp"
#include "src/telemetry/aggregator.hpp"

TEST(CoreRingBufferTest, ComputesStatsAndWrapsAround) {
    lab::core::RingBuffer buf(3);
    EXPECT_TRUE(buf.empty());

    buf.push({100, 10.0, "s1"});
    buf.push({200, 20.0, "s1"});
    buf.push({300, 30.0, "s1"});
    buf.push({400, 40.0, "s1"});  // overwrites 10.0 -> {40, 20, 30}

    EXPECT_EQ(buf.size(), 3u);
    EXPECT_DOUBLE_EQ(buf.mean(), 30.0);
    EXPECT_DOUBLE_EQ(buf.min_value(), 20.0);
    EXPECT_DOUBLE_EQ(buf.max_value(), 40.0);
}

TEST(FiltersTest, ClampsOutliersAndSmooths) {
    std::vector<lab::core::SensorSample> raw = {
        {1, -5000.0, "s1"},
        {2, 5000.0, "s1"},
    };
    const auto clamped = lab::filters::clamp_outliers(raw, -100.0, 100.0);
    ASSERT_EQ(clamped.size(), 2u);
    EXPECT_DOUBLE_EQ(clamped[0].value, -100.0);
    EXPECT_DOUBLE_EQ(clamped[1].value, 100.0);

    lab::filters::ExponentialSmoother smoother(0.5);
    EXPECT_DOUBLE_EQ(smoother.update(clamped[0]), -100.0);
    EXPECT_DOUBLE_EQ(smoother.update(clamped[1]), 0.0);
}

TEST(TelemetryAggregatorTest, SummarizesBatchIntoJson) {
    lab::telemetry::TelemetryAggregator agg(4, 0.5);
    agg.ingest({
        {10, 10.0, "ecu"},
        {20, 20.0, "ecu"},
    });

    const auto summary = agg.summarize();
    EXPECT_EQ(summary.sample_count, 2u);
    EXPECT_DOUBLE_EQ(summary.raw_mean, 15.0);
    EXPECT_DOUBLE_EQ(summary.smoothed_final, 15.0);
    EXPECT_NE(agg.to_json().find("\"sample_count\":2"), std::string::npos);
}
