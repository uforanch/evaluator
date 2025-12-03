cmake_minimum_required(VERSION 3.14)
project(Evaluator LANGUAGES CXX)
add_executable(evaluator main.cpp)
# Enable testing
include(CTest)

# Fetch Catch2
include(FetchContent)
FetchContent_Declare(
    catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG v3.5.2  # pick a stable version
)
FetchContent_MakeAvailable(catch2)


# add_executable(my_tests ${CMAKE_SOURCE_DIR}/tests/tests.cpp)
add_subdirectory(tests)

