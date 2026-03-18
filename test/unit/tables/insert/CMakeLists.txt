add_executable(linearHashingInsertUnitTest LinearHashingInsertUnitTest.cpp)

target_include_directories(linearHashingInsertUnitTest PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
    ${boost_multiprecision_SOURCE_DIR}/include
)

target_link_libraries(linearHashingInsertUnitTest
    PRIVATE
        absl::hash
)

target_compile_definitions(linearHashingInsertUnitTest PRIVATE BOOST_MP_STANDALONE)

add_test(NAME linearHashingInsertUnitTestP_29      COMMAND linearHashingInsertUnitTest -n 101       -l 0.7 -s 42)
add_test(NAME linearHashingInsertUnitTestP_179     COMMAND linearHashingInsertUnitTest -n 1009      -l 0.7 -s 42)
add_test(NAME linearHashingInsertUnitTestP_1254    COMMAND linearHashingInsertUnitTest -n 10007     -l 0.7 -s 42)
add_test(NAME linearHashingInsertUnitTestP_9657    COMMAND linearHashingInsertUnitTest -n 100003    -l 0.7 -s 42)
add_test(NAME linearHashingInsertUnitTestP_78666   COMMAND linearHashingInsertUnitTest -n 1000003   -l 0.7 -s 42)
add_test(NAME linearHashingInsertUnitTestP_665025  COMMAND linearHashingInsertUnitTest -n 10000019  -l 0.7 -s 42)
add_test(NAME linearHashingInsertUnitTestP_5762684 COMMAND linearHashingInsertUnitTest -n 100000007 -l 0.7 -s 42)

set_tests_properties(linearHashingInsertUnitTestP_29      PROPERTIES LABELS "linear;insert;unit;small")
set_tests_properties(linearHashingInsertUnitTestP_179     PROPERTIES LABELS "linear;insert;unit;small")
set_tests_properties(linearHashingInsertUnitTestP_1254    PROPERTIES LABELS "linear;insert;unit;small")
set_tests_properties(linearHashingInsertUnitTestP_9657    PROPERTIES LABELS "linear;insert;unit;small")
set_tests_properties(linearHashingInsertUnitTestP_78666   PROPERTIES LABELS "linear;insert;unit;small")
set_tests_properties(linearHashingInsertUnitTestP_665025  PROPERTIES LABELS "linear;insert;unit;stress")
set_tests_properties(linearHashingInsertUnitTestP_5762684 PROPERTIES LABELS "linear;insert;unit;stress")


add_executable(quadraticHashingInsertUnitTest QuadraticHashingInsertUnitTest.cpp)

target_include_directories(quadraticHashingInsertUnitTest PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
    ${boost_multiprecision_SOURCE_DIR}/include
)

target_link_libraries(quadraticHashingInsertUnitTest
    PRIVATE
        absl::hash
)

target_compile_definitions(quadraticHashingInsertUnitTest PRIVATE BOOST_MP_STANDALONE)

add_test(NAME quadraticHashingInsertUnitTestP_29      COMMAND quadraticHashingInsertUnitTest -n 101       -l 0.7 -s 42)
add_test(NAME quadraticHashingInsertUnitTestP_179     COMMAND quadraticHashingInsertUnitTest -n 1009      -l 0.7 -s 42)
add_test(NAME quadraticHashingInsertUnitTestP_1254    COMMAND quadraticHashingInsertUnitTest -n 10007     -l 0.7 -s 42)
add_test(NAME quadraticHashingInsertUnitTestP_9657    COMMAND quadraticHashingInsertUnitTest -n 100003    -l 0.7 -s 42)
add_test(NAME quadraticHashingInsertUnitTestP_78666   COMMAND quadraticHashingInsertUnitTest -n 1000003   -l 0.7 -s 42)
add_test(NAME quadraticHashingInsertUnitTestP_665025  COMMAND quadraticHashingInsertUnitTest -n 10000019  -l 0.7 -s 42)
add_test(NAME quadraticHashingInsertUnitTestP_5762684 COMMAND quadraticHashingInsertUnitTest -n 100000007 -l 0.7 -s 42)

