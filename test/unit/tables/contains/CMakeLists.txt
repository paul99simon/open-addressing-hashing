add_executable(linearHashingContainsUnitTest LinearHashingContainsUnitTest.cpp)

target_include_directories(linearHashingContainsUnitTest PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
    ${boost_multiprecision_SOURCE_DIR}/include
)

target_link_libraries(linearHashingContainsUnitTest
    PRIVATE
        absl::hash
)

target_compile_definitions(linearHashingContainsUnitTest PRIVATE BOOST_MP_STANDALONE)

add_test(NAME linearHashingContainsUnitTestP_29      COMMAND linearHashingContainsUnitTest -n 101       -l 0.7 -p 0.5 -s 42)
add_test(NAME linearHashingContainsUnitTestP_179     COMMAND linearHashingContainsUnitTest -n 1009      -l 0.7 -p 0.5 -s 42)
add_test(NAME linearHashingContainsUnitTestP_1254    COMMAND linearHashingContainsUnitTest -n 10007     -l 0.7 -p 0.5 -s 42)
add_test(NAME linearHashingContainsUnitTestP_9657    COMMAND linearHashingContainsUnitTest -n 100003    -l 0.7 -p 0.5 -s 42)
add_test(NAME linearHashingContainsUnitTestP_78666   COMMAND linearHashingContainsUnitTest -n 1000003   -l 0.7 -p 0.5 -s 42)
add_test(NAME linearHashingContainsUnitTestP_665025  COMMAND linearHashingContainsUnitTest -n 10000019  -l 0.7 -p 0.5 -s 42)
add_test(NAME linearHashingContainsUnitTestP_5762684 COMMAND linearHashingContainsUnitTest -n 100000007 -l 0.7 -p 0.5 -s 42)

set_tests_properties(linearHashingContainsUnitTestP_29      PROPERTIES LABELS "linear;contains;unit;small")
set_tests_properties(linearHashingContainsUnitTestP_179     PROPERTIES LABELS "linear;contains;unit;small")
set_tests_properties(linearHashingContainsUnitTestP_1254    PROPERTIES LABELS "linear;contains;unit;small")
set_tests_properties(linearHashingContainsUnitTestP_9657    PROPERTIES LABELS "linear;contains;unit;small")
set_tests_properties(linearHashingContainsUnitTestP_78666   PROPERTIES LABELS "linear;contains;unit;small")
set_tests_properties(linearHashingContainsUnitTestP_665025  PROPERTIES LABELS "linear;contains;unit;stress")
set_tests_properties(linearHashingContainsUnitTestP_5762684 PROPERTIES LABELS "linear;contains;unit;stress")


add_executable(quadraticHashingContainsUnitTest QuadraticHashingContainsUnitTest.cpp)

target_include_directories(quadraticHashingContainsUnitTest PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
    ${boost_multiprecision_SOURCE_DIR}/include
)

target_link_libraries(quadraticHashingContainsUnitTest
    PRIVATE
        absl::hash
)

target_compile_definitions(quadraticHashingContainsUnitTest PRIVATE BOOST_MP_STANDALONE)

add_test(NAME quadraticHashingContainsUnitTestP_29      COMMAND quadraticHashingContainsUnitTest -n 101       -l 0.7 -p 0.5 -s 42)
add_test(NAME quadraticHashingContainsUnitTestP_179     COMMAND quadraticHashingContainsUnitTest -n 1009      -l 0.7 -p 0.5 -s 42)
add_test(NAME quadraticHashingContainsUnitTestP_1254    COMMAND quadraticHashingContainsUnitTest -n 10007     -l 0.7 -p 0.5 -s 42)
add_test(NAME quadraticHashingContainsUnitTestP_9657    COMMAND quadraticHashingContainsUnitTest -n 100003    -l 0.7 -p 0.5 -s 42)
add_test(NAME quadraticHashingContainsUnitTestP_78666   COMMAND quadraticHashingContainsUnitTest -n 1000003   -l 0.7 -p 0.5 -s 42)
add_test(NAME quadraticHashingContainsUnitTestP_665025  COMMAND quadraticHashingContainsUnitTest -n 10000019  -l 0.7 -p 0.5 -s 42)
add_test(NAME quadraticHashingContainsUnitTestP_5762684 COMMAND quadraticHashingContainsUnitTest -n 100000007 -l 0.7 -p 0.5 -s 42)

