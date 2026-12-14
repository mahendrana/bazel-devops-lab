cmake_minimum_required(VERSION 3.22)
project(bazel_devops_lab VERSION 0.2.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_compile_options(-Wall -Wextra -Werror)

add_library(core STATIC src/core/sample.cpp)
target_include_directories(core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_library(filters STATIC src/filters/signal_filter.cpp)
target_include_directories(filters PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(filters PUBLIC core)

add_library(telemetry STATIC src/telemetry/aggregator.cpp)
target_include_directories(telemetry PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(telemetry PUBLIC core filters)

add_executable(telemetry_app src/app/main.cpp)
target_link_libraries(telemetry_app PRIVATE telemetry)

include(CTest)
if(BUILD_TESTING)
    include(FetchContent)
    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    )
    FetchContent_MakeAvailable(googletest)

    add_executable(telemetry_test tests/telemetry_test.cpp)
    target_link_libraries(telemetry_test PRIVATE telemetry GTest::gtest_main)
    include(GoogleTest)
    gtest_discover_tests(telemetry_test)
endif()
