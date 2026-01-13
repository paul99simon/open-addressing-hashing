add_executable(randomRemoveLinearHashingTest LinearHashingRemoveTest.cpp)

target_include_directories(randomRemoveLinearHashingTest PRIVATE
                ${CMAKE_SOURCE_DIR}/include
                )

target_link_libraries(randomRemoveLinearHashingTest
    PRIVATE
        absl::hash
)

add_test(NAME randomRemoveLinearHashingTestP_29      COMMAND randomRemoveLinearHashingTest -n 101       -l 0.7 -p 0.5 -s 42)
add_test(NAME randomRemoveLinearHashingTestP_179     COMMAND randomRemoveLinearHashingTest -n 1009      -l 0.7 -p 0.5 -s 42)
add_test(NAME randomRemoveLinearHashingTestP_1254    COMMAND randomRemoveLinearHashingTest -n 10007     -l 0.7 -p 0.5 -s 42)
add_test(NAME randomRemoveLinearHashingTestP_9657    COMMAND randomRemoveLinearHashingTest -n 100003    -l 0.7 -p 0.5 -s 42)
add_test(NAME randomRemoveLinearHashingTestP_78666   COMMAND randomRemoveLinearHashingTest -n 1000003   -l 0.7 -p 0.5 -s 42)
add_test(NAME randomRemoveLinearHashingTestP_665025  COMMAND randomRemoveLinearHashingTest -n 10000019  -l 0.7 -p 0.5 -s 42)
add_test(NAME randomRemoveLinearHashingTestP_5762684 COMMAND randomRemoveLinearHashingTest -n 100000007 -l 0.7 -p 0.5 -s 42)

set_tests_properties(randomRemoveLinearHashingTestP_29      PROPERTIES LABELS "linear;remove;unit")
set_tests_properties(randomRemoveLinearHashingTestP_179     PROPERTIES LABELS "linear;remove;unit")
set_tests_properties(randomRemoveLinearHashingTestP_1254    PROPERTIES LABELS "linear;remove;unit")
set_tests_properties(randomRemoveLinearHashingTestP_9657    PROPERTIES LABELS "linear;remove;unit")
set_tests_properties(randomRemoveLinearHashingTestP_78666   PROPERTIES LABELS "linear;remove;unit")
set_tests_properties(randomRemoveLinearHashingTestP_665025  PROPERTIES LABELS "linear;remove;stress")
set_tests_properties(randomRemoveLinearHashingTestP_5762684 PROPERTIES LABELS "linear;remove;stress")

add_executable(randomRemoveQuadraticHashingTest QuadraticHashingRemoveTest.cpp)

target_include_directories(randomRemoveQuadraticHashingTest PRIVATE
                ${CMAKE_SOURCE_DIR}/include
                )

target_link_libraries(randomRemoveQuadraticHashingTest
    PRIVATE
        absl::hash
)

add_test(NAME randomRemoveQuadraticHashingTestP_29      COMMAND randomRemoveQuadraticHashingTest -n 101       -l 0.7 -p 0.5 -s 42)
add_test(NAME randomRemoveQuadraticHashingTestP_179     COMMAND randomRemoveQuadraticHashingTest -n 1009      -l 0.7 -p 0.5 -s 42)
add_test(NAME randomRemoveQuadraticHashingTestP_1254    COMMAND randomRemoveQuadraticHashingTest -n 10007     -l 0.7 -p 0.5 -s 42)
add_test(NAME randomRemoveQuadraticHashingTestP_9657    COMMAND randomRemoveQuadraticHashingTest -n 100003    -l 0.7 -p 0.5 -s 42)
add_test(NAME randomRemoveQuadraticHashingTestP_78666   COMMAND randomRemoveQuadraticHashingTest -n 1000003   -l 0.7 -p 0.5 -s 42)
add_test(NAME randomRemoveQuadraticHashingTestP_665025  COMMAND randomRemoveQuadraticHashingTest -n 10000019  -l 0.7 -p 0.5 -s 42)
add_test(NAME randomRemoveQuadraticHashingTestP_5762684 COMMAND randomRemoveQuadraticHashingTest -n 100000007 -l 0.7 -p 0.5 -s 42)

