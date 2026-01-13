add_executable(randomContainsLinearHashingTest LinearHashingContainsTest.cpp)

target_include_directories(randomContainsLinearHashingTest PRIVATE
                ${CMAKE_SOURCE_DIR}/include
                )

target_link_libraries(randomContainsLinearHashingTest
    PRIVATE
        absl::hash
)

add_test(NAME randomContainsLinearHashingTestP_29      COMMAND randomContainsLinearHashingTest -n 101       -l 0.7 -p 0.5 -s 42)
add_test(NAME randomContainsLinearHashingTestP_179     COMMAND randomContainsLinearHashingTest -n 1009      -l 0.7 -p 0.5 -s 42)
add_test(NAME randomContainsLinearHashingTestP_1254    COMMAND randomContainsLinearHashingTest -n 10007     -l 0.7 -p 0.5 -s 42)
add_test(NAME randomContainsLinearHashingTestP_9657    COMMAND randomContainsLinearHashingTest -n 100003    -l 0.7 -p 0.5 -s 42)
add_test(NAME randomContainsLinearHashingTestP_78666   COMMAND randomContainsLinearHashingTest -n 1000003   -l 0.7 -p 0.5 -s 42)
add_test(NAME randomContainsLinearHashingTestP_665025  COMMAND randomContainsLinearHashingTest -n 10000019  -l 0.7 -p 0.5 -s 42)
add_test(NAME randomContainsLinearHashingTestP_5762684 COMMAND randomContainsLinearHashingTest -n 100000007 -l 0.7 -p 0.5 -s 42)

set_tests_properties(randomContainsLinearHashingTestP_29      PROPERTIES LABELS "linear;contains;unit")
set_tests_properties(randomContainsLinearHashingTestP_179     PROPERTIES LABELS "linear;contains;unit")
set_tests_properties(randomContainsLinearHashingTestP_1254    PROPERTIES LABELS "linear;contains;unit")
set_tests_properties(randomContainsLinearHashingTestP_9657    PROPERTIES LABELS "linear;contains;unit")
set_tests_properties(randomContainsLinearHashingTestP_78666   PROPERTIES LABELS "linear;contains;unit")
set_tests_properties(randomContainsLinearHashingTestP_665025  PROPERTIES LABELS "linear;contains;stress")
set_tests_properties(randomContainsLinearHashingTestP_5762684 PROPERTIES LABELS "linear;contains;stress")


add_executable(randomContainsQuadraticHashingTest QuadraticHashingContainsTest.cpp)

target_include_directories(randomContainsQuadraticHashingTest PRIVATE
                ${CMAKE_SOURCE_DIR}/include
                )

target_link_libraries(randomContainsQuadraticHashingTest
    PRIVATE
        absl::hash
)

add_test(NAME randomContainsQuadraticHashingTestP_29      COMMAND randomContainsQuadraticHashingTest -n 101       -l 0.7 -p 0.5 -s 42)
add_test(NAME randomContainsQuadraticHashingTestP_179     COMMAND randomContainsQuadraticHashingTest -n 1009      -l 0.7 -p 0.5 -s 42)
add_test(NAME randomContainsQuadraticHashingTestP_1254    COMMAND randomContainsQuadraticHashingTest -n 10007     -l 0.7 -p 0.5 -s 42)
add_test(NAME randomContainsQuadraticHashingTestP_9657    COMMAND randomContainsQuadraticHashingTest -n 100003    -l 0.7 -p 0.5 -s 42)
add_test(NAME randomContainsQuadraticHashingTestP_78666   COMMAND randomContainsQuadraticHashingTest -n 1000003   -l 0.7 -p 0.5 -s 42)
add_test(NAME randomContainsQuadraticHashingTestP_665025  COMMAND randomContainsQuadraticHashingTest -n 10000019  -l 0.7 -p 0.5 -s 42)
add_test(NAME randomContainsQuadraticHashingTestP_5762684 COMMAND randomContainsQuadraticHashingTest -n 100000007 -l 0.7 -p 0.5 -s 42)

set_tests_properties(randomContainsQuadraticHashingTestP_29      PROPERTIES LABELS "quadratic;contains;unit")
set_tests_properties(randomContainsQuadraticHashingTestP_179     PROPERTIES LABELS "quadratic;contains;unit")
set_tests_properties(randomContainsQuadraticHashingTestP_1254    PROPERTIES LABELS "quadratic;contains;unit")
set_tests_properties(randomContainsQuadraticHashingTestP_9657    PROPERTIES LABELS "quadratic;contains;unit")
set_tests_properties(randomContainsQuadraticHashingTestP_78666   PROPERTIES LABELS "quadratic;contains;unit")
set_tests_properties(randomContainsQuadraticHashingTestP_665025  PROPERTIES LABELS "quadratic;contains;stress")
set_tests_properties(randomContainsQuadraticHashingTestP_5762684 PROPERTIES LABELS "quadratic;contains;stress")

