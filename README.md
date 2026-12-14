# Bazel DevOps Lab — Polyglot C++20 Monorepo & CI/CD Pipeline

[![C++20 Monorepo CI (Bazel 9 & CMake)](https://github.com/mahendrana/bazel-devops-lab/actions/workflows/ci.yml/badge.svg)](https://github.com/mahendrana/bazel-devops-lab/actions/workflows/ci.yml)

Multi-package C++20 sensor telemetry monorepo demonstrating hermetic builds, strict package visibility, build-system parity, containerized delivery, and automated sanitizer gating.

## Architecture
* `//src/core`: Core `SensorSample` types and bounded `RingBuffer` (`visibility` restricted to explicit consumers).
* `//src/filters`: Signal smoothing and threshold filtering depending strictly on `//src/core`.
* `//src/telemetry`: Stream aggregation combining `//src/core` and `//src/filters`.
* `//src/app`: Executable `telemetry_app` binary.
* `//tests`: Unit and integration test suite powered by GoogleTest (`@googletest//:gtest_main`).

## Build & Verification
```bash
# Bazel 9 (Bzlmod) standard test run
bazel test --config=ci //...

# AddressSanitizer + UndefinedBehaviorSanitizer gate
bazel test --config=ci --config=asan //...

# CMake + Ninja parity build & CTest
cmake -S . -B build-cmake -G Ninja -DCMAKE_BUILD_TYPE=RelWithDebInfo
cmake --build build-cmake -j$(nproc)
ctest --test-dir build-cmake --output-on-failure

# Multi-stage Docker build & runtime smoke test
docker build -t bazel-devops-lab .
docker run --rm bazel-devops-lab
