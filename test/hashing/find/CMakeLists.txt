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

add_test(NAME randomFindDoubleHashingTestP_6       COMMAND randomFindDoubleHashingTest 11        0.8 0.5)
add_test(NAME randomFindDoubleHashingTestP_29      COMMAND randomFindDoubleHashingTest 101       0.8 0.5) 
add_test(NAME randomFindDoubleHashingTestP_179     COMMAND randomFindDoubleHashingTest 1009      0.8 0.5)
add_test(NAME randomFindDoubleHashingTestP_1254    COMMAND randomFindDoubleHashingTest 10007     0.8 0.5)
add_test(NAME randomFindDoubleHashingTestP_9657    COMMAND randomFindDoubleHashingTest 100003    0.8 0.5)
add_test(NAME randomFindDoubleHashingTestP_78666   COMMAND randomFindDoubleHashingTest 1000003   0.8 0.5)
add_test(NAME randomFindDoubleHashingTestP_665025  COMMAND randomFindDoubleHashingTest 10000019  0.8 0.5)
add_test(NAME randomFindDoubleHashingTestP_5762684 COMMAND randomFindDoubleHashingTest 100000007 0.8 0.5)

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

add_test(NAME randomFindRobinHoodHashingTestP_6       COMMAND randomFindRobinHoodHashingTest 11        0.8 0.5)
add_test(NAME randomFindRobinHoodHashingTestP_29      COMMAND randomFindRobinHoodHashingTest 101       0.8 0.5) 
add_test(NAME randomFindRobinHoodHashingTestP_179     COMMAND randomFindRobinHoodHashingTest 1009      0.8 0.5)
add_test(NAME randomFindRobinHoodHashingTestP_1254    COMMAND randomFindRobinHoodHashingTest 10007     0.8 0.5)
add_test(NAME randomFindRobinHoodHashingTestP_9657    COMMAND randomFindRobinHoodHashingTest 100003    0.8 0.5)
add_test(NAME randomFindRobinHoodHashingTestP_78666   COMMAND randomFindRobinHoodHashingTest 1000003   0.8 0.5)
add_test(NAME randomFindRobinHoodHashingTestP_665025  COMMAND randomFindRobinHoodHashingTest 10000019  0.8 0.5)
add_test(NAME randomFindRobinHoodHashingTestP_5762684 COMMAND randomFindRobinHoodHashingTest 100000007 0.8 0.5)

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

add_test(NAME randomFindHopScotchHashingTestP_6       COMMAND randomFindHopScotchHashingTest 11        0.8 0.5)
add_test(NAME randomFindHopScotchHashingTestP_29      COMMAND randomFindHopScotchHashingTest 101       0.8 0.5) 
add_test(NAME randomFindHopScotchHashingTestP_179     COMMAND randomFindHopScotchHashingTest 1009      0.8 0.5)
add_test(NAME randomFindHopScotchHashingTestP_1254    COMMAND randomFindHopScotchHashingTest 10007     0.8 0.5)
add_test(NAME randomFindHopScotchHashingTestP_9657    COMMAND randomFindHopScotchHashingTest 100003    0.8 0.5)
add_test(NAME randomFindHopScotchHashingTestP_78666   COMMAND randomFindHopScotchHashingTest 1000003   0.8 0.5)
add_test(NAME randomFindHopScotchHashingTestP_665025  COMMAND randomFindHopScotchHashingTest 10000019  0.8 0.5)
add_test(NAME randomFindHopScotchHashingTestP_5762684 COMMAND randomFindHopScotchHashingTest 100000007 0.8 0.5)