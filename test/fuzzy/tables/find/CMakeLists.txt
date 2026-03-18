add_executable(linearHashingFindFuzzyTest LinearHashingFindFuzzyTest.cpp)

target_include_directories(linearHashingFindFuzzyTest PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
    ${boost_multiprecision_SOURCE_DIR}/include
)

target_link_libraries(linearHashingFindFuzzyTest
    PRIVATE
        absl::hash
)
target_compile_definitions(linearHashingFindFuzzyTest PRIVATE BOOST_MP_STANDALONE)

add_test(NAME linearHashingFindFuzzyTestP_29      COMMAND linearHashingFindFuzzyTest -n 101       -p 0.5)
add_test(NAME linearHashingFindFuzzyTestP_179     COMMAND linearHashingFindFuzzyTest -n 1009      -p 0.5)
add_test(NAME linearHashingFindFuzzyTestP_1254    COMMAND linearHashingFindFuzzyTest -n 10007     -p 0.5)
add_test(NAME linearHashingFindFuzzyTestP_9657    COMMAND linearHashingFindFuzzyTest -n 100003    -p 0.5)
add_test(NAME linearHashingFindFuzzyTestP_78666   COMMAND linearHashingFindFuzzyTest -n 1000003   -p 0.5)
add_test(NAME linearHashingFindFuzzyTestP_665025  COMMAND linearHashingFindFuzzyTest -n 10000019  -p 0.5)
add_test(NAME linearHashingFindFuzzyTestP_5762684 COMMAND linearHashingFindFuzzyTest -n 100000007 -p 0.5)

set_tests_properties(linearHashingFindFuzzyTestP_29      PROPERTIES LABELS "linear;find;fuzzy;small")
set_tests_properties(linearHashingFindFuzzyTestP_179     PROPERTIES LABELS "linear;find;fuzzy;small")
set_tests_properties(linearHashingFindFuzzyTestP_1254    PROPERTIES LABELS "linear;find;fuzzy;small")
set_tests_properties(linearHashingFindFuzzyTestP_9657    PROPERTIES LABELS "linear;find;fuzzy;small")
set_tests_properties(linearHashingFindFuzzyTestP_78666   PROPERTIES LABELS "linear;find;fuzzy;small")
set_tests_properties(linearHashingFindFuzzyTestP_665025  PROPERTIES LABELS "linear;find;fuzzy;stress")
set_tests_properties(linearHashingFindFuzzyTestP_5762684 PROPERTIES LABELS "linear;find;fuzzy;stress")


add_executable(quadraticHashingFindFuzzyTest QuadraticHashingFindFuzzyTest.cpp)

target_include_directories(quadraticHashingFindFuzzyTest PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
    ${boost_multiprecision_SOURCE_DIR}/include
)

target_link_libraries(quadraticHashingFindFuzzyTest
    PRIVATE
        absl::hash
)
target_compile_definitions(quadraticHashingFindFuzzyTest PRIVATE BOOST_MP_STANDALONE)

add_test(NAME quadraticHashingFindFuzzyTestP_29      COMMAND quadraticHashingFindFuzzyTest -n 101       -p 0.5)
add_test(NAME quadraticHashingFindFuzzyTestP_179     COMMAND quadraticHashingFindFuzzyTest -n 1009      -p 0.5)
add_test(NAME quadraticHashingFindFuzzyTestP_1254    COMMAND quadraticHashingFindFuzzyTest -n 10007     -p 0.5)
add_test(NAME quadraticHashingFindFuzzyTestP_9657    COMMAND quadraticHashingFindFuzzyTest -n 100003    -p 0.5)
add_test(NAME quadraticHashingFindFuzzyTestP_78666   COMMAND quadraticHashingFindFuzzyTest -n 1000003   -p 0.5)
add_test(NAME quadraticHashingFindFuzzyTestP_665025  COMMAND quadraticHashingFindFuzzyTest -n 10000019  -p 0.5)
add_test(NAME quadraticHashingFindFuzzyTestP_5762684 COMMAND quadraticHashingFindFuzzyTest -n 100000007 -p 0.5)