set_tests_properties(quadraticHashingInsertUnitTestP_29      PROPERTIES LABELS "quadratic;insert;unit;small")
set_tests_properties(quadraticHashingInsertUnitTestP_179     PROPERTIES LABELS "quadratic;insert;unit;small")
set_tests_properties(quadraticHashingInsertUnitTestP_1254    PROPERTIES LABELS "quadratic;insert;unit;small")
set_tests_properties(quadraticHashingInsertUnitTestP_9657    PROPERTIES LABELS "quadratic;insert;unit;small")
set_tests_properties(quadraticHashingInsertUnitTestP_78666   PROPERTIES LABELS "quadratic;insert;unit;small")
set_tests_properties(quadraticHashingInsertUnitTestP_665025  PROPERTIES LABELS "quadratic;insert;unit;stress")
set_tests_properties(quadraticHashingInsertUnitTestP_5762684 PROPERTIES LABELS "quadratic;insert;unit;stress")


add_executable(doubleHashingInsertUnitTest DoubleHashingInsertUnitTest.cpp)

target_include_directories(doubleHashingInsertUnitTest PRIVATE
                ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
${boost_multiprecision_SOURCE_DIR}/include
                )

# Assuming your executable/library is named HashTableTest
target_link_libraries(doubleHashingInsertUnitTest 
    PRIVATE 
        absl::hash
)

target_compile_definitions(doubleHashingInsertUnitTest PRIVATE BOOST_MP_STANDALONE)

add_test(NAME doubleHashingInsertUnitTestP_29      COMMAND doubleHashingInsertUnitTest -n 101       -l 0.7 -s 42)
add_test(NAME doubleHashingInsertUnitTestP_179     COMMAND doubleHashingInsertUnitTest -n 1009      -l 0.7 -s 42)
add_test(NAME doubleHashingInsertUnitTestP_1254    COMMAND doubleHashingInsertUnitTest -n 10007     -l 0.7 -s 42)
add_test(NAME doubleHashingInsertUnitTestP_9657    COMMAND doubleHashingInsertUnitTest -n 100003    -l 0.7 -s 42)
add_test(NAME doubleHashingInsertUnitTestP_78666   COMMAND doubleHashingInsertUnitTest -n 1000003   -l 0.7 -s 42)
add_test(NAME doubleHashingInsertUnitTestP_665025  COMMAND doubleHashingInsertUnitTest -n 10000019  -l 0.7 -s 42)
add_test(NAME doubleHashingInsertUnitTestP_5762684 COMMAND doubleHashingInsertUnitTest -n 100000007 -l 0.7 -s 42)

set_tests_properties(doubleHashingInsertUnitTestP_29      PROPERTIES LABELS "double;insert;unit;small")
set_tests_properties(doubleHashingInsertUnitTestP_179     PROPERTIES LABELS "double;insert;unit;small")
set_tests_properties(doubleHashingInsertUnitTestP_1254    PROPERTIES LABELS "double;insert;unit;small")
set_tests_properties(doubleHashingInsertUnitTestP_9657    PROPERTIES LABELS "double;insert;unit;small")
set_tests_properties(doubleHashingInsertUnitTestP_78666   PROPERTIES LABELS "double;insert;unit;small")
set_tests_properties(doubleHashingInsertUnitTestP_665025  PROPERTIES LABELS "double;insert;unit;stress")
set_tests_properties(doubleHashingInsertUnitTestP_5762684 PROPERTIES LABELS "double;insert;unit;stress")


add_executable(robinHoodHashingInsertUnitTest RobinHoodHashingInsertUnitTest.cpp)

target_include_directories(robinHoodHashingInsertUnitTest PRIVATE
                ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
${boost_multiprecision_SOURCE_DIR}/include
                )

# Assuming your executable/library is named HashTableTest
target_link_libraries(robinHoodHashingInsertUnitTest 
    PRIVATE 
        absl::hash
)

target_compile_definitions(robinHoodHashingInsertUnitTest PRIVATE BOOST_MP_STANDALONE)