add_executable(randomContainsDoubleHashingTest DoubleHashingContainsTest.cpp)
target_include_directories(randomContainsDoubleHashingTest PRIVATE
                ${CMAKE_SOURCE_DIR}/include
                )

# Assuming your executable/library is named HashTableTest
target_link_libraries(randomContainsDoubleHashingTest 
    PRIVATE 
        absl::hash
)

add_test(NAME randomContainsDoubleHashingTestP_29      COMMAND randomContainsDoubleHashingTest -n 101       -l 0.7 -p 0.5 -s 42) 
add_test(NAME randomContainsDoubleHashingTestP_179     COMMAND randomContainsDoubleHashingTest -n 1009      -l 0.7 -p 0.5 -s 42)
add_test(NAME randomContainsDoubleHashingTestP_1254    COMMAND randomContainsDoubleHashingTest -n 10007     -l 0.7 -p 0.5 -s 42)
add_test(NAME randomContainsDoubleHashingTestP_9657    COMMAND randomContainsDoubleHashingTest -n 100003    -l 0.7 -p 0.5 -s 42)
add_test(NAME randomContainsDoubleHashingTestP_78666   COMMAND randomContainsDoubleHashingTest -n 1000003   -l 0.7 -p 0.5 -s 42)
add_test(NAME randomContainsDoubleHashingTestP_665025  COMMAND randomContainsDoubleHashingTest -n 10000019  -l 0.7 -p 0.5 -s 42)
add_test(NAME randomContainsDoubleHashingTestP_5762684 COMMAND randomContainsDoubleHashingTest -n 100000007 -l 0.7 -p 0.5 -s 42)

set_tests_properties(randomContainsDoubleHashingTestP_29      PROPERTIES LABELS "double;contains;unit")
set_tests_properties(randomContainsDoubleHashingTestP_179     PROPERTIES LABELS "double;contains;unit")
set_tests_properties(randomContainsDoubleHashingTestP_1254    PROPERTIES LABELS "double;contains;unit")
set_tests_properties(randomContainsDoubleHashingTestP_9657    PROPERTIES LABELS "double;contains;unit")
set_tests_properties(randomContainsDoubleHashingTestP_78666   PROPERTIES LABELS "double;contains;unit")
set_tests_properties(randomContainsDoubleHashingTestP_665025  PROPERTIES LABELS "double;contains;stress")
set_tests_properties(randomContainsDoubleHashingTestP_5762684 PROPERTIES LABELS "double;contains;stress")


add_executable(randomContainsRobinHoodHashingTest RobinHoodHashingContainsTest.cpp)
target_include_directories(randomContainsRobinHoodHashingTest PRIVATE
                ${CMAKE_SOURCE_DIR}/include
                )

# Assuming your executable/library is named HashTableTest
target_link_libraries(randomContainsRobinHoodHashingTest 
    PRIVATE 
        absl::hash
)

add_test(NAME randomContainsRobinHoodHashingTestP_29      COMMAND randomContainsRobinHoodHashingTest -n 101       -l 0.7 -p 0.5 -s 42) 
add_test(NAME randomContainsRobinHoodHashingTestP_179     COMMAND randomContainsRobinHoodHashingTest -n 1009      -l 0.7 -p 0.5 -s 42)
add_test(NAME randomContainsRobinHoodHashingTestP_1254    COMMAND randomContainsRobinHoodHashingTest -n 10007     -l 0.7 -p 0.5 -s 42)
add_test(NAME randomContainsRobinHoodHashingTestP_9657    COMMAND randomContainsRobinHoodHashingTest -n 100003    -l 0.7 -p 0.5 -s 42)
add_test(NAME randomContainsRobinHoodHashingTestP_78666   COMMAND randomContainsRobinHoodHashingTest -n 1000003   -l 0.7 -p 0.5 -s 42)
add_test(NAME randomContainsRobinHoodHashingTestP_665025  COMMAND randomContainsRobinHoodHashingTest -n 10000019  -l 0.7 -p 0.5 -s 42)
add_test(NAME randomContainsRobinHoodHashingTestP_5762684 COMMAND randomContainsRobinHoodHashingTest -n 100000007 -l 0.7 -p 0.5 -s 42)

