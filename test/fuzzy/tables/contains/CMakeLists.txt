add_executable(linearHashingContainsFuzzyTest LinearHashingContainsFuzzyTest.cpp)

target_include_directories(linearHashingContainsFuzzyTest PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
    ${boost_multiprecision_SOURCE_DIR}/include
)

target_link_libraries(linearHashingContainsFuzzyTest
    PRIVATE
        absl::hash
)
target_compile_definitions(linearHashingContainsFuzzyTest PRIVATE BOOST_MP_STANDALONE)

add_test(NAME linearHashingContainsFuzzyTestP_29      COMMAND linearHashingContainsFuzzyTest -n 101       -p 0.5)
add_test(NAME linearHashingContainsFuzzyTestP_179     COMMAND linearHashingContainsFuzzyTest -n 1009      -p 0.5)
add_test(NAME linearHashingContainsFuzzyTestP_1254    COMMAND linearHashingContainsFuzzyTest -n 10007     -p 0.5)
add_test(NAME linearHashingContainsFuzzyTestP_9657    COMMAND linearHashingContainsFuzzyTest -n 100003    -p 0.5)
add_test(NAME linearHashingContainsFuzzyTestP_78666   COMMAND linearHashingContainsFuzzyTest -n 1000003   -p 0.5)
add_test(NAME linearHashingContainsFuzzyTestP_665025  COMMAND linearHashingContainsFuzzyTest -n 10000019  -p 0.5)
add_test(NAME linearHashingContainsFuzzyTestP_5762684 COMMAND linearHashingContainsFuzzyTest -n 100000007 -p 0.5)

set_tests_properties(linearHashingContainsFuzzyTestP_29      PROPERTIES LABELS "linear;contains;fuzzy;small")
set_tests_properties(linearHashingContainsFuzzyTestP_179     PROPERTIES LABELS "linear;contains;fuzzy;small")
set_tests_properties(linearHashingContainsFuzzyTestP_1254    PROPERTIES LABELS "linear;contains;fuzzy;small")
set_tests_properties(linearHashingContainsFuzzyTestP_9657    PROPERTIES LABELS "linear;contains;fuzzy;small")
set_tests_properties(linearHashingContainsFuzzyTestP_78666   PROPERTIES LABELS "linear;contains;fuzzy;small")
set_tests_properties(linearHashingContainsFuzzyTestP_665025  PROPERTIES LABELS "linear;contains;fuzzy;stress")
set_tests_properties(linearHashingContainsFuzzyTestP_5762684 PROPERTIES LABELS "linear;contains;fuzzy;stress")


add_executable(quadraticHashingContainsFuzzyTest QuadraticHashingContainsFuzzyTest.cpp)

target_include_directories(quadraticHashingContainsFuzzyTest PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
    ${boost_multiprecision_SOURCE_DIR}/include
)

target_link_libraries(quadraticHashingContainsFuzzyTest
    PRIVATE
        absl::hash
)
target_compile_definitions(quadraticHashingContainsFuzzyTest PRIVATE BOOST_MP_STANDALONE)

add_test(NAME quadraticHashingContainsFuzzyTestP_29      COMMAND quadraticHashingContainsFuzzyTest -n 101       -p 0.5)
add_test(NAME quadraticHashingContainsFuzzyTestP_179     COMMAND quadraticHashingContainsFuzzyTest -n 1009      -p 0.5)
add_test(NAME quadraticHashingContainsFuzzyTestP_1254    COMMAND quadraticHashingContainsFuzzyTest -n 10007     -p 0.5)
add_test(NAME quadraticHashingContainsFuzzyTestP_9657    COMMAND quadraticHashingContainsFuzzyTest -n 100003    -p 0.5)
add_test(NAME quadraticHashingContainsFuzzyTestP_78666   COMMAND quadraticHashingContainsFuzzyTest -n 1000003   -p 0.5)
add_test(NAME quadraticHashingContainsFuzzyTestP_665025  COMMAND quadraticHashingContainsFuzzyTest -n 10000019  -p 0.5)
add_test(NAME quadraticHashingContainsFuzzyTestP_5762684 COMMAND quadraticHashingContainsFuzzyTest -n 100000007 -p 0.5)

