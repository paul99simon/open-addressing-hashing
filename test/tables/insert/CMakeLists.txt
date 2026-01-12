add_executable(randomInsertLinearHashingTest LinearHashingInsertTest.cpp)

target_include_directories(randomInsertLinearHashingTest PRIVATE
                ${CMAKE_SOURCE_DIR}/include
                )

target_link_libraries(randomInsertLinearHashingTest
    PRIVATE
        absl::hash
)

add_test(NAME randomInsertLinearHashingTestP_29      COMMAND randomInsertLinearHashingTest -n 101       -l 0.7 -s 42)
add_test(NAME randomInsertLinearHashingTestP_179     COMMAND randomInsertLinearHashingTest -n 1009      -l 0.7 -s 42)
add_test(NAME randomInsertLinearHashingTestP_1254    COMMAND randomInsertLinearHashingTest -n 10007     -l 0.7 -s 42)
add_test(NAME randomInsertLinearHashingTestP_9657    COMMAND randomInsertLinearHashingTest -n 100003    -l 0.7 -s 42)
add_test(NAME randomInsertLinearHashingTestP_78666   COMMAND randomInsertLinearHashingTest -n 1000003   -l 0.7 -s 42)
add_test(NAME randomInsertLinearHashingTestP_665025  COMMAND randomInsertLinearHashingTest -n 10000019  -l 0.7 -s 42)
add_test(NAME randomInsertLinearHashingTestP_5762684 COMMAND randomInsertLinearHashingTest -n 100000007 -l 0.7 -s 42)

set_tests_properties(randomInsertLinearHashingTestP_29      PROPERTIES LABELS "linear;insert;unit")
set_tests_properties(randomInsertLinearHashingTestP_179     PROPERTIES LABELS "linear;insert;unit")
set_tests_properties(randomInsertLinearHashingTestP_1254    PROPERTIES LABELS "linear;insert;unit")
set_tests_properties(randomInsertLinearHashingTestP_9657    PROPERTIES LABELS "linear;insert;unit")
set_tests_properties(randomInsertLinearHashingTestP_78666   PROPERTIES LABELS "linear;insert;unit")
set_tests_properties(randomInsertLinearHashingTestP_665025  PROPERTIES LABELS "linear;insert;stress")
set_tests_properties(randomInsertLinearHashingTestP_5762684 PROPERTIES LABELS "linear;insert;stress")


add_executable(randomInsertQuadraticHashingTest QuadraticHashingInsertTest.cpp)

target_include_directories(randomInsertQuadraticHashingTest PRIVATE
                ${CMAKE_SOURCE_DIR}/include
                )

target_link_libraries(randomInsertQuadraticHashingTest
    PRIVATE
        absl::hash
)

add_test(NAME randomInsertQuadraticHashingTestP_29      COMMAND randomInsertQuadraticHashingTest -n 101       -l 0.7 -s 42)
add_test(NAME randomInsertQuadraticHashingTestP_179     COMMAND randomInsertQuadraticHashingTest -n 1009      -l 0.7 -s 42)
add_test(NAME randomInsertQuadraticHashingTestP_1254    COMMAND randomInsertQuadraticHashingTest -n 10007     -l 0.7 -s 42)
add_test(NAME randomInsertQuadraticHashingTestP_9657    COMMAND randomInsertQuadraticHashingTest -n 100003    -l 0.7 -s 42)
add_test(NAME randomInsertQuadraticHashingTestP_78666   COMMAND randomInsertQuadraticHashingTest -n 1000003   -l 0.7 -s 42)
add_test(NAME randomInsertQuadraticHashingTestP_665025  COMMAND randomInsertQuadraticHashingTest -n 10000019  -l 0.7 -s 42)
add_test(NAME randomInsertQuadraticHashingTestP_5762684 COMMAND randomInsertQuadraticHashingTest -n 100000007 -l 0.7 -s 42)

set_tests_properties(randomInsertQuadraticHashingTestP_29      PROPERTIES LABELS "quadratic;insert;unit")
set_tests_properties(randomInsertQuadraticHashingTestP_179     PROPERTIES LABELS "quadratic;insert;unit")
set_tests_properties(randomInsertQuadraticHashingTestP_1254    PROPERTIES LABELS "quadratic;insert;unit")
set_tests_properties(randomInsertQuadraticHashingTestP_9657    PROPERTIES LABELS "quadratic;insert;unit")
set_tests_properties(randomInsertQuadraticHashingTestP_78666   PROPERTIES LABELS "quadratic;insert;unit")
set_tests_properties(randomInsertQuadraticHashingTestP_665025  PROPERTIES LABELS "quadratic;insert;stress")
set_tests_properties(randomInsertQuadraticHashingTestP_5762684 PROPERTIES LABELS "quadratic;insert;stress")