set_tests_properties(quadraticHashingFindFuzzyTestP_29      PROPERTIES LABELS "quadratic;find;fuzzy;small")
set_tests_properties(quadraticHashingFindFuzzyTestP_179     PROPERTIES LABELS "quadratic;find;fuzzy;small")
set_tests_properties(quadraticHashingFindFuzzyTestP_1254    PROPERTIES LABELS "quadratic;find;fuzzy;small")
set_tests_properties(quadraticHashingFindFuzzyTestP_9657    PROPERTIES LABELS "quadratic;find;fuzzy;small")
set_tests_properties(quadraticHashingFindFuzzyTestP_78666   PROPERTIES LABELS "quadratic;find;fuzzy;small")
set_tests_properties(quadraticHashingFindFuzzyTestP_665025  PROPERTIES LABELS "quadratic;find;fuzzy;stress")
set_tests_properties(quadraticHashingFindFuzzyTestP_5762684 PROPERTIES LABELS "quadratic;find;fuzzy;stress")


add_executable(doubleHashingFindFuzzyTest DoubleHashingFindFuzzyTest.cpp)
target_include_directories(doubleHashingFindFuzzyTest PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
    ${boost_multiprecision_SOURCE_DIR}/include
)

# Assuming your executable/library is named HashTableTest
target_link_libraries(doubleHashingFindFuzzyTest 
    PRIVATE 
        absl::hash
)
target_compile_definitions(doubleHashingFindFuzzyTest  PRIVATE BOOST_MP_STANDALONE)

add_test(NAME doubleHashingFindFuzzyTestP_29      COMMAND doubleHashingFindFuzzyTest -n 101       -p 0.5) 
add_test(NAME doubleHashingFindFuzzyTestP_179     COMMAND doubleHashingFindFuzzyTest -n 1009      -p 0.5)
add_test(NAME doubleHashingFindFuzzyTestP_1254    COMMAND doubleHashingFindFuzzyTest -n 10007     -p 0.5)
add_test(NAME doubleHashingFindFuzzyTestP_9657    COMMAND doubleHashingFindFuzzyTest -n 100003    -p 0.5)
add_test(NAME doubleHashingFindFuzzyTestP_78666   COMMAND doubleHashingFindFuzzyTest -n 1000003   -p 0.5)
add_test(NAME doubleHashingFindFuzzyTestP_665025  COMMAND doubleHashingFindFuzzyTest -n 10000019  -p 0.5)
add_test(NAME doubleHashingFindFuzzyTestP_5762684 COMMAND doubleHashingFindFuzzyTest -n 100000007 -p 0.5)

set_tests_properties(doubleHashingFindFuzzyTestP_29      PROPERTIES LABELS "double;find;fuzzy;small")
set_tests_properties(doubleHashingFindFuzzyTestP_179     PROPERTIES LABELS "double;find;fuzzy;small")
set_tests_properties(doubleHashingFindFuzzyTestP_1254    PROPERTIES LABELS "double;find;fuzzy;small")
set_tests_properties(doubleHashingFindFuzzyTestP_9657    PROPERTIES LABELS "double;find;fuzzy;small")
set_tests_properties(doubleHashingFindFuzzyTestP_78666   PROPERTIES LABELS "double;find;fuzzy;small")
set_tests_properties(doubleHashingFindFuzzyTestP_665025  PROPERTIES LABELS "double;find;fuzzy;stress")
set_tests_properties(doubleHashingFindFuzzyTestP_5762684 PROPERTIES LABELS "double;find;fuzzy;stress")


add_executable(robinHoodHashingFindFuzzyTest RobinHoodHashingFindFuzzyTest.cpp)
target_include_directories(robinHoodHashingFindFuzzyTest PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
    ${boost_multiprecision_SOURCE_DIR}/include
)

# Assuming your executable/library is named HashTableTest
target_link_libraries(robinHoodHashingFindFuzzyTest 
    PRIVATE 
        absl::hash
)
target_compile_definitions(robinHoodHashingFindFuzzyTest  PRIVATE BOOST_MP_STANDALONE)

