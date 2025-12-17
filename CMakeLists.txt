cmake_minimum_required(VERSION 3.5)
project(OpenAdressingHashing VERSION 0.0.1 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDART_REQUIERED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

FetchContent_Declare(
    abseil-cpp
    GIT_REPOSITORY https://github.com/abseil/abseil-cpp.git
    GIT_TAG        20250814.1
)

# Fetch the content and make it available in the build tree
FetchContent_MakeAvailable(abseil-cpp)

enable_testing()

add_subdirectory(src)
add_subdirectory(test)

include(CTest)