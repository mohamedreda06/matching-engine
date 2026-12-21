cmake_minimum_required(VERSION 3.16)
project(matching_engine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)  # lets VS Code find your headers

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Debug)
endif()

if(MSVC)
  add_compile_options(/W4)
else()
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# The order book itself, shared by every executable below.
add_library(orderbook src/OrderBook.cpp)
target_include_directories(orderbook PUBLIC include)

add_executable(matching_engine src/main.cpp)
target_link_libraries(matching_engine PRIVATE orderbook)

add_executable(tests tests/test_orderbook.cpp)
target_link_libraries(tests PRIVATE orderbook)

add_executable(benchmark bench/benchmark.cpp)
target_link_libraries(benchmark PRIVATE orderbook)

enable_testing()
add_test(NAME orderbook_tests COMMAND tests)