set_tests_properties(quadraticHashingContainsUnitTestP_29      PROPERTIES LABELS "quadratic;contains;unit;small")
set_tests_properties(quadraticHashingContainsUnitTestP_179     PROPERTIES LABELS "quadratic;contains;unit;small")
set_tests_properties(quadraticHashingContainsUnitTestP_1254    PROPERTIES LABELS "quadratic;contains;unit;small")
set_tests_properties(quadraticHashingContainsUnitTestP_9657    PROPERTIES LABELS "quadratic;contains;unit;small")
set_tests_properties(quadraticHashingContainsUnitTestP_78666   PROPERTIES LABELS "quadratic;contains;unit;small")
set_tests_properties(quadraticHashingContainsUnitTestP_665025  PROPERTIES LABELS "quadratic;contains;unit;stress")
set_tests_properties(quadraticHashingContainsUnitTestP_5762684 PROPERTIES LABELS "quadratic;contains;unit;stress")


add_executable(doubleHashingContainsUnitTest DoubleHashingContainsUnitTest.cpp)
target_include_directories(doubleHashingContainsUnitTest PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
    ${boost_multiprecision_SOURCE_DIR}/include
)

# Assuming your executable/library is named HashTableTest
target_link_libraries(doubleHashingContainsUnitTest PRIVATE 
        absl::hash
)

target_compile_definitions(doubleHashingContainsUnitTest PRIVATE BOOST_MP_STANDALONE)

add_test(NAME doubleHashingContainsUnitTestP_29      COMMAND doubleHashingContainsUnitTest -n 101       -l 0.7 -p 0.5 -s 42) 
add_test(NAME doubleHashingContainsUnitTestP_179     COMMAND doubleHashingContainsUnitTest -n 1009      -l 0.7 -p 0.5 -s 42)
add_test(NAME doubleHashingContainsUnitTestP_1254    COMMAND doubleHashingContainsUnitTest -n 10007     -l 0.7 -p 0.5 -s 42)
add_test(NAME doubleHashingContainsUnitTestP_9657    COMMAND doubleHashingContainsUnitTest -n 100003    -l 0.7 -p 0.5 -s 42)
add_test(NAME doubleHashingContainsUnitTestP_78666   COMMAND doubleHashingContainsUnitTest -n 1000003   -l 0.7 -p 0.5 -s 42)
add_test(NAME doubleHashingContainsUnitTestP_665025  COMMAND doubleHashingContainsUnitTest -n 10000019  -l 0.7 -p 0.5 -s 42)
add_test(NAME doubleHashingContainsUnitTestP_5762684 COMMAND doubleHashingContainsUnitTest -n 100000007 -l 0.7 -p 0.5 -s 42)

set_tests_properties(doubleHashingContainsUnitTestP_29      PROPERTIES LABELS "double;contains;unit;small")
set_tests_properties(doubleHashingContainsUnitTestP_179     PROPERTIES LABELS "double;contains;unit;small")
set_tests_properties(doubleHashingContainsUnitTestP_1254    PROPERTIES LABELS "double;contains;unit;small")
set_tests_properties(doubleHashingContainsUnitTestP_9657    PROPERTIES LABELS "double;contains;unit;small")
set_tests_properties(doubleHashingContainsUnitTestP_78666   PROPERTIES LABELS "double;contains;unit;small")
set_tests_properties(doubleHashingContainsUnitTestP_665025  PROPERTIES LABELS "double;contains;unit;stress")
set_tests_properties(doubleHashingContainsUnitTestP_5762684 PROPERTIES LABELS "double;contains;unit;stress")


add_executable(robinHoodHashingContainsUnitTest RobinHoodHashingContainsUnitTest.cpp)
target_include_directories(robinHoodHashingContainsUnitTest PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
    ${boost_multiprecision_SOURCE_DIR}/include
)

# Assuming your executable/library is named HashTableTest
target_link_libraries(robinHoodHashingContainsUnitTest 
    PRIVATE 
        absl::hash
)

target_compile_definitions(robinHoodHashingContainsUnitTest PRIVATE BOOST_MP_STANDALONE)

