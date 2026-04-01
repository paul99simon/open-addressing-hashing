cmake_minimum_required(VERSION 3.21)
project(OpenAddressingHashing VERSION 0.0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
include(CTest)

set(OAH_STANDALONE OFF)
if(CMAKE_SOURCE_DIR STREQUAL PROJECT_SOURCE_DIR)
    set(OAH_STANDALONE ON)
endif()

# Define library once
add_library(oah_tables INTERFACE)
add_library(oah::tables ALIAS oah_tables)
target_compile_definitions(oah_tables INTERFACE BOOST_MP_STANDALONE)
target_include_directories(oah_tables INTERFACE $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>)

if(OAH_STANDALONE)
    FetchContent_Declare(boost-config GIT_REPOSITORY https://github.com/boostorg/config.git GIT_TAG boost-1.79.0)
    FetchContent_Declare(boost-multiprecision GIT_REPOSITORY https://github.com/boostorg/multiprecision.git GIT_TAG boost-1.89.0)
    FetchContent_MakeAvailable(boost-config boost-multiprecision)

    target_include_directories(oah_tables INTERFACE ${boost-config_SOURCE_DIR}/include ${boost-multiprecision_SOURCE_DIR}/include)
else()
    if(boost-config_SOURCE_DIR AND boost-multiprecision_SOURCE_DIR)
        target_include_directories(oah_tables INTERFACE ${boost-config_SOURCE_DIR}/include ${boost-multiprecision_SOURCE_DIR}/include)
    else()
        find_package(Boost REQUIRED)
        target_link_libraries(oah_tables INTERFACE Boost::boost)
    endif()
endif()

if(OAH_STANDALONE OR OAH_BUILD_TESTS)
    enable_testing()
    add_subdirectory(test)
endif()