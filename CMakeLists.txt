cmake_minimum_required(VERSION 3.20)
project(html_escape LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(html_escape INTERFACE)
add_library(html_escape::html_escape ALIAS html_escape)

target_include_directories(html_escape INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)

if (MSVC)
  target_compile_options(html_escape INTERFACE /W4 /permissive-)
else()
  target_compile_options(html_escape INTERFACE -Wall -Wextra -Wpedantic)
endif()

include(CTest)
enable_testing()

add_executable(html_escape_basic_test tests/test_basic.cpp)
target_link_libraries(html_escape_basic_test PRIVATE html_escape::html_escape)
add_test(NAME html_escape.basic COMMAND html_escape_basic_test)
