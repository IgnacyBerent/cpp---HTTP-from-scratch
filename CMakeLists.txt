cmake_minimum_required(VERSION 3.14)
project(CppLearning)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# ---------------------------------------------------------------------------
# 1. THE LOGIC LIBRARY
# ---------------------------------------------------------------------------
# We bundle your HTTP parser here so it can be used by both the app and tests.
add_library(http_logic STATIC
    internal/request/request.cpp
)

# This allows you to use #include "internal/request/request.hpp"
# throughout your project without relative paths like ../../
target_include_directories(http_logic PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# ---------------------------------------------------------------------------
# 2. THE MAIN APPLICATION
# ---------------------------------------------------------------------------
add_executable(app main.cpp)
target_link_libraries(app PRIVATE http_logic)

# ---------------------------------------------------------------------------
# 3. GOOGLE TEST SETUP (FETCHCONTENT)
# ---------------------------------------------------------------------------
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/heads/main.zip
)

# Prevent GTest from overriding your compiler settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# ---------------------------------------------------------------------------
# 4. THE TEST EXECUTABLE
# ---------------------------------------------------------------------------
# This creates a separate program just for running your tests.
add_executable(unit_tests
    tests/test_internal/test_request/test_request.cpp
)

# Link to GTest, the GTest 'main' wrapper, and your logic library
target_link_libraries(unit_tests
    PRIVATE
    GTest::gtest_main
    http_logic
)

# Enable the 'ctest' command in your terminal
include(GoogleTest)
gtest_discover_tests(unit_tests)