add_executable(randomInsertDoubleHashingTest DoubleHashingInsertTest.cpp)

target_include_directories(randomInsertDoubleHashingTest PRIVATE
                ${CMAKE_SOURCE_DIR}/include
                )

# Assuming your executable/library is named HashTableTest
target_link_libraries(randomInsertDoubleHashingTest 
    PRIVATE 
        absl::hash
)

add_test(NAME RandomInsertDoubleHashingTestP_29      COMMAND randomInsertDoubleHashingTest -n 101       -l 0.7 -s 42)
add_test(NAME RandomInsertDoubleHashingTestP_179     COMMAND randomInsertDoubleHashingTest -n 1009      -l 0.7 -s 42)
add_test(NAME RandomInsertDoubleHashingTestP_1254    COMMAND randomInsertDoubleHashingTest -n 10007     -l 0.7 -s 42)
add_test(NAME RandomInsertDoubleHashingTestP_9657    COMMAND randomInsertDoubleHashingTest -n 100003    -l 0.7 -s 42)
add_test(NAME RandomInsertDoubleHashingTestP_78666   COMMAND randomInsertDoubleHashingTest -n 1000003   -l 0.7 -s 42)
add_test(NAME RandomInsertDoubleHashingTestP_665025  COMMAND randomInsertDoubleHashingTest -n 10000019  -l 0.7 -s 42)
add_test(NAME RandomInsertDoubleHashingTestP_5762684 COMMAND randomInsertDoubleHashingTest -n 100000007 -l 0.7 -s 42)

set_tests_properties(RandomInsertDoubleHashingTestP_29      PROPERTIES LABELS "double;insert;unit")
set_tests_properties(RandomInsertDoubleHashingTestP_179     PROPERTIES LABELS "double;insert;unit")
set_tests_properties(RandomInsertDoubleHashingTestP_1254    PROPERTIES LABELS "double;insert;unit")
set_tests_properties(RandomInsertDoubleHashingTestP_9657    PROPERTIES LABELS "double;insert;unit")
set_tests_properties(RandomInsertDoubleHashingTestP_78666   PROPERTIES LABELS "double;insert;unit")
set_tests_properties(RandomInsertDoubleHashingTestP_665025  PROPERTIES LABELS "double;insert;stress")
set_tests_properties(RandomInsertDoubleHashingTestP_5762684 PROPERTIES LABELS "double;insert;stress")

add_executable(randomInsertRobinHoodHashingTest RobinHoodHashingInsertTest.cpp)

target_include_directories(randomInsertRobinHoodHashingTest PRIVATE
                ${CMAKE_SOURCE_DIR}/include
                )

# Assuming your executable/library is named HashTableTest
target_link_libraries(randomInsertRobinHoodHashingTest 
    PRIVATE 
        absl::hash
)

add_test(NAME RandomInsertRobinHoodHashingTestP_29      COMMAND randomInsertRobinHoodHashingTest -n 101       -l 0.7 -s 42)
add_test(NAME RandomInsertRobinHoodHashingTestP_179     COMMAND randomInsertRobinHoodHashingTest -n 1009      -l 0.7 -s 42)
add_test(NAME RandomInsertRobinHoodHashingTestP_1254    COMMAND randomInsertRobinHoodHashingTest -n 10007     -l 0.7 -s 42)
add_test(NAME RandomInsertRobinHoodHashingTestP_9657    COMMAND randomInsertRobinHoodHashingTest -n 100003    -l 0.7 -s 42)
add_test(NAME RandomInsertRobinHoodHashingTestP_78666   COMMAND randomInsertRobinHoodHashingTest -n 1000003   -l 0.7 -s 42)
add_test(NAME RandomInsertRobinHoodHashingTestP_665025  COMMAND randomInsertRobinHoodHashingTest -n 10000019  -l 0.7 -s 42)
add_test(NAME RandomInsertRobinHoodHashingTestP_5762684 COMMAND randomInsertRobinHoodHashingTest -n 100000007 -l 0.7 -s 42)

