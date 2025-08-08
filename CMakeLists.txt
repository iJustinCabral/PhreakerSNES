cmake_minimum_required(VERSION 3.16)
project(snes_engine C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

option(BUILD_EXAMPLES "Build examples" ON)

add_subdirectory(engine)
add_subdirectory(tools)

if(BUILD_EXAMPLES)
  add_subdirectory(examples/hello_mode1)
endif()
