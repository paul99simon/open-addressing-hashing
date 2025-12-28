add_executable(randomInsertDoubleHashingTest DoubleHashingInsertTest.cpp)

target_include_directories(randomInsertDoubleHashingTest PRIVATE
                ${CMAKE_SOURCE_DIR}/src/hashing
                ${CMAKE_SOURCE_DIR}/src/hashing/Concepts
                ${CMAKE_SOURCE_DIR}/src/hashing/ResizePolicies
                ${CMAKE_SOURCE_DIR}/src/benchmark/generator
                ${CMAKE_SOURCE_DIR}/src/benchmark/analyzer
                ${CMAKE_SOURCE_DIR}/test/util
                )

# Assuming your executable/library is named HashTableTest
target_link_libraries(randomInsertDoubleHashingTest 
    PRIVATE 
        absl::hash
)

add_test(NAME RandomInsertDoubleHashingTestP_6       COMMAND randomInsertDoubleHashingTest 11        0.8)
add_test(NAME RandomInsertDoubleHashingTestP_29      COMMAND randomInsertDoubleHashingTest 101       0.8)
add_test(NAME RandomInsertDoubleHashingTestP_179     COMMAND randomInsertDoubleHashingTest 1009      0.8)
add_test(NAME RandomInsertDoubleHashingTestP_1254    COMMAND randomInsertDoubleHashingTest 10007     0.8)
add_test(NAME RandomInsertDoubleHashingTestP_9657    COMMAND randomInsertDoubleHashingTest 100003    0.8)
add_test(NAME RandomInsertDoubleHashingTestP_78666   COMMAND randomInsertDoubleHashingTest 1000003   0.8)
add_test(NAME RandomInsertDoubleHashingTestP_665025  COMMAND randomInsertDoubleHashingTest 10000019  0.8)
add_test(NAME RandomInsertDoubleHashingTestP_5762684 COMMAND randomInsertDoubleHashingTest 100000007 0.8)

add_executable(randomInsertRobinHoodHashingTest RobinHoodHashingInsertTest.cpp)

target_include_directories(randomInsertRobinHoodHashingTest PRIVATE
                ${CMAKE_SOURCE_DIR}/src/hashing
                ${CMAKE_SOURCE_DIR}/src/hashing/Concepts
                ${CMAKE_SOURCE_DIR}/src/hashing/ResizePolicies
                ${CMAKE_SOURCE_DIR}/src/benchmark/generator
                ${CMAKE_SOURCE_DIR}/src/benchmark/analyzer
                ${CMAKE_SOURCE_DIR}/test/util
                )

# Assuming your executable/library is named HashTableTest
target_link_libraries(randomInsertRobinHoodHashingTest 
    PRIVATE 
        absl::hash
)

add_test(NAME RandomInsertRobinHoodHashingTestP_6       COMMAND randomInsertRobinHoodHashingTest 11        0.8)
add_test(NAME RandomInsertRobinHoodHashingTestP_29      COMMAND randomInsertRobinHoodHashingTest 101       0.8)
add_test(NAME RandomInsertRobinHoodHashingTestP_179     COMMAND randomInsertRobinHoodHashingTest 1009      0.8)
add_test(NAME RandomInsertRobinHoodHashingTestP_1254    COMMAND randomInsertRobinHoodHashingTest 10007     0.8)
add_test(NAME RandomInsertRobinHoodHashingTestP_9657    COMMAND randomInsertRobinHoodHashingTest 100003    0.8)
add_test(NAME RandomInsertRobinHoodHashingTestP_78666   COMMAND randomInsertRobinHoodHashingTest 1000003   0.8)
add_test(NAME RandomInsertRobinHoodHashingTestP_665025  COMMAND randomInsertRobinHoodHashingTest 10000019  0.8)
add_test(NAME RandomInsertRobinHoodHashingTestP_5762684 COMMAND randomInsertRobinHoodHashingTest 100000007 0.8)

add_executable(randomInsertHopScotchHashingTest HopScotchHashingInsertTest.cpp)

target_include_directories(randomInsertHopScotchHashingTest PRIVATE
                ${CMAKE_SOURCE_DIR}/src/hashing
                ${CMAKE_SOURCE_DIR}/src/hashing/Concepts
                ${CMAKE_SOURCE_DIR}/src/hashing/ResizePolicies
                ${CMAKE_SOURCE_DIR}/src/benchmark/generator
                ${CMAKE_SOURCE_DIR}/src/benchmark/analyzer
                ${CMAKE_SOURCE_DIR}/test/util
                )

# Assuming your executable/library is named HashTableTest
target_link_libraries(randomInsertHopScotchHashingTest 
    PRIVATE 
        absl::hash
)

add_test(NAME randomInsertHopScotchHashingTestP_6       COMMAND randomInsertHopScotchHashingTest 11        0.8)
add_test(NAME randomInsertHopScotchHashingTestP_29      COMMAND randomInsertHopScotchHashingTest 101       0.8)
add_test(NAME randomInsertHopScotchHashingTestP_179     COMMAND randomInsertHopScotchHashingTest 1009      0.8)
add_test(NAME randomInsertHopScotchHashingTestP_1254    COMMAND randomInsertHopScotchHashingTest 10007     0.8)
add_test(NAME randomInsertHopScotchHashingTestP_9657    COMMAND randomInsertHopScotchHashingTest 100003    0.8)
add_test(NAME randomInsertHopScotchHashingTestP_78666   COMMAND randomInsertHopScotchHashingTest 1000003   0.8)
add_test(NAME randomInsertHopScotchHashingTestP_665025  COMMAND randomInsertHopScotchHashingTest 10000019  0.8)
add_test(NAME randomInsertHopScotchHashingTestP_5762684 COMMAND randomInsertHopScotchHashingTest 100000007 0.8)