add_test(NAME robinHoodHashingInsertUnitTestP_29      COMMAND robinHoodHashingInsertUnitTest -n 101       -l 0.7 -s 42)
add_test(NAME robinHoodHashingInsertUnitTestP_179     COMMAND robinHoodHashingInsertUnitTest -n 1009      -l 0.7 -s 42)
add_test(NAME robinHoodHashingInsertUnitTestP_1254    COMMAND robinHoodHashingInsertUnitTest -n 10007     -l 0.7 -s 42)
add_test(NAME robinHoodHashingInsertUnitTestP_9657    COMMAND robinHoodHashingInsertUnitTest -n 100003    -l 0.7 -s 42)
add_test(NAME robinHoodHashingInsertUnitTestP_78666   COMMAND robinHoodHashingInsertUnitTest -n 1000003   -l 0.7 -s 42)
add_test(NAME robinHoodHashingInsertUnitTestP_665025  COMMAND robinHoodHashingInsertUnitTest -n 10000019  -l 0.7 -s 42)
add_test(NAME robinHoodHashingInsertUnitTestP_5762684 COMMAND robinHoodHashingInsertUnitTest -n 100000007 -l 0.7 -s 42)

set_tests_properties(robinHoodHashingInsertUnitTestP_29      PROPERTIES LABELS "robinhood;insert;unit;small")
set_tests_properties(robinHoodHashingInsertUnitTestP_179     PROPERTIES LABELS "robinhood;insert;unit;small")
set_tests_properties(robinHoodHashingInsertUnitTestP_1254    PROPERTIES LABELS "robinhood;insert;unit;small")
set_tests_properties(robinHoodHashingInsertUnitTestP_9657    PROPERTIES LABELS "robinhood;insert;unit;small")
set_tests_properties(robinHoodHashingInsertUnitTestP_78666   PROPERTIES LABELS "robinhood;insert;unit;small")
set_tests_properties(robinHoodHashingInsertUnitTestP_665025  PROPERTIES LABELS "robinhood;insert;unit;stress")
set_tests_properties(robinHoodHashingInsertUnitTestP_5762684 PROPERTIES LABELS "robinhood;insert;unit;stress")


add_executable(hopScotchHashingInsertUnitTest HopScotchHashingInsertUnitTest.cpp)

target_include_directories(hopScotchHashingInsertUnitTest PRIVATE
                ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
${boost_multiprecision_SOURCE_DIR}/include
                )

# Assuming your executable/library is named HashTableTest
target_link_libraries(hopScotchHashingInsertUnitTest 
    PRIVATE 
        absl::hash
)

target_compile_definitions(hopScotchHashingInsertUnitTest PRIVATE BOOST_MP_STANDALONE)

add_test(NAME hopScotchHashingInsertUnitTestP_29      COMMAND hopScotchHashingInsertUnitTest -n 101       -l 0.7 -s 42)
add_test(NAME hopScotchHashingInsertUnitTestP_179     COMMAND hopScotchHashingInsertUnitTest -n 1009      -l 0.7 -s 42)
add_test(NAME hopScotchHashingInsertUnitTestP_1254    COMMAND hopScotchHashingInsertUnitTest -n 10007     -l 0.7 -s 42)
add_test(NAME hopScotchHashingInsertUnitTestP_9657    COMMAND hopScotchHashingInsertUnitTest -n 100003    -l 0.7 -s 42)
add_test(NAME hopScotchHashingInsertUnitTestP_78666   COMMAND hopScotchHashingInsertUnitTest -n 1000003   -l 0.7 -s 42)
add_test(NAME hopScotchHashingInsertUnitTestP_665025  COMMAND hopScotchHashingInsertUnitTest -n 10000019  -l 0.7 -s 42)
add_test(NAME hopScotchHashingInsertUnitTestP_5762684 COMMAND hopScotchHashingInsertUnitTest -n 100000007 -l 0.7 -s 42)

