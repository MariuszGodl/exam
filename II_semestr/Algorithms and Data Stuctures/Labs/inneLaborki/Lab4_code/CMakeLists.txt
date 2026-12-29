cmake_minimum_required(VERSION 3.21)
project(Heap)

set(CMAKE_CXX_STANDARD 14)

add_executable(Heap main.cpp Vector.cpp Vector.h Heap.cpp Heap.h)
