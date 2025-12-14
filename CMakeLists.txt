cmake_minimum_required(VERSION 3.5)
project(OpenAdressingHashing VERSION 0.0.1 LANGUAGES C CXX)


set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDART_REQUIERED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_subdirectory(src)
add_subdirectory(test)

include(CTest)