set_tests_properties(randomRemoveQuadraticHashingTestP_29      PROPERTIES LABELS "quadratic;remove;unit")
set_tests_properties(randomRemoveQuadraticHashingTestP_179     PROPERTIES LABELS "quadratic;remove;unit")
set_tests_properties(randomRemoveQuadraticHashingTestP_1254    PROPERTIES LABELS "quadratic;remove;unit")
set_tests_properties(randomRemoveQuadraticHashingTestP_9657    PROPERTIES LABELS "quadratic;remove;unit")
set_tests_properties(randomRemoveQuadraticHashingTestP_78666   PROPERTIES LABELS "quadratic;remove;unit")
set_tests_properties(randomRemoveQuadraticHashingTestP_665025  PROPERTIES LABELS "quadratic;remove;stress")
set_tests_properties(randomRemoveQuadraticHashingTestP_5762684 PROPERTIES LABELS "quadratic;remove;stress")


add_executable(randomRemoveDoubleHashingTest DoubleHashingRemoveTest.cpp)

target_include_directories(randomRemoveDoubleHashingTest PRIVATE
                ${CMAKE_SOURCE_DIR}/include
                )

# Assuming your executable/library is named HashTableTest
target_link_libraries(randomRemoveDoubleHashingTest 
    PRIVATE 
        absl::hash
)

add_test(NAME RandomRemoveDoubleHashingTestP_29      COMMAND randomRemoveDoubleHashingTest -n 101       -l 0.7 -p 0.5 -s 42)
add_test(NAME RandomRemoveDoubleHashingTestP_179     COMMAND randomRemoveDoubleHashingTest -n 1009      -l 0.7 -p 0.5 -s 42)
add_test(NAME RandomRemoveDoubleHashingTestP_1254    COMMAND randomRemoveDoubleHashingTest -n 10007     -l 0.7 -p 0.5 -s 42)
add_test(NAME RandomRemoveDoubleHashingTestP_9657    COMMAND randomRemoveDoubleHashingTest -n 100003    -l 0.7 -p 0.5 -s 42)
add_test(NAME RandomRemoveDoubleHashingTestP_78666   COMMAND randomRemoveDoubleHashingTest -n 1000003   -l 0.7 -p 0.5 -s 42)
add_test(NAME RandomRemoveDoubleHashingTestP_665025  COMMAND randomRemoveDoubleHashingTest -n 10000019  -l 0.7 -p 0.5 -s 42)
add_test(NAME RandomRemoveDoubleHashingTestP_5762684 COMMAND randomRemoveDoubleHashingTest -n 100000007 -l 0.7 -p 0.5 -s 42)

set_tests_properties(RandomRemoveDoubleHashingTestP_29      PROPERTIES LABELS "double;remove;unit")
set_tests_properties(RandomRemoveDoubleHashingTestP_179     PROPERTIES LABELS "double;remove;unit")
set_tests_properties(RandomRemoveDoubleHashingTestP_1254    PROPERTIES LABELS "double;remove;unit")
set_tests_properties(RandomRemoveDoubleHashingTestP_9657    PROPERTIES LABELS "double;remove;unit")
set_tests_properties(RandomRemoveDoubleHashingTestP_78666   PROPERTIES LABELS "double;remove;unit")
set_tests_properties(RandomRemoveDoubleHashingTestP_665025  PROPERTIES LABELS "double;remove;stress")
set_tests_properties(RandomRemoveDoubleHashingTestP_5762684 PROPERTIES LABELS "double;remove;stress")

add_executable(randomRemoveRobinHoodHashingTest RobinHoodHashingRemoveTest.cpp)