add_test(NAME robinHoodHashingContainsUnitTestP_29      COMMAND robinHoodHashingContainsUnitTest -n 101       -l 0.7 -p 0.5 -s 42) 
add_test(NAME robinHoodHashingContainsUnitTestP_179     COMMAND robinHoodHashingContainsUnitTest -n 1009      -l 0.7 -p 0.5 -s 42)
add_test(NAME robinHoodHashingContainsUnitTestP_1254    COMMAND robinHoodHashingContainsUnitTest -n 10007     -l 0.7 -p 0.5 -s 42)
add_test(NAME robinHoodHashingContainsUnitTestP_9657    COMMAND robinHoodHashingContainsUnitTest -n 100003    -l 0.7 -p 0.5 -s 42)
add_test(NAME robinHoodHashingContainsUnitTestP_78666   COMMAND robinHoodHashingContainsUnitTest -n 1000003   -l 0.7 -p 0.5 -s 42)
add_test(NAME robinHoodHashingContainsUnitTestP_665025  COMMAND robinHoodHashingContainsUnitTest -n 10000019  -l 0.7 -p 0.5 -s 42)
add_test(NAME robinHoodHashingContainsUnitTestP_5762684 COMMAND robinHoodHashingContainsUnitTest -n 100000007 -l 0.7 -p 0.5 -s 42)

set_tests_properties(robinHoodHashingContainsUnitTestP_29      PROPERTIES LABELS "robinhood;contains;unit;small")
set_tests_properties(robinHoodHashingContainsUnitTestP_179     PROPERTIES LABELS "robinhood;contains;unit;small")
set_tests_properties(robinHoodHashingContainsUnitTestP_1254    PROPERTIES LABELS "robinhood;contains;unit;small")
set_tests_properties(robinHoodHashingContainsUnitTestP_9657    PROPERTIES LABELS "robinhood;contains;unit;small")
set_tests_properties(robinHoodHashingContainsUnitTestP_78666   PROPERTIES LABELS "robinhood;contains;unit;small")
set_tests_properties(robinHoodHashingContainsUnitTestP_665025  PROPERTIES LABELS "robinhood;contains;unit;stress")
set_tests_properties(robinHoodHashingContainsUnitTestP_5762684 PROPERTIES LABELS "robinhood;contains;unit;stress")


add_executable(hopScotchHashingContainsUnitTest HopScotchHashingContainsUnitTest.cpp)
target_include_directories(hopScotchHashingContainsUnitTest PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
    ${boost_multiprecision_SOURCE_DIR}/include
)

# Assuming your executable/library is named HashTableTest
target_link_libraries(hopScotchHashingContainsUnitTest 
    PRIVATE 
        absl::hash
)

target_compile_definitions(hopScotchHashingContainsUnitTest PRIVATE BOOST_MP_STANDALONE)

add_test(NAME hopScotchHashingContainsUnitTestP_29      COMMAND hopScotchHashingContainsUnitTest -n 101       -l 0.7 -p 0.5 -s 42)
add_test(NAME hopScotchHashingContainsUnitTestP_179     COMMAND hopScotchHashingContainsUnitTest -n 1009      -l 0.7 -p 0.5 -s 42)
add_test(NAME hopScotchHashingContainsUnitTestP_1254    COMMAND hopScotchHashingContainsUnitTest -n 10007     -l 0.7 -p 0.5 -s 42)
add_test(NAME hopScotchHashingContainsUnitTestP_9657    COMMAND hopScotchHashingContainsUnitTest -n 100003    -l 0.7 -p 0.5 -s 42)
add_test(NAME hopScotchHashingContainsUnitTestP_78666   COMMAND hopScotchHashingContainsUnitTest -n 1000003   -l 0.7 -p 0.5 -s 42)
add_test(NAME hopScotchHashingContainsUnitTestP_665025  COMMAND hopScotchHashingContainsUnitTest -n 10000019  -l 0.7 -p 0.5 -s 42)
add_test(NAME hopScotchHashingContainsUnitTestP_5762684 COMMAND hopScotchHashingContainsUnitTest -n 100000007 -l 0.7 -p 0.5 -s 42)