set_tests_properties(hopScotchHashingInsertUnitTestP_29      PROPERTIES LABELS "hopscotch;insert;unit;small")
set_tests_properties(hopScotchHashingInsertUnitTestP_179     PROPERTIES LABELS "hopscotch;insert;unit;small")
set_tests_properties(hopScotchHashingInsertUnitTestP_1254    PROPERTIES LABELS "hopscotch;insert;unit;small")
set_tests_properties(hopScotchHashingInsertUnitTestP_9657    PROPERTIES LABELS "hopscotch;insert;unit;small")
set_tests_properties(hopScotchHashingInsertUnitTestP_78666   PROPERTIES LABELS "hopscotch;insert;unit;small")
set_tests_properties(hopScotchHashingInsertUnitTestP_665025  PROPERTIES LABELS "hopscotch;insert;unit;stress")
set_tests_properties(hopScotchHashingInsertUnitTestP_5762684 PROPERTIES LABELS "hopscotch;insert;unit;stress")


add_executable(cuckooHashingInsertUnitTest CuckooHashingInsertUnitTest.cpp)

target_include_directories(cuckooHashingInsertUnitTest PRIVATE
                ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
${boost_multiprecision_SOURCE_DIR}/include
                )

# Assuming your executable/library is named HashTableTest
target_link_libraries(cuckooHashingInsertUnitTest 
    PRIVATE 
        absl::hash
)

target_compile_definitions(cuckooHashingInsertUnitTest PRIVATE BOOST_MP_STANDALONE)

add_test(NAME cuckooHashingInsertUnitTestP_29      COMMAND cuckooHashingInsertUnitTest -n 101       -l 0.7 -s 42)
add_test(NAME cuckooHashingInsertUnitTestP_179     COMMAND cuckooHashingInsertUnitTest -n 1009      -l 0.7 -s 42)
add_test(NAME cuckooHashingInsertUnitTestP_1254    COMMAND cuckooHashingInsertUnitTest -n 10007     -l 0.7 -s 42)
add_test(NAME cuckooHashingInsertUnitTestP_9657    COMMAND cuckooHashingInsertUnitTest -n 100003    -l 0.7 -s 42)
add_test(NAME cuckooHashingInsertUnitTestP_78666   COMMAND cuckooHashingInsertUnitTest -n 1000003   -l 0.7 -s 42)
add_test(NAME cuckooHashingInsertUnitTestP_665025  COMMAND cuckooHashingInsertUnitTest -n 10000019  -l 0.7 -s 42)
add_test(NAME cuckooHashingInsertUnitTestP_5762684 COMMAND cuckooHashingInsertUnitTest -n 100000007 -l 0.7 -s 42)

set_tests_properties(cuckooHashingInsertUnitTestP_29      PROPERTIES LABELS "cuckoo;insert;unit;small")
set_tests_properties(cuckooHashingInsertUnitTestP_179     PROPERTIES LABELS "cuckoo;insert;unit;small")
set_tests_properties(cuckooHashingInsertUnitTestP_1254    PROPERTIES LABELS "cuckoo;insert;unit;small")
set_tests_properties(cuckooHashingInsertUnitTestP_9657    PROPERTIES LABELS "cuckoo;insert;unit;small")
set_tests_properties(cuckooHashingInsertUnitTestP_78666   PROPERTIES LABELS "cuckoo;insert;unit;small")
set_tests_properties(cuckooHashingInsertUnitTestP_665025  PROPERTIES LABELS "cuckoo;insert;unit;stress")
set_tests_properties(cuckooHashingInsertUnitTestP_5762684 PROPERTIES LABELS "cuckoo;insert;unit;stress")


add_executable(elasticHashingInsertUnitTest ElasticHashingInsertUnitTest.cpp)

target_include_directories(elasticHashingInsertUnitTest PRIVATE
                ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
${boost_multiprecision_SOURCE_DIR}/include
                )

target_link_libraries(elasticHashingInsertUnitTest
    PRIVATE
        absl::hash
)

target_compile_definitions(elasticHashingInsertUnitTest PRIVATE BOOST_MP_STANDALONE)

