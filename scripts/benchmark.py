#!/usr/bin/env python3
"""Compare clean, no-op, and incremental rebuild times for Bazel 9 vs CMake+Ninja."""

import os
import subprocess
import time


def measure(cmd: str) -> float:
    t0 = time.perf_counter()
    subprocess.run(cmd, shell=True, check=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    return time.perf_counter() - t0


def find_tracked_header() -> str:
    tracked_headers = subprocess.check_output(
        ["git", "ls-files", "src/**/*.hpp", "src/*.hpp"], text=True
    ).splitlines()
    if not tracked_headers:
        raise RuntimeError("No tracked C++ headers found under src/")
    for path in sorted(tracked_headers):
        if "/filters/" in path or "/telemetry/" in path:
            return path
    return sorted(tracked_headers)[0]


def main() -> None:
    target_header = find_tracked_header()

    # Warm Bazel server & external Bzlmod fetch so we measure build graph execution
    subprocess.run("bazel fetch //...", shell=True, check=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    subprocess.run("bazel clean", shell=True, check=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)

    bazel_clean = measure("bazel build //...")
    bazel_noop = measure("bazel build //...")
    with open(target_header, "a", encoding="utf-8") as f:
        f.write("\n// benchmark touch\n")
    bazel_inc = measure("bazel build //...")
    subprocess.run(["git", "checkout", "--", target_header], check=True)

    cmake_clean = measure(
        "cmake -S . -B build-bench -G Ninja -DCMAKE_BUILD_TYPE=RelWithDebInfo && "
        "cmake --build build-bench -j$(nproc)"
    )
    cmake_noop = measure("cmake --build build-bench -j$(nproc)")
    with open(target_header, "a", encoding="utf-8") as f:
        f.write("\n// benchmark touch\n")
    cmake_inc = measure("cmake --build build-bench -j$(nproc)")
    subprocess.run(["git", "checkout", "--", target_header], check=True)

    lines = [
        "## Build System Benchmark (Ubuntu 24.04 Runner)",
        "",
        f"Incremental target header: `{target_header}`",
        "",
        "| Build Scenario | Bazel 9 (Bzlmod) | CMake + Ninja |",
        "| :--- | :---: | :---: |",
        f"| **Clean Full Build** | `{bazel_clean:.2f}s` | `{cmake_clean:.2f}s` |",
        f"| **No-Op Incremental Check** | `{bazel_noop:.2f}s` | `{cmake_noop:.2f}s` |",
        f"| **Single Header Touch Rebuild** | `{bazel_inc:.2f}s` | `{cmake_inc:.2f}s` |",
    ]
    report = "\n".join(lines) + "\n"
    print(report)

    summary_path = os.environ.get("GITHUB_STEP_SUMMARY")
    if summary_path:
        with open(summary_path, "a", encoding="utf-8") as summary_file:
            summary_file.write(report)


if __name__ == "__main__":
    main()
