add_executable(test_1 test.cpp)
target_include_directories(test_1 PRIVATE ${CMAKE_SOURCE_DIR}/src/hashing/OpenAdressing  ${CMAKE_SOURCE_DIR}/src/hashing/ResizePolicies)