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
```
---

## Enterprise CI/CD Lab: Jenkins + JFrog Artifactory

Alongside GitHub Actions, this repository includes a self-hosted, containerized CI/CD stack (`infra/docker-compose.ci.yml`) modeled after enterprise automotive and semiconductor C++ release pipelines:

```text
GitHub (main)
   │  (SCM Poll / Webhook)
   ▼
Jenkins Controller (jenkins/jenkins:lts, port 8080)
   │  (SSH over isolated Docker bridge network: ci-net)
   ▼
C++ Linux Build Agent (cpp-linux: GCC 14, Bazel 9.3.3, CMake 3.31, Ninja 1.12, JFrog CLI)
   ├── Stage 1: Toolchain & Environment Verification
   ├── Stage 2: Bazel 9 Build & GoogleTest Suite (//...)
   ├── Stage 3: CMake + Ninja Release Build & CTest
   ├── Stage 4: Sanitizer Quality Gate (-fsanitize=address,undefined)
   ├── Stage 5: Release Packaging (bazel-devops-lab-<build>-<sha>.tar.gz + SHA-256)
   └── Stage 6: Binary & Build-Info Promotion ──► JFrog Artifactory OSS (port 8082) + PostgreSQL 16