set_tests_properties(hopScotchHashingContainsUnitTestP_29      PROPERTIES LABELS "hopscotch;contains;unit;small")
set_tests_properties(hopScotchHashingContainsUnitTestP_179     PROPERTIES LABELS "hopscotch;contains;unit;small")
set_tests_properties(hopScotchHashingContainsUnitTestP_1254    PROPERTIES LABELS "hopscotch;contains;unit;small")
set_tests_properties(hopScotchHashingContainsUnitTestP_9657    PROPERTIES LABELS "hopscotch;contains;unit;small")
set_tests_properties(hopScotchHashingContainsUnitTestP_78666   PROPERTIES LABELS "hopscotch;contains;unit;small")
set_tests_properties(hopScotchHashingContainsUnitTestP_665025  PROPERTIES LABELS "hopscotch;contains;unit;stress")
set_tests_properties(hopScotchHashingContainsUnitTestP_5762684 PROPERTIES LABELS "hopscotch;contains;unit;stress")


add_executable(cuckooHashingContainsUnitTest CuckooHashingContainsUnitTest.cpp)
target_include_directories(cuckooHashingContainsUnitTest PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
    ${boost_multiprecision_SOURCE_DIR}/include
)

# Assuming your executable/library is named HashTableTest
target_link_libraries(cuckooHashingContainsUnitTest 
    PRIVATE 
        absl::hash
)

target_compile_definitions(cuckooHashingContainsUnitTest PRIVATE BOOST_MP_STANDALONE)

add_test(NAME cuckooHashingContainsUnitTestP_29      COMMAND cuckooHashingContainsUnitTest -n 101       -l 0.7 -p 0.5 -s 42)
add_test(NAME cuckooHashingContainsUnitTestP_179     COMMAND cuckooHashingContainsUnitTest -n 1009      -l 0.7 -p 0.5 -s 42)
add_test(NAME cuckooHashingContainsUnitTestP_1254    COMMAND cuckooHashingContainsUnitTest -n 10007     -l 0.7 -p 0.5 -s 42)
add_test(NAME cuckooHashingContainsUnitTestP_9657    COMMAND cuckooHashingContainsUnitTest -n 100003    -l 0.7 -p 0.5 -s 42)
add_test(NAME cuckooHashingContainsUnitTestP_78666   COMMAND cuckooHashingContainsUnitTest -n 1000003   -l 0.7 -p 0.5 -s 42)
add_test(NAME cuckooHashingContainsUnitTestP_665025  COMMAND cuckooHashingContainsUnitTest -n 10000019  -l 0.7 -p 0.5 -s 42)
add_test(NAME cuckooHashingContainsUnitTestP_5762684 COMMAND cuckooHashingContainsUnitTest -n 100000007 -l 0.7 -p 0.5 -s 42)

set_tests_properties(cuckooHashingContainsUnitTestP_29      PROPERTIES LABELS "cuckoo;contains;unit;small")
set_tests_properties(cuckooHashingContainsUnitTestP_179     PROPERTIES LABELS "cuckoo;contains;unit;small")
set_tests_properties(cuckooHashingContainsUnitTestP_1254    PROPERTIES LABELS "cuckoo;contains;unit;small")
set_tests_properties(cuckooHashingContainsUnitTestP_9657    PROPERTIES LABELS "cuckoo;contains;unit;small")
set_tests_properties(cuckooHashingContainsUnitTestP_78666   PROPERTIES LABELS "cuckoo;contains;unit;small")
set_tests_properties(cuckooHashingContainsUnitTestP_665025  PROPERTIES LABELS "cuckoo;contains;unit;stress")
set_tests_properties(cuckooHashingContainsUnitTestP_5762684 PROPERTIES LABELS "cuckoo;contains;unit;stress")

add_executable(elasticHashingContainsUnitTest ElasticHashingContainsUnitTest.cpp)
target_include_directories(elasticHashingContainsUnitTest PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
    ${boost_multiprecision_SOURCE_DIR}/include
)

# Assuming your executable/library is named HashTableTest
target_link_libraries(elasticHashingContainsUnitTest 
    PRIVATE 
        absl::hash
)

target_compile_definitions(elasticHashingContainsUnitTest PRIVATE BOOST_MP_STANDALONE)