add_test(NAME robinHoodHashingFindFuzzyTestP_29      COMMAND robinHoodHashingFindFuzzyTest -n 101       -p 0.5) 
add_test(NAME robinHoodHashingFindFuzzyTestP_179     COMMAND robinHoodHashingFindFuzzyTest -n 1009      -p 0.5)
add_test(NAME robinHoodHashingFindFuzzyTestP_1254    COMMAND robinHoodHashingFindFuzzyTest -n 10007     -p 0.5)
add_test(NAME robinHoodHashingFindFuzzyTestP_9657    COMMAND robinHoodHashingFindFuzzyTest -n 100003    -p 0.5)
add_test(NAME robinHoodHashingFindFuzzyTestP_78666   COMMAND robinHoodHashingFindFuzzyTest -n 1000003   -p 0.5)
add_test(NAME robinHoodHashingFindFuzzyTestP_665025  COMMAND robinHoodHashingFindFuzzyTest -n 10000019  -p 0.5)
add_test(NAME robinHoodHashingFindFuzzyTestP_5762684 COMMAND robinHoodHashingFindFuzzyTest -n 100000007 -p 0.5)

set_tests_properties(robinHoodHashingFindFuzzyTestP_29      PROPERTIES LABELS "robinhood;find;fuzzy;small")
set_tests_properties(robinHoodHashingFindFuzzyTestP_179     PROPERTIES LABELS "robinhood;find;fuzzy;small")
set_tests_properties(robinHoodHashingFindFuzzyTestP_1254    PROPERTIES LABELS "robinhood;find;fuzzy;small")
set_tests_properties(robinHoodHashingFindFuzzyTestP_9657    PROPERTIES LABELS "robinhood;find;fuzzy;small")
set_tests_properties(robinHoodHashingFindFuzzyTestP_78666   PROPERTIES LABELS "robinhood;find;fuzzy;small")
set_tests_properties(robinHoodHashingFindFuzzyTestP_665025  PROPERTIES LABELS "robinhood;find;fuzzy;stress")
set_tests_properties(robinHoodHashingFindFuzzyTestP_5762684 PROPERTIES LABELS "robinhood;find;fuzzy;stress")


add_executable(hopScotchHashingFindFuzzyTest HopScotchHashingFindFuzzyTest.cpp)
target_include_directories(hopScotchHashingFindFuzzyTest PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
    ${boost_multiprecision_SOURCE_DIR}/include
)

# Assuming your executable/library is named HashTableTest
target_link_libraries(hopScotchHashingFindFuzzyTest 
    PRIVATE 
        absl::hash
)
target_compile_definitions(hopScotchHashingFindFuzzyTest  PRIVATE BOOST_MP_STANDALONE)

add_test(NAME hopScotchHashingFindFuzzyTestP_29      COMMAND hopScotchHashingFindFuzzyTest -n 101       -p 0.5) 
add_test(NAME hopScotchHashingFindFuzzyTestP_179     COMMAND hopScotchHashingFindFuzzyTest -n 1009      -p 0.5)
add_test(NAME hopScotchHashingFindFuzzyTestP_1254    COMMAND hopScotchHashingFindFuzzyTest -n 10007     -p 0.5)
add_test(NAME hopScotchHashingFindFuzzyTestP_9657    COMMAND hopScotchHashingFindFuzzyTest -n 100003    -p 0.5)
add_test(NAME hopScotchHashingFindFuzzyTestP_78666   COMMAND hopScotchHashingFindFuzzyTest -n 1000003   -p 0.5)
add_test(NAME hopScotchHashingFindFuzzyTestP_665025  COMMAND hopScotchHashingFindFuzzyTest -n 10000019  -p 0.5)
add_test(NAME hopScotchHashingFindFuzzyTestP_5762684 COMMAND hopScotchHashingFindFuzzyTest -n 100000007 -p 0.5)

