#pragma once

#include <cstdint>
#include <string>

namespace lab::core {

struct SensorSample {
    std::uint64_t timestamp_ms{0};
    double value{0.0};
    std::string sensor_id{};
};

class RingBuffer {
public:
    explicit RingBuffer(std::size_t capacity);

    void push(const SensorSample& sample);
    [[nodiscard]] std::size_t size() const noexcept;
    [[nodiscard]] std::size_t capacity() const noexcept;
    [[nodiscard]] bool empty() const noexcept;
    [[nodiscard]] double mean() const noexcept;
    [[nodiscard]] double min_value() const noexcept;
    [[nodiscard]] double max_value() const noexcept;

private:
    std::size_t capacity_;
    std::size_t head_{0};
    std::size_t count_{0};
    // Flat storage for cache-friendly statistical scans
    double* values_{nullptr};
};

}  // namespace lab::core
