#include "src/core/sample.hpp"

#include <algorithm>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <vector>

namespace lab::core {

RingBuffer::RingBuffer(std::size_t capacity) : capacity_(capacity) {
    if (capacity_ == 0) {
        throw std::invalid_argument("RingBuffer capacity must be > 0");
    }
    values_ = new double[capacity_]{};
}

void RingBuffer::push(const SensorSample& sample) {
    values_[head_] = sample.value;
    head_ = (head_ + 1) % capacity_;
    if (count_ < capacity_) {
        ++count_;
    }
}

std::size_t RingBuffer::size() const noexcept { return count_; }
std::size_t RingBuffer::capacity() const noexcept { return capacity_; }
bool RingBuffer::empty() const noexcept { return count_ == 0; }

double RingBuffer::mean() const noexcept {
    if (count_ == 0) return 0.0;
    double sum = 0.0;
    for (std::size_t i = 0; i < count_; ++i) {
        sum += values_[i];
    }
    return sum / static_cast<double>(count_);
}

double RingBuffer::min_value() const noexcept {
    if (count_ == 0) return 0.0;
    double result = std::numeric_limits<double>::max();
    for (std::size_t i = 0; i < count_; ++i) {
        result = std::min(result, values_[i]);
    }
    return result;
}

double RingBuffer::max_value() const noexcept {
    if (count_ == 0) return 0.0;
    double result = std::numeric_limits<double>::lowest();
    for (std::size_t i = 0; i < count_; ++i) {
        result = std::max(result, values_[i]);
    }
    return result;
}

}  // namespace lab::core
