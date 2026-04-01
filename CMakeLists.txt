cmake_minimum_required(VERSION 4.0)
project(harmlessVirus)
set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -static -static-libgcc -static-libstdc++")

set(CMAKE_CXX_STANDARD 20)

add_executable(harmlessVirus main.cpp)