set_tests_properties(randomContainsRobinHoodHashingTestP_29      PROPERTIES LABELS "robinhood;contains;unit")
set_tests_properties(randomContainsRobinHoodHashingTestP_179     PROPERTIES LABELS "robinhood;contains;unit")
set_tests_properties(randomContainsRobinHoodHashingTestP_1254    PROPERTIES LABELS "robinhood;contains;unit")
set_tests_properties(randomContainsRobinHoodHashingTestP_9657    PROPERTIES LABELS "robinhood;contains;unit")
set_tests_properties(randomContainsRobinHoodHashingTestP_78666   PROPERTIES LABELS "robinhood;contains;unit")
set_tests_properties(randomContainsRobinHoodHashingTestP_665025  PROPERTIES LABELS "robinhood;contains;stress")
set_tests_properties(randomContainsRobinHoodHashingTestP_5762684 PROPERTIES LABELS "robinhood;contains;stress")


add_executable(randomContainsHopScotchHashingTest HopScotchHashingContainsTest.cpp)
target_include_directories(randomContainsHopScotchHashingTest PRIVATE
                ${CMAKE_SOURCE_DIR}/include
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

set_tests_properties(randomContainsHopScotchHashingTestP_29      PROPERTIES LABELS "hopscotch;contains;unit")
set_tests_properties(randomContainsHopScotchHashingTestP_179     PROPERTIES LABELS "hopscotch;contains;unit")
set_tests_properties(randomContainsHopScotchHashingTestP_1254    PROPERTIES LABELS "hopscotch;contains;unit")
set_tests_properties(randomContainsHopScotchHashingTestP_9657    PROPERTIES LABELS "hopscotch;contains;unit")
set_tests_properties(randomContainsHopScotchHashingTestP_78666   PROPERTIES LABELS "hopscotch;contains;unit")
set_tests_properties(randomContainsHopScotchHashingTestP_665025  PROPERTIES LABELS "hopscotch;contains;stress")
set_tests_properties(randomContainsHopScotchHashingTestP_5762684 PROPERTIES LABELS "hopscotch;contains;stress")


add_executable(randomContainsCuckooHashingTest CuckooHashingContainsTest.cpp)
target_include_directories(randomContainsCuckooHashingTest PRIVATE
                ${CMAKE_SOURCE_DIR}/include
                )

# Assuming your executable/library is named HashTableTest
target_link_libraries(randomContainsCuckooHashingTest 
    PRIVATE 
        absl::hash
)

add_test(NAME randomContainsCuckooHashingTestP_29      COMMAND randomContainsCuckooHashingTest -n 101       -l 0.7 -p 0.5 -s 42)
add_test(NAME randomContainsCuckooHashingTestP_179     COMMAND randomContainsCuckooHashingTest -n 1009      -l 0.7 -p 0.5 -s 42)
add_test(NAME randomContainsCuckooHashingTestP_1254    COMMAND randomContainsCuckooHashingTest -n 10007     -l 0.7 -p 0.5 -s 42)
add_test(NAME randomContainsCuckooHashingTestP_9657    COMMAND randomContainsCuckooHashingTest -n 100003    -l 0.7 -p 0.5 -s 42)
add_test(NAME randomContainsCuckooHashingTestP_78666   COMMAND randomContainsCuckooHashingTest -n 1000003   -l 0.7 -p 0.5 -s 42)
add_test(NAME randomContainsCuckooHashingTestP_665025  COMMAND randomContainsCuckooHashingTest -n 10000019  -l 0.7 -p 0.5 -s 42)
add_test(NAME randomContainsCuckooHashingTestP_5762684 COMMAND randomContainsCuckooHashingTest -n 100000007 -l 0.7 -p 0.5 -s 42)

set_tests_properties(randomContainsCuckooHashingTestP_29      PROPERTIES LABELS "cuckoo;contains;unit")
set_tests_properties(randomContainsCuckooHashingTestP_179     PROPERTIES LABELS "cuckoo;contains;unit")
set_tests_properties(randomContainsCuckooHashingTestP_1254    PROPERTIES LABELS "cuckoo;contains;unit")
set_tests_properties(randomContainsCuckooHashingTestP_9657    PROPERTIES LABELS "cuckoo;contains;unit")
set_tests_properties(randomContainsCuckooHashingTestP_78666   PROPERTIES LABELS "cuckoo;contains;unit")
set_tests_properties(randomContainsCuckooHashingTestP_665025  PROPERTIES LABELS "cuckoo;contains;stress")
set_tests_properties(randomContainsCuckooHashingTestP_5762684 PROPERTIES LABELS "cuckoo;contains;stress")