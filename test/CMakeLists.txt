add_library(oah_test INTERFACE)    
add_library(oah::test ALIAS oah_test)
target_include_directories(oah_test INTERFACE $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>)

add_subdirectory(fuzzy)
add_subdirectory(unit)
add_subdirectory(temp)