set_tests_properties(hopScotchHashingFindFuzzyTestP_29      PROPERTIES LABELS "hopscotch;find;fuzzy;small")
set_tests_properties(hopScotchHashingFindFuzzyTestP_179     PROPERTIES LABELS "hopscotch;find;fuzzy;small")
set_tests_properties(hopScotchHashingFindFuzzyTestP_1254    PROPERTIES LABELS "hopscotch;find;fuzzy;small")
set_tests_properties(hopScotchHashingFindFuzzyTestP_9657    PROPERTIES LABELS "hopscotch;find;fuzzy;small")
set_tests_properties(hopScotchHashingFindFuzzyTestP_78666   PROPERTIES LABELS "hopscotch;find;fuzzy;small")
set_tests_properties(hopScotchHashingFindFuzzyTestP_665025  PROPERTIES LABELS "hopscotch;find;fuzzy;stress")
set_tests_properties(hopScotchHashingFindFuzzyTestP_5762684 PROPERTIES LABELS "hopscotch;find;fuzzy;stress")


add_executable(cuckooHashingFindFuzzyTest CuckooHashingFindFuzzyTest.cpp)
target_include_directories(cuckooHashingFindFuzzyTest PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
    ${boost_multiprecision_SOURCE_DIR}/include
)

# Assuming your executable/library is named HashTableTest
target_link_libraries(cuckooHashingFindFuzzyTest 
    PRIVATE 
        absl::hash
)
target_compile_definitions(cuckooHashingFindFuzzyTest  PRIVATE BOOST_MP_STANDALONE)

add_test(NAME cuckooHashingFindFuzzyTestP_29      COMMAND cuckooHashingFindFuzzyTest -n 101       -p 0.5) 
add_test(NAME cuckooHashingFindFuzzyTestP_179     COMMAND cuckooHashingFindFuzzyTest -n 1009      -p 0.5)
add_test(NAME cuckooHashingFindFuzzyTestP_1254    COMMAND cuckooHashingFindFuzzyTest -n 10007     -p 0.5)
add_test(NAME cuckooHashingFindFuzzyTestP_9657    COMMAND cuckooHashingFindFuzzyTest -n 100003    -p 0.5)
add_test(NAME cuckooHashingFindFuzzyTestP_78666   COMMAND cuckooHashingFindFuzzyTest -n 1000003   -p 0.5)
add_test(NAME cuckooHashingFindFuzzyTestP_665025  COMMAND cuckooHashingFindFuzzyTest -n 10000019  -p 0.5)
add_test(NAME cuckooHashingFindFuzzyTestP_5762684 COMMAND cuckooHashingFindFuzzyTest -n 100000007 -p 0.5)

set_tests_properties(cuckooHashingFindFuzzyTestP_29      PROPERTIES LABELS "cuckoo;find;fuzzy;small")
set_tests_properties(cuckooHashingFindFuzzyTestP_179     PROPERTIES LABELS "cuckoo;find;fuzzy;small")
set_tests_properties(cuckooHashingFindFuzzyTestP_1254    PROPERTIES LABELS "cuckoo;find;fuzzy;small")
set_tests_properties(cuckooHashingFindFuzzyTestP_9657    PROPERTIES LABELS "cuckoo;find;fuzzy;small")
set_tests_properties(cuckooHashingFindFuzzyTestP_78666   PROPERTIES LABELS "cuckoo;find;fuzzy;small")
set_tests_properties(cuckooHashingFindFuzzyTestP_665025  PROPERTIES LABELS "cuckoo;find;fuzzy;stress")
set_tests_properties(cuckooHashingFindFuzzyTestP_5762684 PROPERTIES LABELS "cuckoo;find;fuzzy;stress")


add_executable(elasticHashingFindFuzzyTest ElasticHashingFindFuzzyTest.cpp)

target_include_directories(elasticHashingFindFuzzyTest PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
    ${boost_multiprecision_SOURCE_DIR}/include
)

target_link_libraries(elasticHashingFindFuzzyTest
    PRIVATE
        absl::hash
)
target_compile_definitions(elasticHashingFindFuzzyTest PRIVATE BOOST_MP_STANDALONE)

