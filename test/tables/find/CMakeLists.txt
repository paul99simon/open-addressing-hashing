add_executable(randomFindLinearHashingTest LinearHashingFindTest.cpp)

target_include_directories(randomFindLinearHashingTest PRIVATE
                ${CMAKE_SOURCE_DIR}/include
                )

target_link_libraries(randomFindLinearHashingTest
    PRIVATE
        absl::hash
)

add_test(NAME randomFindLinearHashingTestP_29      COMMAND randomFindLinearHashingTest -n 101       -l 0.7 -p 0.5 -s 42)
add_test(NAME randomFindLinearHashingTestP_179     COMMAND randomFindLinearHashingTest -n 1009      -l 0.7 -p 0.5 -s 42)
add_test(NAME randomFindLinearHashingTestP_1254    COMMAND randomFindLinearHashingTest -n 10007     -l 0.7 -p 0.5 -s 42)
add_test(NAME randomFindLinearHashingTestP_9657    COMMAND randomFindLinearHashingTest -n 100003    -l 0.7 -p 0.5 -s 42)
add_test(NAME randomFindLinearHashingTestP_78666   COMMAND randomFindLinearHashingTest -n 1000003   -l 0.7 -p 0.5 -s 42)
add_test(NAME randomFindLinearHashingTestP_665025  COMMAND randomFindLinearHashingTest -n 10000019  -l 0.7 -p 0.5 -s 42)
add_test(NAME randomFindLinearHashingTestP_5762684 COMMAND randomFindLinearHashingTest -n 100000007 -l 0.7 -p 0.5 -s 42)

set_tests_properties(randomFindLinearHashingTestP_29      PROPERTIES LABELS "linear;find;unit")
set_tests_properties(randomFindLinearHashingTestP_179     PROPERTIES LABELS "linear;find;unit")
set_tests_properties(randomFindLinearHashingTestP_1254    PROPERTIES LABELS "linear;find;unit")
set_tests_properties(randomFindLinearHashingTestP_9657    PROPERTIES LABELS "linear;find;unit")
set_tests_properties(randomFindLinearHashingTestP_78666   PROPERTIES LABELS "linear;find;unit")
set_tests_properties(randomFindLinearHashingTestP_665025  PROPERTIES LABELS "linear;find;stress")
set_tests_properties(randomFindLinearHashingTestP_5762684 PROPERTIES LABELS "linear;find;stress")


add_executable(randomFindQuadraticHashingTest QuadraticHashingFindTest.cpp)

target_include_directories(randomFindQuadraticHashingTest PRIVATE
                ${CMAKE_SOURCE_DIR}/include
                )

target_link_libraries(randomFindQuadraticHashingTest
    PRIVATE
        absl::hash
)

add_test(NAME randomFindQuadraticHashingTestP_29      COMMAND randomFindQuadraticHashingTest -n 101       -l 0.7 -p 0.5 -s 42)
add_test(NAME randomFindQuadraticHashingTestP_179     COMMAND randomFindQuadraticHashingTest -n 1009      -l 0.7 -p 0.5 -s 42)
add_test(NAME randomFindQuadraticHashingTestP_1254    COMMAND randomFindQuadraticHashingTest -n 10007     -l 0.7 -p 0.5 -s 42)
add_test(NAME randomFindQuadraticHashingTestP_9657    COMMAND randomFindQuadraticHashingTest -n 100003    -l 0.7 -p 0.5 -s 42)
add_test(NAME randomFindQuadraticHashingTestP_78666   COMMAND randomFindQuadraticHashingTest -n 1000003   -l 0.7 -p 0.5 -s 42)
add_test(NAME randomFindQuadraticHashingTestP_665025  COMMAND randomFindQuadraticHashingTest -n 10000019  -l 0.7 -p 0.5 -s 42)
add_test(NAME randomFindQuadraticHashingTestP_5762684 COMMAND randomFindQuadraticHashingTest -n 100000007 -l 0.7 -p 0.5 -s 42)

set_tests_properties(randomFindQuadraticHashingTestP_29      PROPERTIES LABELS "quadratic;find;unit")
set_tests_properties(randomFindQuadraticHashingTestP_179     PROPERTIES LABELS "quadratic;find;unit")
set_tests_properties(randomFindQuadraticHashingTestP_1254    PROPERTIES LABELS "quadratic;find;unit")
set_tests_properties(randomFindQuadraticHashingTestP_9657    PROPERTIES LABELS "quadratic;find;unit")
set_tests_properties(randomFindQuadraticHashingTestP_78666   PROPERTIES LABELS "quadratic;find;unit")
set_tests_properties(randomFindQuadraticHashingTestP_665025  PROPERTIES LABELS "quadratic;find;stress")
set_tests_properties(randomFindQuadraticHashingTestP_5762684 PROPERTIES LABELS "quadratic;find;stress")


