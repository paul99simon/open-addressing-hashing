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

add_test(NAME randomContainsDoubleHashingTestP_6       COMMAND randomContainsDoubleHashingTest 11        0.8 0.5)
add_test(NAME randomContainsDoubleHashingTestP_29      COMMAND randomContainsDoubleHashingTest 101       0.8 0.5) 
add_test(NAME randomContainsDoubleHashingTestP_179     COMMAND randomContainsDoubleHashingTest 1009      0.8 0.5)
add_test(NAME randomContainsDoubleHashingTestP_1254    COMMAND randomContainsDoubleHashingTest 10007     0.8 0.5)
add_test(NAME randomContainsDoubleHashingTestP_9657    COMMAND randomContainsDoubleHashingTest 100003    0.8 0.5)
add_test(NAME randomContainsDoubleHashingTestP_78666   COMMAND randomContainsDoubleHashingTest 1000003   0.8 0.5)
add_test(NAME randomContainsDoubleHashingTestP_665025  COMMAND randomContainsDoubleHashingTest 10000019  0.8 0.5)
add_test(NAME randomContainsDoubleHashingTestP_5762684 COMMAND randomContainsDoubleHashingTest 100000007 0.8 0.5)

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

add_test(NAME randomContainsRobinHoodHashingTestP_6       COMMAND randomContainsRobinHoodHashingTest 11        0.8 0.5)
add_test(NAME randomContainsRobinHoodHashingTestP_29      COMMAND randomContainsRobinHoodHashingTest 101       0.8 0.5) 
add_test(NAME randomContainsRobinHoodHashingTestP_179     COMMAND randomContainsRobinHoodHashingTest 1009      0.8 0.5)
add_test(NAME randomContainsRobinHoodHashingTestP_1254    COMMAND randomContainsRobinHoodHashingTest 10007     0.8 0.5)
add_test(NAME randomContainsRobinHoodHashingTestP_9657    COMMAND randomContainsRobinHoodHashingTest 100003    0.8 0.5)
add_test(NAME randomContainsRobinHoodHashingTestP_78666   COMMAND randomContainsRobinHoodHashingTest 1000003   0.8 0.5)
add_test(NAME randomContainsRobinHoodHashingTestP_665025  COMMAND randomContainsRobinHoodHashingTest 10000019  0.8 0.5)
add_test(NAME randomContainsRobinHoodHashingTestP_5762684 COMMAND randomContainsRobinHoodHashingTest 100000007 0.8 0.5)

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

add_test(NAME randomContainsHopScotchHashingTestP_6       COMMAND randomContainsHopScotchHashingTest 11        0.8 0.5)
add_test(NAME randomContainsHopScotchHashingTestP_29      COMMAND randomContainsHopScotchHashingTest 101       0.8 0.5) 
add_test(NAME randomContainsHopScotchHashingTestP_179     COMMAND randomContainsHopScotchHashingTest 1009      0.8 0.5)
add_test(NAME randomContainsHopScotchHashingTestP_1254    COMMAND randomContainsHopScotchHashingTest 10007     0.8 0.5)
add_test(NAME randomContainsHopScotchHashingTestP_9657    COMMAND randomContainsHopScotchHashingTest 100003    0.8 0.5)
add_test(NAME randomContainsHopScotchHashingTestP_78666   COMMAND randomContainsHopScotchHashingTest 1000003   0.8 0.5)
add_test(NAME randomContainsHopScotchHashingTestP_665025  COMMAND randomContainsHopScotchHashingTest 10000019  0.8 0.5)
add_test(NAME randomContainsHopScotchHashingTestP_5762684 COMMAND randomContainsHopScotchHashingTest 100000007 0.8 0.5)