add_test(NAME elasticHashingInsertUnitTestP_29      COMMAND elasticHashingInsertUnitTest -n 101       -l 0.7 -s 42)
add_test(NAME elasticHashingInsertUnitTestP_179     COMMAND elasticHashingInsertUnitTest -n 1009      -l 0.7 -s 42)
add_test(NAME elasticHashingInsertUnitTestP_1254    COMMAND elasticHashingInsertUnitTest -n 10007     -l 0.7 -s 42)
add_test(NAME elasticHashingInsertUnitTestP_9657    COMMAND elasticHashingInsertUnitTest -n 100003    -l 0.7 -s 42)
add_test(NAME elasticHashingInsertUnitTestP_78666   COMMAND elasticHashingInsertUnitTest -n 1000003   -l 0.7 -s 42)
add_test(NAME elasticHashingInsertUnitTestP_665025  COMMAND elasticHashingInsertUnitTest -n 10000019  -l 0.7 -s 42)
add_test(NAME elasticHashingInsertUnitTestP_5762684 COMMAND elasticHashingInsertUnitTest -n 100000007 -l 0.7 -s 42)

set_tests_properties(elasticHashingInsertUnitTestP_29      PROPERTIES LABELS "elastic;insert;unit;small")
set_tests_properties(elasticHashingInsertUnitTestP_179     PROPERTIES LABELS "elastic;insert;unit;small")
set_tests_properties(elasticHashingInsertUnitTestP_1254    PROPERTIES LABELS "elastic;insert;unit;small")
set_tests_properties(elasticHashingInsertUnitTestP_9657    PROPERTIES LABELS "elastic;insert;unit;small")
set_tests_properties(elasticHashingInsertUnitTestP_78666   PROPERTIES LABELS "elastic;insert;unit;small")
set_tests_properties(elasticHashingInsertUnitTestP_665025  PROPERTIES LABELS "elastic;insert;unit;stress")
set_tests_properties(elasticHashingInsertUnitTestP_5762684 PROPERTIES LABELS "elastic;insert;unit;stress")


add_executable(uniformHashingInsertUnitTest UniformHashingInsertUnitTest.cpp)

target_include_directories(uniformHashingInsertUnitTest PRIVATE
                ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
${boost_multiprecision_SOURCE_DIR}/include
                )

target_link_libraries(uniformHashingInsertUnitTest
    PRIVATE
        absl::hash
)

target_compile_definitions(uniformHashingInsertUnitTest PRIVATE BOOST_MP_STANDALONE)

add_test(NAME uniformHashingInsertUnitTestP_29      COMMAND uniformHashingInsertUnitTest -n 101       -l 0.7 -s 42)
add_test(NAME uniformHashingInsertUnitTestP_179     COMMAND uniformHashingInsertUnitTest -n 1009      -l 0.7 -s 42)
add_test(NAME uniformHashingInsertUnitTestP_1254    COMMAND uniformHashingInsertUnitTest -n 10007     -l 0.7 -s 42)
add_test(NAME uniformHashingInsertUnitTestP_9657    COMMAND uniformHashingInsertUnitTest -n 100003    -l 0.7 -s 42)
add_test(NAME uniformHashingInsertUnitTestP_78666   COMMAND uniformHashingInsertUnitTest -n 1000003   -l 0.7 -s 42)
add_test(NAME uniformHashingInsertUnitTestP_665025  COMMAND uniformHashingInsertUnitTest -n 10000019  -l 0.7 -s 42)
add_test(NAME uniformHashingInsertUnitTestP_5762684 COMMAND uniformHashingInsertUnitTest -n 100000007 -l 0.7 -s 42)

set_tests_properties(uniformHashingInsertUnitTestP_29      PROPERTIES LABELS "uniform;insert;unit;small")
set_tests_properties(uniformHashingInsertUnitTestP_179     PROPERTIES LABELS "uniform;insert;unit;small")
set_tests_properties(uniformHashingInsertUnitTestP_1254    PROPERTIES LABELS "uniform;insert;unit;small")
set_tests_properties(uniformHashingInsertUnitTestP_9657    PROPERTIES LABELS "uniform;insert;unit;small")
set_tests_properties(uniformHashingInsertUnitTestP_78666   PROPERTIES LABELS "uniform;insert;unit;small")
set_tests_properties(uniformHashingInsertUnitTestP_665025  PROPERTIES LABELS "uniform;insert;unit;stress")
set_tests_properties(uniformHashingInsertUnitTestP_5762684 PROPERTIES LABELS "uniform;insert;unit;stress")