target_include_directories(randomRemoveRobinHoodHashingTest PRIVATE
                ${CMAKE_SOURCE_DIR}/include
                )

# Assuming your executable/library is named HashTableTest
target_link_libraries(randomRemoveRobinHoodHashingTest 
    PRIVATE 
        absl::hash
)

add_test(NAME RandomRemoveRobinHoodHashingTestP_29      COMMAND randomRemoveRobinHoodHashingTest -n 101       -l 0.7 -p 0.5 -s 42)
add_test(NAME RandomRemoveRobinHoodHashingTestP_179     COMMAND randomRemoveRobinHoodHashingTest -n 1009      -l 0.7 -p 0.5 -s 42)
add_test(NAME RandomRemoveRobinHoodHashingTestP_1254    COMMAND randomRemoveRobinHoodHashingTest -n 10007     -l 0.7 -p 0.5 -s 42)
add_test(NAME RandomRemoveRobinHoodHashingTestP_9657    COMMAND randomRemoveRobinHoodHashingTest -n 100003    -l 0.7 -p 0.5 -s 42)
add_test(NAME RandomRemoveRobinHoodHashingTestP_78666   COMMAND randomRemoveRobinHoodHashingTest -n 1000003   -l 0.7 -p 0.5 -s 42)
add_test(NAME RandomRemoveRobinHoodHashingTestP_665025  COMMAND randomRemoveRobinHoodHashingTest -n 10000019  -l 0.7 -p 0.5 -s 42)
add_test(NAME RandomRemoveRobinHoodHashingTestP_5762684 COMMAND randomRemoveRobinHoodHashingTest -n 100000007 -l 0.7 -p 0.5 -s 42)

set_tests_properties(RandomRemoveRobinHoodHashingTestP_29      PROPERTIES LABELS "robinhood;remove;unit")
set_tests_properties(RandomRemoveRobinHoodHashingTestP_179     PROPERTIES LABELS "robinhood;remove;unit")
set_tests_properties(RandomRemoveRobinHoodHashingTestP_1254    PROPERTIES LABELS "robinhood;remove;unit")
set_tests_properties(RandomRemoveRobinHoodHashingTestP_9657    PROPERTIES LABELS "robinhood;remove;unit")
set_tests_properties(RandomRemoveRobinHoodHashingTestP_78666   PROPERTIES LABELS "robinhood;remove;unit")
set_tests_properties(RandomRemoveRobinHoodHashingTestP_665025  PROPERTIES LABELS "robinhood;remove;stress")
set_tests_properties(RandomRemoveRobinHoodHashingTestP_5762684 PROPERTIES LABELS "robinhood;remove;stress")

add_executable(randomRemoveHopScotchHashingTest HopScotchHashingRemoveTest.cpp)

target_include_directories(randomRemoveHopScotchHashingTest PRIVATE
                ${CMAKE_SOURCE_DIR}/include
                )

# Assuming your executable/library is named HashTableTest
target_link_libraries(randomRemoveHopScotchHashingTest 
    PRIVATE 
        absl::hash
)

add_test(NAME randomRemoveHopScotchHashingTestP_29      COMMAND randomRemoveHopScotchHashingTest -n 101       -l 0.7 -p 0.5 -s 42)
add_test(NAME randomRemoveHopScotchHashingTestP_179     COMMAND randomRemoveHopScotchHashingTest -n 1009      -l 0.7 -p 0.5 -s 42)
add_test(NAME randomRemoveHopScotchHashingTestP_1254    COMMAND randomRemoveHopScotchHashingTest -n 10007     -l 0.7 -p 0.5 -s 42)
add_test(NAME randomRemoveHopScotchHashingTestP_9657    COMMAND randomRemoveHopScotchHashingTest -n 100003    -l 0.7 -p 0.5 -s 42)
add_test(NAME randomRemoveHopScotchHashingTestP_78666   COMMAND randomRemoveHopScotchHashingTest -n 1000003   -l 0.7 -p 0.5 -s 42)
add_test(NAME randomRemoveHopScotchHashingTestP_665025  COMMAND randomRemoveHopScotchHashingTest -n 10000019  -l 0.7 -p 0.5 -s 42)
add_test(NAME randomRemoveHopScotchHashingTestP_5762684 COMMAND randomRemoveHopScotchHashingTest -n 100000007 -l 0.7 -p 0.5 -s 42)