add_executable(randomFindDoubleHashingTest DoubleHashingFindTest.cpp)
target_include_directories(randomFindDoubleHashingTest PRIVATE
                ${CMAKE_SOURCE_DIR}/include
                )

# Assuming your executable/library is named HashTableTest
target_link_libraries(randomFindDoubleHashingTest 
    PRIVATE 
        absl::hash
)

add_test(NAME randomFindDoubleHashingTestP_29      COMMAND randomFindDoubleHashingTest -n 101       -l 0.7 -p 0.5 -s 42) 
add_test(NAME randomFindDoubleHashingTestP_179     COMMAND randomFindDoubleHashingTest -n 1009      -l 0.7 -p 0.5 -s 42)
add_test(NAME randomFindDoubleHashingTestP_1254    COMMAND randomFindDoubleHashingTest -n 10007     -l 0.7 -p 0.5 -s 42)
add_test(NAME randomFindDoubleHashingTestP_9657    COMMAND randomFindDoubleHashingTest -n 100003    -l 0.7 -p 0.5 -s 42)
add_test(NAME randomFindDoubleHashingTestP_78666   COMMAND randomFindDoubleHashingTest -n 1000003   -l 0.7 -p 0.5 -s 42)
add_test(NAME randomFindDoubleHashingTestP_665025  COMMAND randomFindDoubleHashingTest -n 10000019  -l 0.7 -p 0.5 -s 42)
add_test(NAME randomFindDoubleHashingTestP_5762684 COMMAND randomFindDoubleHashingTest -n 100000007 -l 0.7 -p 0.5 -s 42)

set_tests_properties(randomFindDoubleHashingTestP_29      PROPERTIES LABELS "double;find;unit")
set_tests_properties(randomFindDoubleHashingTestP_179     PROPERTIES LABELS "double;find;unit")
set_tests_properties(randomFindDoubleHashingTestP_1254    PROPERTIES LABELS "double;find;unit")
set_tests_properties(randomFindDoubleHashingTestP_9657    PROPERTIES LABELS "double;find;unit")
set_tests_properties(randomFindDoubleHashingTestP_78666   PROPERTIES LABELS "double;find;unit")
set_tests_properties(randomFindDoubleHashingTestP_665025  PROPERTIES LABELS "double;find;stress")
set_tests_properties(randomFindDoubleHashingTestP_5762684 PROPERTIES LABELS "double;find;stress")


