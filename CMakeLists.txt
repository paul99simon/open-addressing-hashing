cmake_minimum_required(VERSION 3.21)
project(OpenAddressingHashing VERSION 0.0.1 LANGUAGES C CXX)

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
        GIT_TAG boost-1.79.0
    )
    FetchContent_MakeAvailable(boost-config)

    FetchContent_Declare(
        boost-multiprecision
        GIT_REPOSITORY https://github.com/boostorg/multiprecision.git
        GIT_TAG boost-1.89.0
    )
    FetchContent_MakeAvailable(boost-multiprecision)

    # Use include directories directly
    add_library(oah_tables INTERFACE)
    add_library(oah::tables ALIAS oah_tables)
    target_include_directories(oah_tables INTERFACE
        ${boost_config_SOURCE_DIR}/include
        ${boost_multiprecision_SOURCE_DIR}/include
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    )
    target_compile_definitions(oah_tables INTERFACE BOOST_MP_STANDALONE)

else()
    add_library(oah_tables INTERFACE)
    add_library(oah::tables ALIAS oah_tables)
    
    if(boost-config_SOURCE_DIR AND boost-multiprecision_SOURCE_DIR)
        target_include_directories(oah_tables INTERFACE
            ${boost-config_SOURCE_DIR}/include
            ${boost-multiprecision_SOURCE_DIR}/include
        )
    else()
        # Fallback for other dependency managers
        find_package(Boost REQUIRED)
        target_link_libraries(oah_tables INTERFACE Boost::boost)
    endif()

    target_include_directories(oah_tables INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    )
    target_compile_definitions(oah_tables INTERFACE BOOST_MP_STANDALONE)
endif()

add_subdirectory(src)

option(OAH_BUILD_TESTS "Build OAH tests" ${OAH_STANDALONE})

if(OAH_BUILD_TESTS)
    enable_testing()
    add_subdirectory(test)
endif()