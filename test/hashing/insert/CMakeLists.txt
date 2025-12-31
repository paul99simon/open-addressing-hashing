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

add_test(NAME RandomInsertDoubleHashingTestP_29      COMMAND randomInsertDoubleHashingTest -n 101       -l 0.7)
add_test(NAME RandomInsertDoubleHashingTestP_179     COMMAND randomInsertDoubleHashingTest -n 1009      -l 0.7)
add_test(NAME RandomInsertDoubleHashingTestP_1254    COMMAND randomInsertDoubleHashingTest -n 10007     -l 0.7)
add_test(NAME RandomInsertDoubleHashingTestP_9657    COMMAND randomInsertDoubleHashingTest -n 100003    -l 0.7)
add_test(NAME RandomInsertDoubleHashingTestP_78666   COMMAND randomInsertDoubleHashingTest -n 1000003   -l 0.7)
add_test(NAME RandomInsertDoubleHashingTestP_665025  COMMAND randomInsertDoubleHashingTest -n 10000019  -l 0.7)
add_test(NAME RandomInsertDoubleHashingTestP_5762684 COMMAND randomInsertDoubleHashingTest -n 100000007 -l 0.7)

set_tests_properties(RandomInsertDoubleHashingTestP_29      PROPERTIES LABELS "insert;unit")
set_tests_properties(RandomInsertDoubleHashingTestP_179     PROPERTIES LABELS "insert;unit")
set_tests_properties(RandomInsertDoubleHashingTestP_1254    PROPERTIES LABELS "insert;unit")
set_tests_properties(RandomInsertDoubleHashingTestP_9657    PROPERTIES LABELS "insert;unit")
set_tests_properties(RandomInsertDoubleHashingTestP_78666   PROPERTIES LABELS "insert;unit")
set_tests_properties(RandomInsertDoubleHashingTestP_665025  PROPERTIES LABELS "insert;stress")
set_tests_properties(RandomInsertDoubleHashingTestP_5762684 PROPERTIES LABELS "insert;stress")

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

add_test(NAME RandomInsertRobinHoodHashingTestP_29      COMMAND randomInsertRobinHoodHashingTest -n 101       -l 0.7)
add_test(NAME RandomInsertRobinHoodHashingTestP_179     COMMAND randomInsertRobinHoodHashingTest -n 1009      -l 0.7)
add_test(NAME RandomInsertRobinHoodHashingTestP_1254    COMMAND randomInsertRobinHoodHashingTest -n 10007     -l 0.7)
add_test(NAME RandomInsertRobinHoodHashingTestP_9657    COMMAND randomInsertRobinHoodHashingTest -n 100003    -l 0.7)
add_test(NAME RandomInsertRobinHoodHashingTestP_78666   COMMAND randomInsertRobinHoodHashingTest -n 1000003   -l 0.7)
add_test(NAME RandomInsertRobinHoodHashingTestP_665025  COMMAND randomInsertRobinHoodHashingTest -n 10000019  -l 0.7)
add_test(NAME RandomInsertRobinHoodHashingTestP_5762684 COMMAND randomInsertRobinHoodHashingTest -n 100000007 -l 0.7)

set_tests_properties(RandomInsertRobinHoodHashingTestP_29      PROPERTIES LABELS "insert;unit")
set_tests_properties(RandomInsertRobinHoodHashingTestP_179     PROPERTIES LABELS "insert;unit")
set_tests_properties(RandomInsertRobinHoodHashingTestP_1254    PROPERTIES LABELS "insert;unit")
set_tests_properties(RandomInsertRobinHoodHashingTestP_9657    PROPERTIES LABELS "insert;unit")
set_tests_properties(RandomInsertRobinHoodHashingTestP_78666   PROPERTIES LABELS "insert;unit")
set_tests_properties(RandomInsertRobinHoodHashingTestP_665025  PROPERTIES LABELS "insert;stress")
set_tests_properties(RandomInsertRobinHoodHashingTestP_5762684 PROPERTIES LABELS "insert;stress")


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

add_test(NAME randomInsertHopScotchHashingTestP_29      COMMAND randomInsertHopScotchHashingTest -n 101       -l 0.7 -s 42)
add_test(NAME randomInsertHopScotchHashingTestP_179     COMMAND randomInsertHopScotchHashingTest -n 1009      -l 0.7 -s 42)
add_test(NAME randomInsertHopScotchHashingTestP_1254    COMMAND randomInsertHopScotchHashingTest -n 10007     -l 0.7 -s 42)
add_test(NAME randomInsertHopScotchHashingTestP_9657    COMMAND randomInsertHopScotchHashingTest -n 100003    -l 0.7 -s 42)
add_test(NAME randomInsertHopScotchHashingTestP_78666   COMMAND randomInsertHopScotchHashingTest -n 1000003   -l 0.7 -s 42)
add_test(NAME randomInsertHopScotchHashingTestP_665025  COMMAND randomInsertHopScotchHashingTest -n 10000019  -l 0.7 -s 42)
add_test(NAME randomInsertHopScotchHashingTestP_5762684 COMMAND randomInsertHopScotchHashingTest -n 100000007 -l 0.7 -s 42)

set_tests_properties(randomInsertHopScotchHashingTestP_29      PROPERTIES LABELS "insert;unit")
set_tests_properties(randomInsertHopScotchHashingTestP_179     PROPERTIES LABELS "insert;unit")
set_tests_properties(randomInsertHopScotchHashingTestP_1254    PROPERTIES LABELS "insert;unit")
set_tests_properties(randomInsertHopScotchHashingTestP_9657    PROPERTIES LABELS "insert;unit")
set_tests_properties(randomInsertHopScotchHashingTestP_78666   PROPERTIES LABELS "insert;unit")
set_tests_properties(randomInsertHopScotchHashingTestP_665025  PROPERTIES LABELS "insert;stress")
set_tests_properties(randomInsertHopScotchHashingTestP_5762684 PROPERTIES LABELS "insert;stress")
