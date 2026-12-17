cmake_minimum_required(VERSION 3.20)
project(nr_nas_simulator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(nr_nas
    src/event_scheduler.cpp
    src/transport.cpp
    src/entity.cpp
)
target_include_directories(nr_nas PUBLIC include)
target_compile_options(nr_nas PRIVATE -Wall -Wextra -Wpedantic)

add_executable(nr_nas_demo examples/basic_simulation.cpp)
target_link_libraries(nr_nas_demo PRIVATE nr_nas)

add_executable(nr_nas_tests tests/test_foundation.cpp)
target_link_libraries(nr_nas_tests PRIVATE nr_nas)

enable_testing()
add_test(NAME foundation COMMAND nr_nas_tests)