add_test(NAME elasticHashingContainsUnitTestP_29      COMMAND elasticHashingContainsUnitTest -n 101       -l 0.7 -p 0.5 -s 42)
add_test(NAME elasticHashingContainsUnitTestP_179     COMMAND elasticHashingContainsUnitTest -n 1009      -l 0.7 -p 0.5 -s 42)
add_test(NAME elasticHashingContainsUnitTestP_1254    COMMAND elasticHashingContainsUnitTest -n 10007     -l 0.7 -p 0.5 -s 42)
add_test(NAME elasticHashingContainsUnitTestP_9657    COMMAND elasticHashingContainsUnitTest -n 100003    -l 0.7 -p 0.5 -s 42)
add_test(NAME elasticHashingContainsUnitTestP_78666   COMMAND elasticHashingContainsUnitTest -n 1000003   -l 0.7 -p 0.5 -s 42)
add_test(NAME elasticHashingContainsUnitTestP_665025  COMMAND elasticHashingContainsUnitTest -n 10000019  -l 0.7 -p 0.5 -s 42)
add_test(NAME elasticHashingContainsUnitTestP_5762684 COMMAND elasticHashingContainsUnitTest -n 100000007 -l 0.7 -p 0.5 -s 42)

set_tests_properties(elasticHashingContainsUnitTestP_29      PROPERTIES LABELS "elastic;contains;unit;small")
set_tests_properties(elasticHashingContainsUnitTestP_179     PROPERTIES LABELS "elastic;contains;unit;small")
set_tests_properties(elasticHashingContainsUnitTestP_1254    PROPERTIES LABELS "elastic;contains;unit;small")
set_tests_properties(elasticHashingContainsUnitTestP_9657    PROPERTIES LABELS "elastic;contains;unit;small")
set_tests_properties(elasticHashingContainsUnitTestP_78666   PROPERTIES LABELS "elastic;contains;unit;small")
set_tests_properties(elasticHashingContainsUnitTestP_665025  PROPERTIES LABELS "elastic;contains;unit;stress")
set_tests_properties(elasticHashingContainsUnitTestP_5762684 PROPERTIES LABELS "elastic;contains;unit;stress")

add_executable(uniformHashingContainsUnitTest UniformHashingContainsUnitTest.cpp)

target_include_directories(uniformHashingContainsUnitTest PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
    ${boost_multiprecision_SOURCE_DIR}/include
)

target_link_libraries(uniformHashingContainsUnitTest
    PRIVATE
        absl::hash
)

target_compile_definitions(uniformHashingContainsUnitTest PRIVATE BOOST_MP_STANDALONE)

add_test(NAME uniformHashingContainsUnitTestP_29      COMMAND uniformHashingContainsUnitTest -n 101       -l 0.7 -p 0.5 -s 42)
add_test(NAME uniformHashingContainsUnitTestP_179     COMMAND uniformHashingContainsUnitTest -n 1009      -l 0.7 -p 0.5 -s 42)
add_test(NAME uniformHashingContainsUnitTestP_1254    COMMAND uniformHashingContainsUnitTest -n 10007     -l 0.7 -p 0.5 -s 42)
add_test(NAME uniformHashingContainsUnitTestP_9657    COMMAND uniformHashingContainsUnitTest -n 100003    -l 0.7 -p 0.5 -s 42)
add_test(NAME uniformHashingContainsUnitTestP_78666   COMMAND uniformHashingContainsUnitTest -n 1000003   -l 0.7 -p 0.5 -s 42)
add_test(NAME uniformHashingContainsUnitTestP_665025  COMMAND uniformHashingContainsUnitTest -n 10000019  -l 0.7 -p 0.5 -s 42)
add_test(NAME uniformHashingContainsUnitTestP_5762684 COMMAND uniformHashingContainsUnitTest -n 100000007 -l 0.7 -p 0.5 -s 42)

set_tests_properties(uniformHashingContainsUnitTestP_29      PROPERTIES LABELS "uniform;contains;unit;small")
set_tests_properties(uniformHashingContainsUnitTestP_179     PROPERTIES LABELS "uniform;contains;unit;small")
set_tests_properties(uniformHashingContainsUnitTestP_1254    PROPERTIES LABELS "uniform;contains;unit;small")
set_tests_properties(uniformHashingContainsUnitTestP_9657    PROPERTIES LABELS "uniform;contains;unit;small")
set_tests_properties(uniformHashingContainsUnitTestP_78666   PROPERTIES LABELS "uniform;contains;unit;small")
set_tests_properties(uniformHashingContainsUnitTestP_665025  PROPERTIES LABELS "uniform;contains;unit;stress")
set_tests_properties(uniformHashingContainsUnitTestP_5762684 PROPERTIES LABELS "uniform;contains;unit;stress")