#pragma once

#include "src/core/sample.hpp"
#include <vector>

namespace lab::filters {

class ExponentialSmoother {
public:
    explicit ExponentialSmoother(double alpha);

    [[nodiscard]] double update(const lab::core::SensorSample& sample) noexcept;
    [[nodiscard]] double current() const noexcept;
    [[nodiscard]] bool initialized() const noexcept;

private:
    double alpha_;
    double state_{0.0};
    bool initialized_{false};
};

[[nodiscard]] std::vector<lab::core::SensorSample> clamp_outliers(
    const std::vector<lab::core::SensorSample>& samples,
    double min_allowed,
    double max_allowed);

}  // namespace lab::filters
