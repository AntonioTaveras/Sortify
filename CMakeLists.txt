cmake_minimum_required(VERSION 3.15)
project(Sortify CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(sortify src/main.cpp src/song.cpp)

configure_file(${CMAKE_SOURCE_DIR}/data/dataset.csv ${CMAKE_BINARY_DIR}/data/dataset.csv COPYONLY)