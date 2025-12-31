add_executable(randomContainsDoubleHashingTest DoubleHashingContainsTest.cpp)
target_include_directories(randomContainsDoubleHashingTest PRIVATE
                ${CMAKE_SOURCE_DIR}/src/hashing
                ${CMAKE_SOURCE_DIR}/src/hashing/Concepts
                ${CMAKE_SOURCE_DIR}/src/hashing/ResizePolicies
                ${CMAKE_SOURCE_DIR}/src/benchmark/generator
                ${CMAKE_SOURCE_DIR}/src/benchmark/analyzer
                ${CMAKE_SOURCE_DIR}/test/util
                )

# Assuming your executable/library is named HashTableTest
target_link_libraries(randomContainsDoubleHashingTest 
    PRIVATE 
        absl::hash
)

add_test(NAME randomContainsDoubleHashingTestP_29      COMMAND randomContainsDoubleHashingTest -n 101       -l 0.7 -p 0.5) 
add_test(NAME randomContainsDoubleHashingTestP_179     COMMAND randomContainsDoubleHashingTest -n 1009      -l 0.7 -p 0.5)
add_test(NAME randomContainsDoubleHashingTestP_1254    COMMAND randomContainsDoubleHashingTest -n 10007     -l 0.7 -p 0.5)
add_test(NAME randomContainsDoubleHashingTestP_9657    COMMAND randomContainsDoubleHashingTest -n 100003    -l 0.7 -p 0.5)
add_test(NAME randomContainsDoubleHashingTestP_78666   COMMAND randomContainsDoubleHashingTest -n 1000003   -l 0.7 -p 0.5)
add_test(NAME randomContainsDoubleHashingTestP_665025  COMMAND randomContainsDoubleHashingTest -n 10000019  -l 0.7 -p 0.5)
add_test(NAME randomContainsDoubleHashingTestP_5762684 COMMAND randomContainsDoubleHashingTest -n 100000007 -l 0.7 -p 0.5)

set_tests_properties(randomContainsDoubleHashingTestP_29      PROPERTIES LABELS "contains;unit")
set_tests_properties(randomContainsDoubleHashingTestP_179     PROPERTIES LABELS "contains;unit")
set_tests_properties(randomContainsDoubleHashingTestP_1254    PROPERTIES LABELS "contains;unit")
set_tests_properties(randomContainsDoubleHashingTestP_9657    PROPERTIES LABELS "contains;unit")
set_tests_properties(randomContainsDoubleHashingTestP_78666   PROPERTIES LABELS "contains;unit")
set_tests_properties(randomContainsDoubleHashingTestP_665025  PROPERTIES LABELS "contains;stress")
set_tests_properties(randomContainsDoubleHashingTestP_5762684 PROPERTIES LABELS "contains;stress")


add_executable(randomContainsRobinHoodHashingTest RobinHoodHashingContainsTest.cpp)
target_include_directories(randomContainsRobinHoodHashingTest PRIVATE
                ${CMAKE_SOURCE_DIR}/src/hashing
                ${CMAKE_SOURCE_DIR}/src/hashing/Concepts
                ${CMAKE_SOURCE_DIR}/src/hashing/ResizePolicies
                ${CMAKE_SOURCE_DIR}/src/benchmark/generator
                ${CMAKE_SOURCE_DIR}/src/benchmark/analyzer
                ${CMAKE_SOURCE_DIR}/test/util
                )

# Assuming your executable/library is named HashTableTest
target_link_libraries(randomContainsRobinHoodHashingTest 
    PRIVATE 
        absl::hash
)

add_test(NAME randomContainsRobinHoodHashingTestP_29      COMMAND randomContainsRobinHoodHashingTest -n 101       -l 0.7 -p 0.5) 
add_test(NAME randomContainsRobinHoodHashingTestP_179     COMMAND randomContainsRobinHoodHashingTest -n 1009      -l 0.7 -p 0.5)
add_test(NAME randomContainsRobinHoodHashingTestP_1254    COMMAND randomContainsRobinHoodHashingTest -n 10007     -l 0.7 -p 0.5)
add_test(NAME randomContainsRobinHoodHashingTestP_9657    COMMAND randomContainsRobinHoodHashingTest -n 100003    -l 0.7 -p 0.5)
add_test(NAME randomContainsRobinHoodHashingTestP_78666   COMMAND randomContainsRobinHoodHashingTest -n 1000003   -l 0.7 -p 0.5)
add_test(NAME randomContainsRobinHoodHashingTestP_665025  COMMAND randomContainsRobinHoodHashingTest -n 10000019  -l 0.7 -p 0.5)
add_test(NAME randomContainsRobinHoodHashingTestP_5762684 COMMAND randomContainsRobinHoodHashingTest -n 100000007 -l 0.7 -p 0.5)

