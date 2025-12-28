add_executable(randomRemoveDoubleHashingTest DoubleHashingRemoveTest.cpp)

target_include_directories(randomRemoveDoubleHashingTest PRIVATE
                ${CMAKE_SOURCE_DIR}/src/hashing
                ${CMAKE_SOURCE_DIR}/src/hashing/Concepts
                ${CMAKE_SOURCE_DIR}/src/hashing/ResizePolicies
                ${CMAKE_SOURCE_DIR}/src/benchmark/generator
                ${CMAKE_SOURCE_DIR}/src/benchmark/analyzer
                ${CMAKE_SOURCE_DIR}/test/util
                )

# Assuming your executable/library is named HashTableTest
target_link_libraries(randomRemoveDoubleHashingTest 
    PRIVATE 
        absl::hash
)

add_test(NAME RandomRemoveDoubleHashingTestP_6       COMMAND randomRemoveDoubleHashingTest 11        0.8)
set_tests_properties(RandomRemoveDoubleHashingTestP_6 PROPERTIES LABELS math)
add_test(NAME RandomRemoveDoubleHashingTestP_29      COMMAND randomRemoveDoubleHashingTest 101       0.8)
add_test(NAME RandomRemoveDoubleHashingTestP_179     COMMAND randomRemoveDoubleHashingTest 1009      0.8)
add_test(NAME RandomRemoveDoubleHashingTestP_1254    COMMAND randomRemoveDoubleHashingTest 10007     0.8)
add_test(NAME RandomRemoveDoubleHashingTestP_9657    COMMAND randomRemoveDoubleHashingTest 100003    0.8)
add_test(NAME RandomRemoveDoubleHashingTestP_78666   COMMAND randomRemoveDoubleHashingTest 1000003   0.8)
add_test(NAME RandomRemoveDoubleHashingTestP_665025  COMMAND randomRemoveDoubleHashingTest 10000019  0.8)
add_test(NAME RandomRemoveDoubleHashingTestP_5762684 COMMAND randomRemoveDoubleHashingTest 100000007 0.8)

add_executable(randomRemoveRobinHoodHashingTest HopScotchHashingRemoveTest.cpp)

target_include_directories(randomRemoveRobinHoodHashingTest PRIVATE
                ${CMAKE_SOURCE_DIR}/src/hashing
                ${CMAKE_SOURCE_DIR}/src/hashing/Concepts
                ${CMAKE_SOURCE_DIR}/src/hashing/ResizePolicies
                ${CMAKE_SOURCE_DIR}/src/benchmark/generator
                ${CMAKE_SOURCE_DIR}/src/benchmark/analyzer
                ${CMAKE_SOURCE_DIR}/test/util
                )

# Assuming your executable/library is named HashTableTest
target_link_libraries(randomRemoveRobinHoodHashingTest 
    PRIVATE 
        absl::hash
)

add_test(NAME RandomRemoveRobinHoodHashingTestP_6       COMMAND randomRemoveRobinHoodHashingTest 11        0.8)
add_test(NAME RandomRemoveRobinHoodHashingTestP_29      COMMAND randomRemoveRobinHoodHashingTest 101       0.8)
add_test(NAME RandomRemoveRobinHoodHashingTestP_179     COMMAND randomRemoveRobinHoodHashingTest 1009      0.8)
add_test(NAME RandomRemoveRobinHoodHashingTestP_1254    COMMAND randomRemoveRobinHoodHashingTest 10007     0.8)
add_test(NAME RandomRemoveRobinHoodHashingTestP_9657    COMMAND randomRemoveRobinHoodHashingTest 100003    0.8)
add_test(NAME RandomRemoveRobinHoodHashingTestP_78666   COMMAND randomRemoveRobinHoodHashingTest 1000003   0.8)
add_test(NAME RandomRemoveRobinHoodHashingTestP_665025  COMMAND randomRemoveRobinHoodHashingTest 10000019  0.8)
add_test(NAME RandomRemoveRobinHoodHashingTestP_5762684 COMMAND randomRemoveRobinHoodHashingTest 100000007 0.8)

add_executable(randomRemoveHopScotchHashingTest RobinHoodHashingRemoveTest.cpp)

target_include_directories(randomRemoveHopScotchHashingTest PRIVATE
                ${CMAKE_SOURCE_DIR}/src/hashing
                ${CMAKE_SOURCE_DIR}/src/hashing/Concepts
                ${CMAKE_SOURCE_DIR}/src/hashing/ResizePolicies
                ${CMAKE_SOURCE_DIR}/src/benchmark/generator
                ${CMAKE_SOURCE_DIR}/src/benchmark/analyzer
                ${CMAKE_SOURCE_DIR}/test/util
                )

# Assuming your executable/library is named HashTableTest
target_link_libraries(randomRemoveHopScotchHashingTest 
    PRIVATE 
        absl::hash
)

add_test(NAME randomRemoveHopScotchHashingTestP_6       COMMAND randomRemoveHopScotchHashingTest 11        0.8)
add_test(NAME randomRemoveHopScotchHashingTestP_29      COMMAND randomRemoveHopScotchHashingTest 101       0.8)
add_test(NAME randomRemoveHopScotchHashingTestP_179     COMMAND randomRemoveHopScotchHashingTest 1009      0.8)
add_test(NAME randomRemoveHopScotchHashingTestP_1254    COMMAND randomRemoveHopScotchHashingTest 10007     0.8)
add_test(NAME randomRemoveHopScotchHashingTestP_9657    COMMAND randomRemoveHopScotchHashingTest 100003    0.8)
add_test(NAME randomRemoveHopScotchHashingTestP_78666   COMMAND randomRemoveHopScotchHashingTest 1000003   0.8)
add_test(NAME randomRemoveHopScotchHashingTestP_665025  COMMAND randomRemoveHopScotchHashingTest 10000019  0.8)
add_test(NAME randomRemoveHopScotchHashingTestP_5762684 COMMAND randomRemoveHopScotchHashingTest 100000007 0.8)