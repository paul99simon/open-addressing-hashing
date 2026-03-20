cmake_minimum_required(VERSION 3.21)
project(OpenAdressingHashing VERSION 0.0.1 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(CTest)

if(CMAKE_SOURCE_DIR STREQUAL PROJECT_SOURCE_DIR)
    set(OAH_STANDALONE ON)
else()
    set(OAH_STANDALONE OFF)
endif()

if(OAH_STANDALONE)
    include(FetchContent)

    FetchContent_Declare(
        boost-config
        GIT_REPOSITORY https://github.com/boostorg/config.git
        GIT_TAG boost-1.89.0
    )

    FetchContent_Declare(
        boost-multiprecision
        GIT_REPOSITORY https://github.com/boostorg/multiprecision.git
        GIT_TAG boost-1.89.0
    )

    FetchContent_MakeAvailable(boost-config boost-multiprecision)

else()
    find_package(boost-config REQUIRED)
    find_package(boost-multiprecision REQUIRED)
endif()

add_library(oah_tables INTERFACE)
add_library(oah::tables ALIAS oah_tables)

add_subdirectory(src)

option(OAH_BUILD_TESTS "Build OAH tests" ${OAH_STANDALONE})

if(OAH_BUILD_TESTS)
    enable_testing()
    add_subdirectory(test)
endif()