add_executable(randomFindRobinHoodHashingTest RobinHoodHashingFindTest.cpp)
target_include_directories(randomFindRobinHoodHashingTest PRIVATE
                ${CMAKE_SOURCE_DIR}/include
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

set_tests_properties(randomFindRobinHoodHashingTestP_29      PROPERTIES LABELS "robinhood;find;unit")
set_tests_properties(randomFindRobinHoodHashingTestP_179     PROPERTIES LABELS "robinhood;find;unit")
set_tests_properties(randomFindRobinHoodHashingTestP_1254    PROPERTIES LABELS "robinhood;find;unit")
set_tests_properties(randomFindRobinHoodHashingTestP_9657    PROPERTIES LABELS "robinhood;find;unit")
set_tests_properties(randomFindRobinHoodHashingTestP_78666   PROPERTIES LABELS "robinhood;find;unit")
set_tests_properties(randomFindRobinHoodHashingTestP_665025  PROPERTIES LABELS "robinhood;find;stress")
set_tests_properties(randomFindRobinHoodHashingTestP_5762684 PROPERTIES LABELS "robinhood;find;stress")


add_executable(randomFindHopScotchHashingTest HopScotchHashingFindTest.cpp)
target_include_directories(randomFindHopScotchHashingTest PRIVATE
                ${CMAKE_SOURCE_DIR}/include
                )

# Assuming your executable/library is named HashTableTest
target_link_libraries(randomFindHopScotchHashingTest 
    PRIVATE 
        absl::hash
)

add_test(NAME randomFindHopScotchHashingTestP_29      COMMAND randomFindHopScotchHashingTest -n 101       -l 0.7 -p 0.5 -s 42) 
add_test(NAME randomFindHopScotchHashingTestP_179     COMMAND randomFindHopScotchHashingTest -n 1009      -l 0.7 -p 0.5 -s 42)
add_test(NAME randomFindHopScotchHashingTestP_1254    COMMAND randomFindHopScotchHashingTest -n 10007     -l 0.7 -p 0.5 -s 42)
add_test(NAME randomFindHopScotchHashingTestP_9657    COMMAND randomFindHopScotchHashingTest -n 100003    -l 0.7 -p 0.5 -s 42)
add_test(NAME randomFindHopScotchHashingTestP_78666   COMMAND randomFindHopScotchHashingTest -n 1000003   -l 0.7 -p 0.5 -s 42)
add_test(NAME randomFindHopScotchHashingTestP_665025  COMMAND randomFindHopScotchHashingTest -n 10000019  -l 0.7 -p 0.5 -s 42)
add_test(NAME randomFindHopScotchHashingTestP_5762684 COMMAND randomFindHopScotchHashingTest -n 100000007 -l 0.7 -p 0.5 -s 42)

set_tests_properties(randomFindHopScotchHashingTestP_29      PROPERTIES LABELS "hopscotch;find;unit")
set_tests_properties(randomFindHopScotchHashingTestP_179     PROPERTIES LABELS "hopscotch;find;unit")
set_tests_properties(randomFindHopScotchHashingTestP_1254    PROPERTIES LABELS "hopscotch;find;unit")
set_tests_properties(randomFindHopScotchHashingTestP_9657    PROPERTIES LABELS "hopscotch;find;unit")
set_tests_properties(randomFindHopScotchHashingTestP_78666   PROPERTIES LABELS "hopscotch;find;unit")
set_tests_properties(randomFindHopScotchHashingTestP_665025  PROPERTIES LABELS "hopscotch;find;stress")
set_tests_properties(randomFindHopScotchHashingTestP_5762684 PROPERTIES LABELS "hopscotch;find;stress")


add_executable(randomFindCuckooHashingTest CuckooHashingFindTest.cpp)
target_include_directories(randomFindCuckooHashingTest PRIVATE
                ${CMAKE_SOURCE_DIR}/include
                )

# Assuming your executable/library is named HashTableTest
target_link_libraries(randomFindCuckooHashingTest 
    PRIVATE 
        absl::hash
)

add_test(NAME randomFindCuckooHashingTestP_29      COMMAND randomFindCuckooHashingTest -n 101       -l 0.7 -p 0.5 -s 42) 
add_test(NAME randomFindCuckooHashingTestP_179     COMMAND randomFindCuckooHashingTest -n 1009      -l 0.7 -p 0.5 -s 42)
add_test(NAME randomFindCuckooHashingTestP_1254    COMMAND randomFindCuckooHashingTest -n 10007     -l 0.7 -p 0.5 -s 42)
add_test(NAME randomFindCuckooHashingTestP_9657    COMMAND randomFindCuckooHashingTest -n 100003    -l 0.7 -p 0.5 -s 42)
add_test(NAME randomFindCuckooHashingTestP_78666   COMMAND randomFindCuckooHashingTest -n 1000003   -l 0.7 -p 0.5 -s 42)
add_test(NAME randomFindCuckooHashingTestP_665025  COMMAND randomFindCuckooHashingTest -n 10000019  -l 0.7 -p 0.5 -s 42)
add_test(NAME randomFindCuckooHashingTestP_5762684 COMMAND randomFindCuckooHashingTest -n 100000007 -l 0.7 -p 0.5 -s 42)

set_tests_properties(randomFindCuckooHashingTestP_29      PROPERTIES LABELS "cuckoo;find;unit")
set_tests_properties(randomFindCuckooHashingTestP_179     PROPERTIES LABELS "cuckoo;find;unit")
set_tests_properties(randomFindCuckooHashingTestP_1254    PROPERTIES LABELS "cuckoo;find;unit")
set_tests_properties(randomFindCuckooHashingTestP_9657    PROPERTIES LABELS "cuckoo;find;unit")
set_tests_properties(randomFindCuckooHashingTestP_78666   PROPERTIES LABELS "cuckoo;find;unit")
set_tests_properties(randomFindCuckooHashingTestP_665025  PROPERTIES LABELS "cuckoo;find;stress")
set_tests_properties(randomFindCuckooHashingTestP_5762684 PROPERTIES LABELS "cuckoo;find;stress")