set_tests_properties(quadraticHashingContainsFuzzyTestP_29      PROPERTIES LABELS "quadratic;contains;fuzzy;small")
set_tests_properties(quadraticHashingContainsFuzzyTestP_179     PROPERTIES LABELS "quadratic;contains;fuzzy;small")
set_tests_properties(quadraticHashingContainsFuzzyTestP_1254    PROPERTIES LABELS "quadratic;contains;fuzzy;small")
set_tests_properties(quadraticHashingContainsFuzzyTestP_9657    PROPERTIES LABELS "quadratic;contains;fuzzy;small")
set_tests_properties(quadraticHashingContainsFuzzyTestP_78666   PROPERTIES LABELS "quadratic;contains;fuzzy;small")
set_tests_properties(quadraticHashingContainsFuzzyTestP_665025  PROPERTIES LABELS "quadratic;contains;fuzzy;stress")
set_tests_properties(quadraticHashingContainsFuzzyTestP_5762684 PROPERTIES LABELS "quadratic;contains;fuzzy;stress")

add_executable(doubleHashingContainsFuzzyTest DoubleHashingContainsFuzzyTest.cpp)
target_include_directories(doubleHashingContainsFuzzyTest PRIVATE
                ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
${boost_multiprecision_SOURCE_DIR}/include
                )

# Assuming your executable/library is named HashTableTest
target_link_libraries(doubleHashingContainsFuzzyTest 
    PRIVATE 
        absl::hash
)
target_compile_definitions(doubleHashingContainsFuzzyTest  PRIVATE BOOST_MP_STANDALONE)

add_test(NAME doubleHashingContainsFuzzyTestP_29      COMMAND doubleHashingContainsFuzzyTest -n 101       -p 0.5) 
add_test(NAME doubleHashingContainsFuzzyTestP_179     COMMAND doubleHashingContainsFuzzyTest -n 1009      -p 0.5)
add_test(NAME doubleHashingContainsFuzzyTestP_1254    COMMAND doubleHashingContainsFuzzyTest -n 10007     -p 0.5)
add_test(NAME doubleHashingContainsFuzzyTestP_9657    COMMAND doubleHashingContainsFuzzyTest -n 100003    -p 0.5)
add_test(NAME doubleHashingContainsFuzzyTestP_78666   COMMAND doubleHashingContainsFuzzyTest -n 1000003   -p 0.5)
add_test(NAME doubleHashingContainsFuzzyTestP_665025  COMMAND doubleHashingContainsFuzzyTest -n 10000019  -p 0.5)
add_test(NAME doubleHashingContainsFuzzyTestP_5762684 COMMAND doubleHashingContainsFuzzyTest -n 100000007 -p 0.5)

set_tests_properties(doubleHashingContainsFuzzyTestP_29      PROPERTIES LABELS "double;contains;fuzzy;small")
set_tests_properties(doubleHashingContainsFuzzyTestP_179     PROPERTIES LABELS "double;contains;fuzzy;small")
set_tests_properties(doubleHashingContainsFuzzyTestP_1254    PROPERTIES LABELS "double;contains;fuzzy;small")
set_tests_properties(doubleHashingContainsFuzzyTestP_9657    PROPERTIES LABELS "double;contains;fuzzy;small")
set_tests_properties(doubleHashingContainsFuzzyTestP_78666   PROPERTIES LABELS "double;contains;fuzzy;small")
set_tests_properties(doubleHashingContainsFuzzyTestP_665025  PROPERTIES LABELS "double;contains;fuzzy;stress")
set_tests_properties(doubleHashingContainsFuzzyTestP_5762684 PROPERTIES LABELS "double;contains;fuzzy;stress")


add_executable(robinHoodHashingContainsFuzzyTest RobinHoodHashingContainsFuzzyTest.cpp)
target_include_directories(robinHoodHashingContainsFuzzyTest PRIVATE
                ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
${boost_multiprecision_SOURCE_DIR}/include
                )

# Assuming your executable/library is named HashTableTest
target_link_libraries(robinHoodHashingContainsFuzzyTest 
    PRIVATE 
        absl::hash
)
target_compile_definitions(robinHoodHashingContainsFuzzyTest  PRIVATE BOOST_MP_STANDALONE)

