add_executable(randomFindDoubleHashingTest DoubleHashingFindTest.cpp)
target_include_directories(randomFindDoubleHashingTest PRIVATE
                ${CMAKE_SOURCE_DIR}/src/hashing
                ${CMAKE_SOURCE_DIR}/src/hashing/Concepts
                ${CMAKE_SOURCE_DIR}/src/hashing/ResizePolicies
                ${CMAKE_SOURCE_DIR}/src/benchmark/generator
                ${CMAKE_SOURCE_DIR}/src/benchmark/analyzer
                ${CMAKE_SOURCE_DIR}/test/util
                )

# Assuming your executable/library is named HashTableTest
target_link_libraries(randomFindDoubleHashingTest 
    PRIVATE 
        absl::hash
)

add_test(NAME randomFindDoubleHashingTestP_29      COMMAND randomFindDoubleHashingTest -n 101       -l 0.7 -p 0.5) 
add_test(NAME randomFindDoubleHashingTestP_179     COMMAND randomFindDoubleHashingTest -n 1009      -l 0.7 -p 0.5)
add_test(NAME randomFindDoubleHashingTestP_1254    COMMAND randomFindDoubleHashingTest -n 10007     -l 0.7 -p 0.5)
add_test(NAME randomFindDoubleHashingTestP_9657    COMMAND randomFindDoubleHashingTest -n 100003    -l 0.7 -p 0.5)
add_test(NAME randomFindDoubleHashingTestP_78666   COMMAND randomFindDoubleHashingTest -n 1000003   -l 0.7 -p 0.5)
add_test(NAME randomFindDoubleHashingTestP_665025  COMMAND randomFindDoubleHashingTest -n 10000019  -l 0.7 -p 0.5)
add_test(NAME randomFindDoubleHashingTestP_5762684 COMMAND randomFindDoubleHashingTest -n 100000007 -l 0.7 -p 0.5)

set_tests_properties(randomFindDoubleHashingTestP_29      PROPERTIES LABELS "find;unit")
set_tests_properties(randomFindDoubleHashingTestP_179     PROPERTIES LABELS "find;unit")
set_tests_properties(randomFindDoubleHashingTestP_1254    PROPERTIES LABELS "find;unit")
set_tests_properties(randomFindDoubleHashingTestP_9657    PROPERTIES LABELS "find;unit")
set_tests_properties(randomFindDoubleHashingTestP_78666   PROPERTIES LABELS "find;unit")
set_tests_properties(randomFindDoubleHashingTestP_665025  PROPERTIES LABELS "find;stress")
set_tests_properties(randomFindDoubleHashingTestP_5762684 PROPERTIES LABELS "find;stress")


add_executable(randomFindRobinHoodHashingTest RobinHoodHashingFindTest.cpp)
target_include_directories(randomFindRobinHoodHashingTest PRIVATE
                ${CMAKE_SOURCE_DIR}/src/hashing
                ${CMAKE_SOURCE_DIR}/src/hashing/Concepts
                ${CMAKE_SOURCE_DIR}/src/hashing/ResizePolicies
                ${CMAKE_SOURCE_DIR}/src/benchmark/generator
                ${CMAKE_SOURCE_DIR}/src/benchmark/analyzer
                ${CMAKE_SOURCE_DIR}/test/util
                )

# Assuming your executable/library is named HashTableTest
target_link_libraries(randomFindRobinHoodHashingTest 
    PRIVATE 
        absl::hash
)

add_test(NAME randomFindRobinHoodHashingTestP_29      COMMAND randomFindRobinHoodHashingTest -n 101       -l 0.7 -p 0.5 -s 42) 
add_test(NAME randomFindRobinHoodHashingTestP_179     COMMAND randomFindRobinHoodHashingTest -n 1009      -l 0.7 -p 0.5 -s 42)
add_test(NAME randomFindRobinHoodHashingTestP_1254    COMMAND randomFindRobinHoodHashingTest -n 10007     -l 0.7 -p 0.5 -s 42)
add_test(NAME randomFindRobinHoodHashingTestP_9657    COMMAND randomFindRobinHoodHashingTest -n 100003    -l 0.7 -p 0.5 -s 42)
add_test(NAME randomFindRobinHoodHashingTestP_78666   COMMAND randomFindRobinHoodHashingTest -n 1000003   -l 0.7 -p 0.5 -s 42)
add_test(NAME randomFindRobinHoodHashingTestP_665025  COMMAND randomFindRobinHoodHashingTest -n 10000019  -l 0.7 -p 0.5 -s 42)
add_test(NAME randomFindRobinHoodHashingTestP_5762684 COMMAND randomFindRobinHoodHashingTest -n 100000007 -l 0.7 -p 0.5 -s 42)

