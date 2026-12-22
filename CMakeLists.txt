cmake_minimum_required(VERSION 3.16)
project(x360-homebrew-launcher VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(x360-launcher src/main.cpp)
target_compile_definitions(x360-launcher PRIVATE LAUNCHER_VERSION="0.1.0")

if (MSVC)
  target_compile_options(x360-launcher PRIVATE /W4 /permissive-)
else()
  target_compile_options(x360-launcher PRIVATE -Wall -Wextra -Wpedantic)
endif()
