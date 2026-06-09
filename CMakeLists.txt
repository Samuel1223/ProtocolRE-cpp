cmake_minimum_required(VERSION 3.14)
project(protore LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(protore
  src/byteio.cpp
  src/parser.cpp
  src/analyzer.cpp
)
target_include_directories(protore PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