set_tests_properties(RandomInsertRobinHoodHashingTestP_29      PROPERTIES LABELS "robinhood;insert;unit")
set_tests_properties(RandomInsertRobinHoodHashingTestP_179     PROPERTIES LABELS "robinhood;insert;unit")
set_tests_properties(RandomInsertRobinHoodHashingTestP_1254    PROPERTIES LABELS "robinhood;insert;unit")
set_tests_properties(RandomInsertRobinHoodHashingTestP_9657    PROPERTIES LABELS "robinhood;insert;unit")
set_tests_properties(RandomInsertRobinHoodHashingTestP_78666   PROPERTIES LABELS "robinhood;insert;unit")
set_tests_properties(RandomInsertRobinHoodHashingTestP_665025  PROPERTIES LABELS "robinhood;insert;stress")
set_tests_properties(RandomInsertRobinHoodHashingTestP_5762684 PROPERTIES LABELS "robinhood;insert;stress")


add_executable(randomInsertHopScotchHashingTest HopScotchHashingInsertTest.cpp)

target_include_directories(randomInsertHopScotchHashingTest PRIVATE
                ${CMAKE_SOURCE_DIR}/include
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

set_tests_properties(randomInsertHopScotchHashingTestP_29      PROPERTIES LABELS "hopscotch;insert;unit")
set_tests_properties(randomInsertHopScotchHashingTestP_179     PROPERTIES LABELS "hopscotch;insert;unit")
set_tests_properties(randomInsertHopScotchHashingTestP_1254    PROPERTIES LABELS "hopscotch;insert;unit")
set_tests_properties(randomInsertHopScotchHashingTestP_9657    PROPERTIES LABELS "hopscotch;insert;unit")
set_tests_properties(randomInsertHopScotchHashingTestP_78666   PROPERTIES LABELS "hopscotch;insert;unit")
set_tests_properties(randomInsertHopScotchHashingTestP_665025  PROPERTIES LABELS "hopscotch;insert;stress")
set_tests_properties(randomInsertHopScotchHashingTestP_5762684 PROPERTIES LABELS "hopscotch;insert;stress")

add_executable(randomInsertCuckooHashingTest CuckooHashingInsertTest.cpp)

target_include_directories(randomInsertCuckooHashingTest PRIVATE
                ${CMAKE_SOURCE_DIR}/include
                )

# Assuming your executable/library is named HashTableTest
target_link_libraries(randomInsertCuckooHashingTest 
    PRIVATE 
        absl::hash
)

add_test(NAME randomInsertCuckooHashingTestP_29      COMMAND randomInsertCuckooHashingTest -n 101       -l 0.7 -s 42)
add_test(NAME randomInsertCuckooHashingTestP_179     COMMAND randomInsertCuckooHashingTest -n 1009      -l 0.7 -s 42)
add_test(NAME randomInsertCuckooHashingTestP_1254    COMMAND randomInsertCuckooHashingTest -n 10007     -l 0.7 -s 42)
add_test(NAME randomInsertCuckooHashingTestP_9657    COMMAND randomInsertCuckooHashingTest -n 100003    -l 0.7 -s 42)
add_test(NAME randomInsertCuckooHashingTestP_78666   COMMAND randomInsertCuckooHashingTest -n 1000003   -l 0.7 -s 42)
add_test(NAME randomInsertCuckooHashingTestP_665025  COMMAND randomInsertCuckooHashingTest -n 10000019  -l 0.7 -s 42)
add_test(NAME randomInsertCuckooHashingTestP_5762684 COMMAND randomInsertCuckooHashingTest -n 100000007 -l 0.7 -s 42)

set_tests_properties(randomInsertCuckooHashingTestP_29      PROPERTIES LABELS "cuckoo;insert;unit")
set_tests_properties(randomInsertCuckooHashingTestP_179     PROPERTIES LABELS "cuckoo;insert;unit")
set_tests_properties(randomInsertCuckooHashingTestP_1254    PROPERTIES LABELS "cuckoo;insert;unit")
set_tests_properties(randomInsertCuckooHashingTestP_9657    PROPERTIES LABELS "cuckoo;insert;unit")
set_tests_properties(randomInsertCuckooHashingTestP_78666   PROPERTIES LABELS "cuckoo;insert;unit")
set_tests_properties(randomInsertCuckooHashingTestP_665025  PROPERTIES LABELS "cuckoo;insert;stress")
set_tests_properties(randomInsertCuckooHashingTestP_5762684 PROPERTIES LABELS "cuckoo;insert;stress")
