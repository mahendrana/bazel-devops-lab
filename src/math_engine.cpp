#include "include/math_engine.hpp"
#include <stdexcept>

namespace core {

int64_t factorial(int n) {
    if (n < 0) {
        throw std::invalid_argument("n must be non-negative");
    }
    int64_t result = 1;
    for (int i = 2; i <= n; ++i) {
        result *= i;
    }
    return result;
}

}  // namespace core
