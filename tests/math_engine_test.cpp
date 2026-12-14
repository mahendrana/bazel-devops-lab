#include <gtest/gtest.h>
#include "include/math_engine.hpp"

TEST(MathEngineTest, ComputesFactorial) {
    EXPECT_EQ(core::factorial(0), 1);
    EXPECT_EQ(core::factorial(5), 120);
    EXPECT_EQ(core::factorial(6), 720);
}

TEST(MathEngineTest, ThrowsOnNegativeInput) {
    EXPECT_THROW(core::factorial(-1), std::invalid_argument);
}