set_tests_properties(randomRemoveHopScotchHashingTestP_29      PROPERTIES LABELS "hopscotch;remove;unit")
set_tests_properties(randomRemoveHopScotchHashingTestP_179     PROPERTIES LABELS "hopscotch;remove;unit")
set_tests_properties(randomRemoveHopScotchHashingTestP_1254    PROPERTIES LABELS "hopscotch;remove;unit")
set_tests_properties(randomRemoveHopScotchHashingTestP_9657    PROPERTIES LABELS "hopscotch;remove;unit")
set_tests_properties(randomRemoveHopScotchHashingTestP_78666   PROPERTIES LABELS "hopscotch;remove;unit")
set_tests_properties(randomRemoveHopScotchHashingTestP_665025  PROPERTIES LABELS "hopscotch;remove;stress")
set_tests_properties(randomRemoveHopScotchHashingTestP_5762684 PROPERTIES LABELS "hopscotch;remove;stress")


add_executable(randomRemoveCuckooHashingTest CuckooHashingRemoveTest.cpp)

target_include_directories(randomRemoveCuckooHashingTest PRIVATE
                ${CMAKE_SOURCE_DIR}/include
                )

# Assuming your executable/library is named HashTableTest
target_link_libraries(randomRemoveCuckooHashingTest
    PRIVATE 
        absl::hash
)

add_test(NAME randomRemoveCuckooHashingTestP_29      COMMAND randomRemoveCuckooHashingTest -n 101       -l 0.7 -p 0.5 -s 42)
add_test(NAME randomRemoveCuckooHashingTestP_179     COMMAND randomRemoveCuckooHashingTest -n 1009      -l 0.7 -p 0.5 -s 42)
add_test(NAME randomRemoveCuckooHashingTestP_1254    COMMAND randomRemoveCuckooHashingTest -n 10007     -l 0.7 -p 0.5 -s 42)
add_test(NAME randomRemoveCuckooHashingTestP_9657    COMMAND randomRemoveCuckooHashingTest -n 100003    -l 0.7 -p 0.5 -s 42)
add_test(NAME randomRemoveCuckooHashingTestP_78666   COMMAND randomRemoveCuckooHashingTest -n 1000003   -l 0.7 -p 0.5 -s 42)
add_test(NAME randomRemoveCuckooHashingTestP_665025  COMMAND randomRemoveCuckooHashingTest -n 10000019  -l 0.7 -p 0.5 -s 42)
add_test(NAME randomRemoveCuckooHashingTestP_5762684 COMMAND randomRemoveCuckooHashingTest -n 100000007 -l 0.7 -p 0.5 -s 42)

set_tests_properties(randomRemoveCuckooHashingTestP_29      PROPERTIES LABELS "cuckoo;remove;unit")
set_tests_properties(randomRemoveCuckooHashingTestP_179     PROPERTIES LABELS "cuckoo;remove;unit")
set_tests_properties(randomRemoveCuckooHashingTestP_1254    PROPERTIES LABELS "cuckoo;remove;unit")
set_tests_properties(randomRemoveCuckooHashingTestP_9657    PROPERTIES LABELS "cuckoo;remove;unit")
set_tests_properties(randomRemoveCuckooHashingTestP_78666   PROPERTIES LABELS "cuckoo;remove;unit")
set_tests_properties(randomRemoveCuckooHashingTestP_665025  PROPERTIES LABELS "cuckoo;remove;stress")
set_tests_properties(randomRemoveCuckooHashingTestP_5762684 PROPERTIES LABELS "cuckoo;remove;stress")