add_test(NAME elasticHashingFindFuzzyTestP_29      COMMAND elasticHashingFindFuzzyTest -n 101       -p 0.5)
add_test(NAME elasticHashingFindFuzzyTestP_179     COMMAND elasticHashingFindFuzzyTest -n 1009      -p 0.5)
add_test(NAME elasticHashingFindFuzzyTestP_1254    COMMAND elasticHashingFindFuzzyTest -n 10007     -p 0.5)
add_test(NAME elasticHashingFindFuzzyTestP_9657    COMMAND elasticHashingFindFuzzyTest -n 100003    -p 0.5)
add_test(NAME elasticHashingFindFuzzyTestP_78666   COMMAND elasticHashingFindFuzzyTest -n 1000003   -p 0.5)
add_test(NAME elasticHashingFindFuzzyTestP_665025  COMMAND elasticHashingFindFuzzyTest -n 10000019  -p 0.5)
add_test(NAME elasticHashingFindFuzzyTestP_5762684 COMMAND elasticHashingFindFuzzyTest -n 100000007 -p 0.5)

set_tests_properties(elasticHashingFindFuzzyTestP_29      PROPERTIES LABELS "elastic;find;fuzzy;small")
set_tests_properties(elasticHashingFindFuzzyTestP_179     PROPERTIES LABELS "elastic;find;fuzzy;small")
set_tests_properties(elasticHashingFindFuzzyTestP_1254    PROPERTIES LABELS "elastic;find;fuzzy;small")
set_tests_properties(elasticHashingFindFuzzyTestP_9657    PROPERTIES LABELS "elastic;find;fuzzy;small")
set_tests_properties(elasticHashingFindFuzzyTestP_78666   PROPERTIES LABELS "elastic;find;fuzzy;small")
set_tests_properties(elasticHashingFindFuzzyTestP_665025  PROPERTIES LABELS "elastic;find;fuzzy;stress")
set_tests_properties(elasticHashingFindFuzzyTestP_5762684 PROPERTIES LABELS "elastic;find;fuzzy;stress")

add_executable(uniformHashingFindFuzzyTest UniformHashingFindFuzzyTest.cpp)

target_include_directories(uniformHashingFindFuzzyTest PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
    ${boost_multiprecision_SOURCE_DIR}/include
)

target_link_libraries(uniformHashingFindFuzzyTest
    PRIVATE
        absl::hash
)
target_compile_definitions(uniformHashingFindFuzzyTest PRIVATE BOOST_MP_STANDALONE)

add_test(NAME uniformHashingFindFuzzyTestP_29      COMMAND uniformHashingFindFuzzyTest -n 101       -p 0.5)
add_test(NAME uniformHashingFindFuzzyTestP_179     COMMAND uniformHashingFindFuzzyTest -n 1009      -p 0.5)
add_test(NAME uniformHashingFindFuzzyTestP_1254    COMMAND uniformHashingFindFuzzyTest -n 10007     -p 0.5)
add_test(NAME uniformHashingFindFuzzyTestP_9657    COMMAND uniformHashingFindFuzzyTest -n 100003    -p 0.5)
add_test(NAME uniformHashingFindFuzzyTestP_78666   COMMAND uniformHashingFindFuzzyTest -n 1000003   -p 0.5)
add_test(NAME uniformHashingFindFuzzyTestP_665025  COMMAND uniformHashingFindFuzzyTest -n 10000019  -p 0.5)
add_test(NAME uniformHashingFindFuzzyTestP_5762684 COMMAND uniformHashingFindFuzzyTest -n 100000007 -p 0.5)

set_tests_properties(uniformHashingFindFuzzyTestP_29      PROPERTIES LABELS "uniform;find;fuzzy;small")
set_tests_properties(uniformHashingFindFuzzyTestP_179     PROPERTIES LABELS "uniform;find;fuzzy;small")
set_tests_properties(uniformHashingFindFuzzyTestP_1254    PROPERTIES LABELS "uniform;find;fuzzy;small")
set_tests_properties(uniformHashingFindFuzzyTestP_9657    PROPERTIES LABELS "uniform;find;fuzzy;small")
set_tests_properties(uniformHashingFindFuzzyTestP_78666   PROPERTIES LABELS "uniform;find;fuzzy;small")
set_tests_properties(uniformHashingFindFuzzyTestP_665025  PROPERTIES LABELS "uniform;find;fuzzy;stress")
set_tests_properties(uniformHashingFindFuzzyTestP_5762684 PROPERTIES LABELS "uniform;find;fuzzy;stress")