add_test(NAME robinHoodHashingContainsFuzzyTestP_29      COMMAND robinHoodHashingContainsFuzzyTest -n 101       -p 0.5) 
add_test(NAME robinHoodHashingContainsFuzzyTestP_179     COMMAND robinHoodHashingContainsFuzzyTest -n 1009      -p 0.5)
add_test(NAME robinHoodHashingContainsFuzzyTestP_1254    COMMAND robinHoodHashingContainsFuzzyTest -n 10007     -p 0.5)
add_test(NAME robinHoodHashingContainsFuzzyTestP_9657    COMMAND robinHoodHashingContainsFuzzyTest -n 100003    -p 0.5)
add_test(NAME robinHoodHashingContainsFuzzyTestP_78666   COMMAND robinHoodHashingContainsFuzzyTest -n 1000003   -p 0.5)
add_test(NAME robinHoodHashingContainsFuzzyTestP_665025  COMMAND robinHoodHashingContainsFuzzyTest -n 10000019  -p 0.5)
add_test(NAME robinHoodHashingContainsFuzzyTestP_5762684 COMMAND robinHoodHashingContainsFuzzyTest -n 100000007 -p 0.5)

set_tests_properties(robinHoodHashingContainsFuzzyTestP_29      PROPERTIES LABELS "robinhood;contains;fuzzy;small")
set_tests_properties(robinHoodHashingContainsFuzzyTestP_179     PROPERTIES LABELS "robinhood;contains;fuzzy;small")
set_tests_properties(robinHoodHashingContainsFuzzyTestP_1254    PROPERTIES LABELS "robinhood;contains;fuzzy;small")
set_tests_properties(robinHoodHashingContainsFuzzyTestP_9657    PROPERTIES LABELS "robinhood;contains;fuzzy;small")
set_tests_properties(robinHoodHashingContainsFuzzyTestP_78666   PROPERTIES LABELS "robinhood;contains;fuzzy;small")
set_tests_properties(robinHoodHashingContainsFuzzyTestP_665025  PROPERTIES LABELS "robinhood;contains;fuzzy;stress")
set_tests_properties(robinHoodHashingContainsFuzzyTestP_5762684 PROPERTIES LABELS "robinhood;contains;fuzzy;stress")


add_executable(hopScotchHashingContainsFuzzyTest HopScotchHashingContainsFuzzyTest.cpp)
target_include_directories(hopScotchHashingContainsFuzzyTest PRIVATE
                ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
${boost_multiprecision_SOURCE_DIR}/include
                )

# Assuming your executable/library is named HashTableTest
target_link_libraries(hopScotchHashingContainsFuzzyTest 
    PRIVATE 
        absl::hash
)
target_compile_definitions(hopScotchHashingContainsFuzzyTest  PRIVATE BOOST_MP_STANDALONE)

add_test(NAME hopScotchHashingContainsFuzzyTestP_29      COMMAND hopScotchHashingContainsFuzzyTest -n 101       -p 0.5)
add_test(NAME hopScotchHashingContainsFuzzyTestP_179     COMMAND hopScotchHashingContainsFuzzyTest -n 1009      -p 0.5)
add_test(NAME hopScotchHashingContainsFuzzyTestP_1254    COMMAND hopScotchHashingContainsFuzzyTest -n 10007     -p 0.5)
add_test(NAME hopScotchHashingContainsFuzzyTestP_9657    COMMAND hopScotchHashingContainsFuzzyTest -n 100003    -p 0.5)
add_test(NAME hopScotchHashingContainsFuzzyTestP_78666   COMMAND hopScotchHashingContainsFuzzyTest -n 1000003   -p 0.5)
add_test(NAME hopScotchHashingContainsFuzzyTestP_665025  COMMAND hopScotchHashingContainsFuzzyTest -n 10000019  -p 0.5)
add_test(NAME hopScotchHashingContainsFuzzyTestP_5762684 COMMAND hopScotchHashingContainsFuzzyTest -n 100000007 -p 0.5)

