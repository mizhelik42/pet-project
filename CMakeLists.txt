cmake_minimum_required(VERSION 3.20)
project(cpp_calculator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(spdlog QUIET)
find_package(Catch2 3 QUIET)

add_library(calc_core
    src/Operations.cpp
    src/Logger.cpp
    src/CliArgs.cpp
    src/CalculatorEngine.cpp
    src/Menu.cpp
)
target_include_directories(calc_core PUBLIC include)
if(spdlog_FOUND)
    target_link_libraries(calc_core PUBLIC spdlog::spdlog)
    target_compile_definitions(calc_core PUBLIC HAS_SPDLOG=1)
endif()

add_executable(calculator src/main.cpp)
target_link_libraries(calculator PRIVATE calc_core)

if(Catch2_FOUND)
    enable_testing()
    add_executable(calc_tests tests/test_calculator.cpp)
    target_link_libraries(calc_tests PRIVATE calc_core Catch2::Catch2WithMain)
    include(Catch)
    catch_discover_tests(calc_tests)
endif()

cmake_minimum_required(VERSION 3.16)
project(calc_pet_project LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(test_calculator
    tests/test_calculator.cpp
    src/Operations.cpp
    src/Logger.cpp
    src/CalculatorEngine.cpp
)
target_include_directories(test_calculator PRIVATE include)
target_link_libraries(test_calculator PRIVATE GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(test_calculator)