set_tests_properties(randomContainsRobinHoodHashingTestP_29      PROPERTIES LABELS "contains;unit")
set_tests_properties(randomContainsRobinHoodHashingTestP_179     PROPERTIES LABELS "contains;unit")
set_tests_properties(randomContainsRobinHoodHashingTestP_1254    PROPERTIES LABELS "contains;unit")
set_tests_properties(randomContainsRobinHoodHashingTestP_9657    PROPERTIES LABELS "contains;unit")
set_tests_properties(randomContainsRobinHoodHashingTestP_78666   PROPERTIES LABELS "contains;unit")
set_tests_properties(randomContainsRobinHoodHashingTestP_665025  PROPERTIES LABELS "contains;stress")
set_tests_properties(randomContainsRobinHoodHashingTestP_5762684 PROPERTIES LABELS "contains;stress")


add_executable(randomContainsHopScotchHashingTest HopScotchHashingContainsTest.cpp)
target_include_directories(randomContainsHopScotchHashingTest PRIVATE
                ${CMAKE_SOURCE_DIR}/src/hashing
                ${CMAKE_SOURCE_DIR}/src/hashing/Concepts
                ${CMAKE_SOURCE_DIR}/src/hashing/ResizePolicies
                ${CMAKE_SOURCE_DIR}/src/benchmark/generator
                ${CMAKE_SOURCE_DIR}/src/benchmark/analyzer
                ${CMAKE_SOURCE_DIR}/test/util
                )

# Assuming your executable/library is named HashTableTest
target_link_libraries(randomContainsHopScotchHashingTest 
    PRIVATE 
        absl::hash
)

add_test(NAME randomContainsHopScotchHashingTestP_29      COMMAND randomContainsHopScotchHashingTest -n 101       -l 0.7 -p 0.5 -s 42)
add_test(NAME randomContainsHopScotchHashingTestP_179     COMMAND randomContainsHopScotchHashingTest -n 1009      -l 0.7 -p 0.5 -s 42)
add_test(NAME randomContainsHopScotchHashingTestP_1254    COMMAND randomContainsHopScotchHashingTest -n 10007     -l 0.7 -p 0.5 -s 42)
add_test(NAME randomContainsHopScotchHashingTestP_9657    COMMAND randomContainsHopScotchHashingTest -n 100003    -l 0.7 -p 0.5 -s 42)
add_test(NAME randomContainsHopScotchHashingTestP_78666   COMMAND randomContainsHopScotchHashingTest -n 1000003   -l 0.7 -p 0.5 -s 42)
add_test(NAME randomContainsHopScotchHashingTestP_665025  COMMAND randomContainsHopScotchHashingTest -n 10000019  -l 0.7 -p 0.5 -s 42)
add_test(NAME randomContainsHopScotchHashingTestP_5762684 COMMAND randomContainsHopScotchHashingTest -n 100000007 -l 0.7 -p 0.5 -s 42)

set_tests_properties(randomContainsHopScotchHashingTestP_29      PROPERTIES LABELS "contains;unit")
set_tests_properties(randomContainsHopScotchHashingTestP_179     PROPERTIES LABELS "contains;unit")
set_tests_properties(randomContainsHopScotchHashingTestP_1254    PROPERTIES LABELS "contains;unit")
set_tests_properties(randomContainsHopScotchHashingTestP_9657    PROPERTIES LABELS "contains;unit")
set_tests_properties(randomContainsHopScotchHashingTestP_78666   PROPERTIES LABELS "contains;unit")
set_tests_properties(randomContainsHopScotchHashingTestP_665025  PROPERTIES LABELS "contains;stress")
set_tests_properties(randomContainsHopScotchHashingTestP_5762684 PROPERTIES LABELS "contains;stress")