set_tests_properties(hopScotchHashingContainsFuzzyTestP_29      PROPERTIES LABELS "hopscotch;contains;fuzzy;small")
set_tests_properties(hopScotchHashingContainsFuzzyTestP_179     PROPERTIES LABELS "hopscotch;contains;fuzzy;small")
set_tests_properties(hopScotchHashingContainsFuzzyTestP_1254    PROPERTIES LABELS "hopscotch;contains;fuzzy;small")
set_tests_properties(hopScotchHashingContainsFuzzyTestP_9657    PROPERTIES LABELS "hopscotch;contains;fuzzy;small")
set_tests_properties(hopScotchHashingContainsFuzzyTestP_78666   PROPERTIES LABELS "hopscotch;contains;fuzzy;small")
set_tests_properties(hopScotchHashingContainsFuzzyTestP_665025  PROPERTIES LABELS "hopscotch;contains;fuzzy;stress")
set_tests_properties(hopScotchHashingContainsFuzzyTestP_5762684 PROPERTIES LABELS "hopscotch;contains;fuzzy;stress")


add_executable(cuckooHashingContainsFuzzyTest CuckooHashingContainsFuzzyTest.cpp)
target_include_directories(cuckooHashingContainsFuzzyTest PRIVATE
                ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
${boost_multiprecision_SOURCE_DIR}/include
                )

# Assuming your executable/library is named HashTableTest
target_link_libraries(cuckooHashingContainsFuzzyTest 
    PRIVATE 
        absl::hash
)
target_compile_definitions(cuckooHashingContainsFuzzyTest  PRIVATE BOOST_MP_STANDALONE)

add_test(NAME cuckooHashingContainsFuzzyTestP_29      COMMAND cuckooHashingContainsFuzzyTest -n 101       -p 0.5)
add_test(NAME cuckooHashingContainsFuzzyTestP_179     COMMAND cuckooHashingContainsFuzzyTest -n 1009      -p 0.5)
add_test(NAME cuckooHashingContainsFuzzyTestP_1254    COMMAND cuckooHashingContainsFuzzyTest -n 10007     -p 0.5)
add_test(NAME cuckooHashingContainsFuzzyTestP_9657    COMMAND cuckooHashingContainsFuzzyTest -n 100003    -p 0.5)
add_test(NAME cuckooHashingContainsFuzzyTestP_78666   COMMAND cuckooHashingContainsFuzzyTest -n 1000003   -p 0.5)
add_test(NAME cuckooHashingContainsFuzzyTestP_665025  COMMAND cuckooHashingContainsFuzzyTest -n 10000019  -p 0.5)
add_test(NAME cuckooHashingContainsFuzzyTestP_5762684 COMMAND cuckooHashingContainsFuzzyTest -n 100000007 -p 0.5)

set_tests_properties(cuckooHashingContainsFuzzyTestP_29      PROPERTIES LABELS "cuckoo;contains;fuzzy;small")
set_tests_properties(cuckooHashingContainsFuzzyTestP_179     PROPERTIES LABELS "cuckoo;contains;fuzzy;small")
set_tests_properties(cuckooHashingContainsFuzzyTestP_1254    PROPERTIES LABELS "cuckoo;contains;fuzzy;small")
set_tests_properties(cuckooHashingContainsFuzzyTestP_9657    PROPERTIES LABELS "cuckoo;contains;fuzzy;small")
set_tests_properties(cuckooHashingContainsFuzzyTestP_78666   PROPERTIES LABELS "cuckoo;contains;fuzzy;small")
set_tests_properties(cuckooHashingContainsFuzzyTestP_665025  PROPERTIES LABELS "cuckoo;contains;fuzzy;stress")
set_tests_properties(cuckooHashingContainsFuzzyTestP_5762684 PROPERTIES LABELS "cuckoo;contains;fuzzy;stress")


add_executable(elasticHashingContainsFuzzyTest ElasticHashingContainsFuzzyTest.cpp)

target_include_directories(elasticHashingContainsFuzzyTest PRIVATE
                ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
${boost_multiprecision_SOURCE_DIR}/include
                )

target_link_libraries(elasticHashingContainsFuzzyTest
    PRIVATE
        absl::hash
)
target_compile_definitions(elasticHashingContainsFuzzyTest PRIVATE BOOST_MP_STANDALONE)

