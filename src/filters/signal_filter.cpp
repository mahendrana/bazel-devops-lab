#include "src/filters/signal_filter.hpp"

#include <algorithm>
#include <stdexcept>

namespace lab::filters {

ExponentialSmoother::ExponentialSmoother(double alpha) : alpha_(alpha) {
    if (alpha_ <= 0.0 || alpha_ > 1.0) {
        throw std::invalid_argument("alpha must be in (0.0, 1.0]");
    }
}

double ExponentialSmoother::update(const lab::core::SensorSample& sample) noexcept {
    if (!initialized_) {
        state_ = sample.value;
        initialized_ = true;
    } else {
        state_ = alpha_ * sample.value + (1.0 - alpha_) * state_;
    }
    return state_;
}

double ExponentialSmoother::current() const noexcept { return state_; }
bool ExponentialSmoother::initialized() const noexcept { return initialized_; }

std::vector<lab::core::SensorSample> clamp_outliers(
    const std::vector<lab::core::SensorSample>& samples,
    double min_allowed,
    double max_allowed) {
    std::vector<lab::core::SensorSample> out;
    out.reserve(samples.size());
    for (const auto& s : samples) {
        auto copy = s;
        copy.value = std::clamp(copy.value, min_allowed, max_allowed);
        out.push_back(std::move(copy));
    }
    return out;
}

}  // namespace lab::filters