set_tests_properties(randomFindRobinHoodHashingTestP_29      PROPERTIES LABELS "find;unit")
set_tests_properties(randomFindRobinHoodHashingTestP_179     PROPERTIES LABELS "find;unit")
set_tests_properties(randomFindRobinHoodHashingTestP_1254    PROPERTIES LABELS "find;unit")
set_tests_properties(randomFindRobinHoodHashingTestP_9657    PROPERTIES LABELS "find;unit")
set_tests_properties(randomFindRobinHoodHashingTestP_78666   PROPERTIES LABELS "find;unit")
set_tests_properties(randomFindRobinHoodHashingTestP_665025  PROPERTIES LABELS "find;stress")
set_tests_properties(randomFindRobinHoodHashingTestP_5762684 PROPERTIES LABELS "find;stress")


add_executable(randomFindHopScotchHashingTest HopScotchHashingFindTest.cpp)
target_include_directories(randomFindHopScotchHashingTest PRIVATE
                ${CMAKE_SOURCE_DIR}/src/hashing
                ${CMAKE_SOURCE_DIR}/src/hashing/Concepts
                ${CMAKE_SOURCE_DIR}/src/hashing/ResizePolicies
                ${CMAKE_SOURCE_DIR}/src/benchmark/generator
                ${CMAKE_SOURCE_DIR}/src/benchmark/analyzer
                ${CMAKE_SOURCE_DIR}/test/util
                )

# Assuming your executable/library is named HashTableTest
target_link_libraries(randomFindHopScotchHashingTest 
    PRIVATE 
        absl::hash
)

add_test(NAME randomFindHopScotchHashingTestP_29      COMMAND randomFindHopScotchHashingTest -n 101       -l 0.7 -p 0.5) 
add_test(NAME randomFindHopScotchHashingTestP_179     COMMAND randomFindHopScotchHashingTest -n 1009      -l 0.7 -p 0.5)
add_test(NAME randomFindHopScotchHashingTestP_1254    COMMAND randomFindHopScotchHashingTest -n 10007     -l 0.7 -p 0.5)
add_test(NAME randomFindHopScotchHashingTestP_9657    COMMAND randomFindHopScotchHashingTest -n 100003    -l 0.7 -p 0.5)
add_test(NAME randomFindHopScotchHashingTestP_78666   COMMAND randomFindHopScotchHashingTest -n 1000003   -l 0.7 -p 0.5)
add_test(NAME randomFindHopScotchHashingTestP_665025  COMMAND randomFindHopScotchHashingTest -n 10000019  -l 0.7 -p 0.5)
add_test(NAME randomFindHopScotchHashingTestP_5762684 COMMAND randomFindHopScotchHashingTest -n 100000007 -l 0.7 -p 0.5)

set_tests_properties(randomFindHopScotchHashingTestP_29      PROPERTIES LABELS "find;unit")
set_tests_properties(randomFindHopScotchHashingTestP_179     PROPERTIES LABELS "find;unit")
set_tests_properties(randomFindHopScotchHashingTestP_1254    PROPERTIES LABELS "find;unit")
set_tests_properties(randomFindHopScotchHashingTestP_9657    PROPERTIES LABELS "find;unit")
set_tests_properties(randomFindHopScotchHashingTestP_78666   PROPERTIES LABELS "find;unit")
set_tests_properties(randomFindHopScotchHashingTestP_665025  PROPERTIES LABELS "find;stress")
set_tests_properties(randomFindHopScotchHashingTestP_5762684 PROPERTIES LABELS "find;stress")
