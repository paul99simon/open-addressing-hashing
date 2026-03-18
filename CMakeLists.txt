cmake_minimum_required(VERSION 3.21)
project(OpenAdressingHashing VERSION 0.0.1 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(CTest)

include(FetchContent)

FetchContent_Declare(
    boost_config
    GIT_REPOSITORY https://github.com/boostorg/config.git
    GIT_TAG boost-1.79.0
)

FetchContent_MakeAvailable(boost_config)

FetchContent_Declare(
    boost_multiprecision
    GIT_REPOSITORY https://github.com/boostorg/multiprecision.git
    GIT_TAG boost-1.89.0
)

FetchContent_MakeAvailable(boost_multiprecision)

FetchContent_Declare(
    abseil-cpp
    GIT_REPOSITORY https://github.com/abseil/abseil-cpp.git
    GIT_TAG        20260107.1
)

# Fetch the content and make it available in the build tree
FetchContent_MakeAvailable(abseil-cpp)

enable_testing()

add_subdirectory(src)
add_subdirectory(test)