add_test(NAME elasticHashingContainsFuzzyTestP_29      COMMAND elasticHashingContainsFuzzyTest -n 101       -p 0.5)
add_test(NAME elasticHashingContainsFuzzyTestP_179     COMMAND elasticHashingContainsFuzzyTest -n 1009      -p 0.5)
add_test(NAME elasticHashingContainsFuzzyTestP_1254    COMMAND elasticHashingContainsFuzzyTest -n 10007     -p 0.5)
add_test(NAME elasticHashingContainsFuzzyTestP_9657    COMMAND elasticHashingContainsFuzzyTest -n 100003    -p 0.5)
add_test(NAME elasticHashingContainsFuzzyTestP_78666   COMMAND elasticHashingContainsFuzzyTest -n 1000003   -p 0.5)
add_test(NAME elasticHashingContainsFuzzyTestP_665025  COMMAND elasticHashingContainsFuzzyTest -n 10000019  -p 0.5)
add_test(NAME elasticHashingContainsFuzzyTestP_5762684 COMMAND elasticHashingContainsFuzzyTest -n 100000007 -p 0.5)

set_tests_properties(elasticHashingContainsFuzzyTestP_29      PROPERTIES LABELS "elastic;contains;fuzzy;small")
set_tests_properties(elasticHashingContainsFuzzyTestP_179     PROPERTIES LABELS "elastic;contains;fuzzy;small")
set_tests_properties(elasticHashingContainsFuzzyTestP_1254    PROPERTIES LABELS "elastic;contains;fuzzy;small")
set_tests_properties(elasticHashingContainsFuzzyTestP_9657    PROPERTIES LABELS "elastic;contains;fuzzy;small")
set_tests_properties(elasticHashingContainsFuzzyTestP_78666   PROPERTIES LABELS "elastic;contains;fuzzy;small")
set_tests_properties(elasticHashingContainsFuzzyTestP_665025  PROPERTIES LABELS "elastic;contains;fuzzy;stress")
set_tests_properties(elasticHashingContainsFuzzyTestP_5762684 PROPERTIES LABELS "elastic;contains;fuzzy;stress")

add_executable(uniformHashingContainsFuzzyTest UniformHashingContainsFuzzyTest.cpp)

target_include_directories(uniformHashingContainsFuzzyTest PRIVATE
                ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
${boost_multiprecision_SOURCE_DIR}/include
                )

target_link_libraries(uniformHashingContainsFuzzyTest
    PRIVATE
        absl::hash
)
target_compile_definitions(uniformHashingContainsFuzzyTest PRIVATE BOOST_MP_STANDALONE)

add_test(NAME uniformHashingContainsFuzzyTestP_29      COMMAND uniformHashingContainsFuzzyTest -n 101       -p 0.5)
add_test(NAME uniformHashingContainsFuzzyTestP_179     COMMAND uniformHashingContainsFuzzyTest -n 1009      -p 0.5)
add_test(NAME uniformHashingContainsFuzzyTestP_1254    COMMAND uniformHashingContainsFuzzyTest -n 10007     -p 0.5)
add_test(NAME uniformHashingContainsFuzzyTestP_9657    COMMAND uniformHashingContainsFuzzyTest -n 100003    -p 0.5)
add_test(NAME uniformHashingContainsFuzzyTestP_78666   COMMAND uniformHashingContainsFuzzyTest -n 1000003   -p 0.5)
add_test(NAME uniformHashingContainsFuzzyTestP_665025  COMMAND uniformHashingContainsFuzzyTest -n 10000019  -p 0.5)
add_test(NAME uniformHashingContainsFuzzyTestP_5762684 COMMAND uniformHashingContainsFuzzyTest -n 100000007 -p 0.5)

set_tests_properties(uniformHashingContainsFuzzyTestP_29      PROPERTIES LABELS "uniform;contains;fuzzy;small")
set_tests_properties(uniformHashingContainsFuzzyTestP_179     PROPERTIES LABELS "uniform;contains;fuzzy;small")
set_tests_properties(uniformHashingContainsFuzzyTestP_1254    PROPERTIES LABELS "uniform;contains;fuzzy;small")
set_tests_properties(uniformHashingContainsFuzzyTestP_9657    PROPERTIES LABELS "uniform;contains;fuzzy;small")
set_tests_properties(uniformHashingContainsFuzzyTestP_78666   PROPERTIES LABELS "uniform;contains;fuzzy;small")
set_tests_properties(uniformHashingContainsFuzzyTestP_665025  PROPERTIES LABELS "uniform;contains;fuzzy;stress")
set_tests_properties(uniformHashingContainsFuzzyTestP_5762684 PROPERTIES LABELS "uniform;contains;fuzzy;stress")