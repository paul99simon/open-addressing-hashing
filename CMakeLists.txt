cmake_minimum_required(VERSION 3.21)
project(OpenAddressingHashing VERSION 0.1.7 LANGUAGES CXX)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
include(ProjectVersion)
setup_project_version(OpenAdressingHashing)

configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/include/oah/version.h.in
    ${CMAKE_CURRENT_SOURCE_DIR}/include/oah/version.h
    @ONLY)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXPORT_COMPILE_COMMANDS ON)

set(SELECTED_HASH_FAMILY "tabulation"
    CACHE STRING "Hash famly to use in testing"
)

set_property(CACHE SELECTED_HASH_FAMILY PROPERTY STRINGS
    tabulation
    xxh3
    adversary
)

set(VALID_HASH_FAMILIES
    tabulation
    xxh3
    adversary
)

if(NOT SELECTED_HASH_FAMILY IN_LIST VALID_HASH_FAMILIES)
    message(FATAL_ERROR
        "SELECTED_HASH_FAMILY must be one of: ${VALID_HASH_FAMILIES}"
    )
endif()

include(FetchContent)
include(CTest)

# Determine if we are the top-level project
set(OAH_STANDALONE OFF)
if(CMAKE_SOURCE_DIR STREQUAL PROJECT_SOURCE_DIR)
    set(OAH_STANDALONE ON)
endif()

set(XXHASH_BUILD_ENABLE_INLINE_API ON CACHE BOOL "" FORCE)
set(XXHASH_BUILD_XXHSUM OFF CACHE BOOL "" FORCE)
set(XXHASH_BUNDLE_MODE ON CACHE BOOL "" FORCE)
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
set(XXHASH_BUILD_STATIC_LIBS ON CACHE BOOL "" FORCE)

# Define the primary interface library
add_library(oah_tables INTERFACE)
add_library(oah::tables ALIAS oah_tables)

target_compile_definitions(oah_tables INTERFACE BOOST_MP_STANDALONE)
target_include_directories(oah_tables INTERFACE 
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

if(OAH_STANDALONE)
    # Fetch Dependencies
    FetchContent_Declare(boost-config GIT_REPOSITORY https://github.com/boostorg/config.git GIT_TAG boost-1.79.0)
    FetchContent_Declare(boost-multiprecision GIT_REPOSITORY https://github.com/boostorg/multiprecision.git GIT_TAG boost-1.89.0)
    FetchContent_Declare(xxhash GIT_REPOSITORY https://github.com/Cyan4973/xxHash.git GIT_TAG v0.8.3)
    
    FetchContent_MakeAvailable(boost-config boost-multiprecision xxhash)

    add_subdirectory(${xxhash_SOURCE_DIR}/cmake_unofficial EXCLUDE_FROM_ALL)

    # Link Boost dependencies
    target_include_directories(oah_tables INTERFACE
        ${boost-config_SOURCE_DIR}/include
        ${boost-multiprecision_SOURCE_DIR}/include
        ${xxhash_SOURCE_DIR}
    )
    
    target_link_libraries(oah_tables INTERFACE xxhash)

else()
    # Logic for when this project is included as a subdirectory
    if(boost-config_SOURCE_DIR AND boost-multiprecision_SOURCE_DIR)
        target_include_directories(oah_tables INTERFACE 
            ${boost-config_SOURCE_DIR}/include 
            ${boost-multiprecision_SOURCE_DIR}/include
        )
    else()
        find_package(Boost REQUIRED)
        target_link_libraries(oah_tables INTERFACE Boost::boost)
    endif()

    if(DEFINED xxhash_SOURCE_DIR)
        add_subdirectory(
            ${xxhash_SOURCE_DIR}/cmake_unofficial
            ${CMAKE_BINARY_DIR}/_deps/xxhash-build
            EXCLUDE_FROM_ALL
        )
    
        target_include_directories(oah_tables INTERFACE ${xxhash_SOURCE_DIR})
        target_link_libraries(oah_tables INTERFACE xxhash)
    else()
        find_package(xxHash CONFIG REQUIRED)
    endif()

    if(TARGET xxHash::xxhash)
        target_link_libraries(oah_tables INTERFACE xxHash::xxhash)
    elseif(TARGET xxhash)
        target_link_libraries(oah_tables INTERFACE xxhash)
    else()
        message(FATAL_ERROR "xxHash target not found. Ensure it is installed or provided by the parent project.")
    endif()
endif()

if(OAH_STANDALONE OR OAH_BUILD_TESTS)
    enable_testing()
    add_subdirectory(test)
endif()