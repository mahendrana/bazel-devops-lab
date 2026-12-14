#!/usr/bin/env python3
import pathlib
import shutil
import subprocess
import time

ROOT = pathlib.Path(__file__).resolve().parent.parent
APP_CPP = ROOT / "src" / "app" / "main.cpp"
CORE_HPP = ROOT / "src" / "core" / "sample.hpp"


def run_timed(cmd: list[str], cwd: pathlib.Path = ROOT) -> float:
    start = time.perf_counter()
    subprocess.run(cmd, cwd=cwd, check=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    return time.perf_counter() - start


def main() -> None:
    orig_app = APP_CPP.read_text()
    orig_core = CORE_HPP.read_text()

    try:
        # --- Scenario 1: Clean Build (warm server / configured CMake) ---
        subprocess.run(["bazel", "clean"], cwd=ROOT, check=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        bazel_clean = run_timed(["bazel", "build", "//..."])

        cmake_build_dir = ROOT / "build-cmake"
        if cmake_build_dir.exists():
            shutil.rmtree(cmake_build_dir)
        cmake_config = run_timed(["cmake", "-S", ".", "-B", "build-cmake", "-G", "Ninja"])
        ninja_clean = run_timed(["cmake", "--build", "build-cmake"])

        # --- Scenario 2: No-Op Rebuild ---
        bazel_noop = run_timed(["bazel", "build", "//..."])
        ninja_noop = run_timed(["cmake", "--build", "build-cmake"])

        # --- Scenario 3: Leaf .cpp Edit (src/app/main.cpp) ---
        APP_CPP.write_text(orig_app + "\n// benchmark leaf touch\n")
        bazel_leaf = run_timed(["bazel", "build", "//..."])
        ninja_leaf = run_timed(["cmake", "--build", "build-cmake"])

        # --- Scenario 4: Root Header Edit (src/core/sample.hpp) ---
        CORE_HPP.write_text(orig_core + "\n// benchmark header touch\n")
        bazel_header = run_timed(["bazel", "build", "//..."])
        ninja_header = run_timed(["cmake", "--build", "build-cmake"])

        print("\n=== Build System Benchmark: Bazel 9 vs. CMake + Ninja ===")
        print(f"{'Scenario':<32} | {'Bazel 9 (s)':>12} | {'CMake+Ninja (s)':>15}")
        print("-" * 65)
        print(f"{'CMake Configure Step':<32} | {'N/A (0.000)':>12} | {cmake_config:>15.3f}")
        print(f"{'1. Clean Build (warm cache)':<32} | {bazel_clean:>12.3f} | {ninja_clean:>15.3f}")
        print(f"{'2. No-Op Build':<32} | {bazel_noop:>12.3f} | {ninja_noop:>15.3f}")
        print(f"{'3. Leaf .cpp Edit (main.cpp)':<32} | {bazel_leaf:>12.3f} | {ninja_leaf:>15.3f}")
        print(f"{'4. Root Header Edit (sample.hpp)':<32} | {bazel_header:>12.3f} | {ninja_header:>15.3f}")
    finally:
        APP_CPP.write_text(orig_app)
        CORE_HPP.write_text(orig_core)


if __name__ == "__main__":
    main()
