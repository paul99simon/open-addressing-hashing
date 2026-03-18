add_executable(linearHashingRemoveFuzzyTest LinearHashingRemoveFuzzyTest.cpp)

target_include_directories(linearHashingRemoveFuzzyTest PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
    ${boost_multiprecision_SOURCE_DIR}/include
)

target_link_libraries(linearHashingRemoveFuzzyTest
    PRIVATE
        absl::hash
)
target_compile_definitions(linearHashingRemoveFuzzyTest PRIVATE BOOST_MP_STANDALONE)

add_test(NAME linearHashingRemoveFuzzyTestP_29      COMMAND linearHashingRemoveFuzzyTest -n 101       -p 0.5)
add_test(NAME linearHashingRemoveFuzzyTestP_179     COMMAND linearHashingRemoveFuzzyTest -n 1009      -p 0.5)
add_test(NAME linearHashingRemoveFuzzyTestP_1254    COMMAND linearHashingRemoveFuzzyTest -n 10007     -p 0.5)
add_test(NAME linearHashingRemoveFuzzyTestP_9657    COMMAND linearHashingRemoveFuzzyTest -n 100003    -p 0.5)
add_test(NAME linearHashingRemoveFuzzyTestP_78666   COMMAND linearHashingRemoveFuzzyTest -n 1000003   -p 0.5)
add_test(NAME linearHashingRemoveFuzzyTestP_665025  COMMAND linearHashingRemoveFuzzyTest -n 10000019  -p 0.5)
add_test(NAME linearHashingRemoveFuzzyTestP_5762684 COMMAND linearHashingRemoveFuzzyTest -n 100000007 -p 0.5)

set_tests_properties(linearHashingRemoveFuzzyTestP_29      PROPERTIES LABELS "linear;remove;fuzzy;small")
set_tests_properties(linearHashingRemoveFuzzyTestP_179     PROPERTIES LABELS "linear;remove;fuzzy;small")
set_tests_properties(linearHashingRemoveFuzzyTestP_1254    PROPERTIES LABELS "linear;remove;fuzzy;small")
set_tests_properties(linearHashingRemoveFuzzyTestP_9657    PROPERTIES LABELS "linear;remove;fuzzy;small")
set_tests_properties(linearHashingRemoveFuzzyTestP_78666   PROPERTIES LABELS "linear;remove;fuzzy;small")
set_tests_properties(linearHashingRemoveFuzzyTestP_665025  PROPERTIES LABELS "linear;remove;fuzzy;stress")
set_tests_properties(linearHashingRemoveFuzzyTestP_5762684 PROPERTIES LABELS "linear;remove;fuzzy;stress")

add_executable(quadraticHashingRemoveFuzzyTest QuadraticHashingRemoveFuzzyTest.cpp)

target_include_directories(quadraticHashingRemoveFuzzyTest PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
    ${boost_multiprecision_SOURCE_DIR}/include
)

target_link_libraries(quadraticHashingRemoveFuzzyTest
    PRIVATE
        absl::hash
)
target_compile_definitions(quadraticHashingRemoveFuzzyTest PRIVATE BOOST_MP_STANDALONE)

add_test(NAME quadraticHashingRemoveFuzzyTestP_29      COMMAND quadraticHashingRemoveFuzzyTest -n 101       -p 0.5)
add_test(NAME quadraticHashingRemoveFuzzyTestP_179     COMMAND quadraticHashingRemoveFuzzyTest -n 1009      -p 0.5)
add_test(NAME quadraticHashingRemoveFuzzyTestP_1254    COMMAND quadraticHashingRemoveFuzzyTest -n 10007     -p 0.5)
add_test(NAME quadraticHashingRemoveFuzzyTestP_9657    COMMAND quadraticHashingRemoveFuzzyTest -n 100003    -p 0.5)
add_test(NAME quadraticHashingRemoveFuzzyTestP_78666   COMMAND quadraticHashingRemoveFuzzyTest -n 1000003   -p 0.5)
add_test(NAME quadraticHashingRemoveFuzzyTestP_665025  COMMAND quadraticHashingRemoveFuzzyTest -n 10000019  -p 0.5)
add_test(NAME quadraticHashingRemoveFuzzyTestP_5762684 COMMAND quadraticHashingRemoveFuzzyTest -n 100000007 -p 0.5)

set_tests_properties(quadraticHashingRemoveFuzzyTestP_29      PROPERTIES LABELS "quadratic;remove;fuzzy;small")
set_tests_properties(quadraticHashingRemoveFuzzyTestP_179     PROPERTIES LABELS "quadratic;remove;fuzzy;small")
set_tests_properties(quadraticHashingRemoveFuzzyTestP_1254    PROPERTIES LABELS "quadratic;remove;fuzzy;small")
set_tests_properties(quadraticHashingRemoveFuzzyTestP_9657    PROPERTIES LABELS "quadratic;remove;fuzzy;small")
set_tests_properties(quadraticHashingRemoveFuzzyTestP_78666   PROPERTIES LABELS "quadratic;remove;fuzzy;small")
set_tests_properties(quadraticHashingRemoveFuzzyTestP_665025  PROPERTIES LABELS "quadratic;remove;fuzzy;stress")
set_tests_properties(quadraticHashingRemoveFuzzyTestP_5762684 PROPERTIES LABELS "quadratic;remove;fuzzy;stress")


add_executable(doubleHashingRemoveFuzzyTest DoubleHashingRemoveFuzzyTest.cpp)

target_include_directories(doubleHashingRemoveFuzzyTest PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
    ${boost_multiprecision_SOURCE_DIR}/include
)

# Assuming your executable/library is named HashTableTest
target_link_libraries(doubleHashingRemoveFuzzyTest 
    PRIVATE 
        absl::hash
)
target_compile_definitions(doubleHashingRemoveFuzzyTest  PRIVATE BOOST_MP_STANDALONE)

add_test(NAME doubleHashingRemoveFuzzyTestP_29      COMMAND doubleHashingRemoveFuzzyTest -n 101       -p 0.5)
add_test(NAME doubleHashingRemoveFuzzyTestP_179     COMMAND doubleHashingRemoveFuzzyTest -n 1009      -p 0.5)
add_test(NAME doubleHashingRemoveFuzzyTestP_1254    COMMAND doubleHashingRemoveFuzzyTest -n 10007     -p 0.5)
add_test(NAME doubleHashingRemoveFuzzyTestP_9657    COMMAND doubleHashingRemoveFuzzyTest -n 100003    -p 0.5)
add_test(NAME doubleHashingRemoveFuzzyTestP_78666   COMMAND doubleHashingRemoveFuzzyTest -n 1000003   -p 0.5)
add_test(NAME doubleHashingRemoveFuzzyTestP_665025  COMMAND doubleHashingRemoveFuzzyTest -n 10000019  -p 0.5)
add_test(NAME doubleHashingRemoveFuzzyTestP_5762684 COMMAND doubleHashingRemoveFuzzyTest -n 100000007 -p 0.5)

set_tests_properties(doubleHashingRemoveFuzzyTestP_29      PROPERTIES LABELS "double;remove;fuzzy;small")
set_tests_properties(doubleHashingRemoveFuzzyTestP_179     PROPERTIES LABELS "double;remove;fuzzy;small")
set_tests_properties(doubleHashingRemoveFuzzyTestP_1254    PROPERTIES LABELS "double;remove;fuzzy;small")
set_tests_properties(doubleHashingRemoveFuzzyTestP_9657    PROPERTIES LABELS "double;remove;fuzzy;small")
set_tests_properties(doubleHashingRemoveFuzzyTestP_78666   PROPERTIES LABELS "double;remove;fuzzy;small")
set_tests_properties(doubleHashingRemoveFuzzyTestP_665025  PROPERTIES LABELS "double;remove;fuzzy;stress")
set_tests_properties(doubleHashingRemoveFuzzyTestP_5762684 PROPERTIES LABELS "double;remove;fuzzy;stress")

add_executable(robinHoodHashingRemoveFuzzyTest RobinHoodHashingRemoveFuzzyTest.cpp)

target_include_directories(robinHoodHashingRemoveFuzzyTest PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
    ${boost_multiprecision_SOURCE_DIR}/include
)

# Assuming your executable/library is named HashTableTest
target_link_libraries(robinHoodHashingRemoveFuzzyTest 
    PRIVATE 
        absl::hash
)
target_compile_definitions(robinHoodHashingRemoveFuzzyTest  PRIVATE BOOST_MP_STANDALONE)

add_test(NAME robinHoodHashingRemoveFuzzyTestP_29      COMMAND robinHoodHashingRemoveFuzzyTest -n 101       -p 0.5)
add_test(NAME robinHoodHashingRemoveFuzzyTestP_179     COMMAND robinHoodHashingRemoveFuzzyTest -n 1009      -p 0.5)
add_test(NAME robinHoodHashingRemoveFuzzyTestP_1254    COMMAND robinHoodHashingRemoveFuzzyTest -n 10007     -p 0.5)
add_test(NAME robinHoodHashingRemoveFuzzyTestP_9657    COMMAND robinHoodHashingRemoveFuzzyTest -n 100003    -p 0.5)
add_test(NAME robinHoodHashingRemoveFuzzyTestP_78666   COMMAND robinHoodHashingRemoveFuzzyTest -n 1000003   -p 0.5)
add_test(NAME robinHoodHashingRemoveFuzzyTestP_665025  COMMAND robinHoodHashingRemoveFuzzyTest -n 10000019  -p 0.5)
add_test(NAME robinHoodHashingRemoveFuzzyTestP_5762684 COMMAND robinHoodHashingRemoveFuzzyTest -n 100000007 -p 0.5)

set_tests_properties(robinHoodHashingRemoveFuzzyTestP_29      PROPERTIES LABELS "robinhood;remove;fuzzy;small")
set_tests_properties(robinHoodHashingRemoveFuzzyTestP_179     PROPERTIES LABELS "robinhood;remove;fuzzy;small")
set_tests_properties(robinHoodHashingRemoveFuzzyTestP_1254    PROPERTIES LABELS "robinhood;remove;fuzzy;small")
set_tests_properties(robinHoodHashingRemoveFuzzyTestP_9657    PROPERTIES LABELS "robinhood;remove;fuzzy;small")
set_tests_properties(robinHoodHashingRemoveFuzzyTestP_78666   PROPERTIES LABELS "robinhood;remove;fuzzy;small")
set_tests_properties(robinHoodHashingRemoveFuzzyTestP_665025  PROPERTIES LABELS "robinhood;remove;fuzzy;stress")
set_tests_properties(robinHoodHashingRemoveFuzzyTestP_5762684 PROPERTIES LABELS "robinhood;remove;fuzzy;stress")

add_executable(hopScotchHashingRemoveFuzzyTest HopScotchHashingRemoveFuzzyTest.cpp)

target_include_directories(hopScotchHashingRemoveFuzzyTest PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
    ${boost_multiprecision_SOURCE_DIR}/include
)

# Assuming your executable/library is named HashTableTest
target_link_libraries(hopScotchHashingRemoveFuzzyTest 
    PRIVATE 
        absl::hash
)
target_compile_definitions(hopScotchHashingRemoveFuzzyTest  PRIVATE BOOST_MP_STANDALONE)

add_test(NAME hopScotchHashingRemoveFuzzyTestP_29      COMMAND hopScotchHashingRemoveFuzzyTest -n 101       -p 0.5)
add_test(NAME hopScotchHashingRemoveFuzzyTestP_179     COMMAND hopScotchHashingRemoveFuzzyTest -n 1009      -p 0.5)
add_test(NAME hopScotchHashingRemoveFuzzyTestP_1254    COMMAND hopScotchHashingRemoveFuzzyTest -n 10007     -p 0.5)
add_test(NAME hopScotchHashingRemoveFuzzyTestP_9657    COMMAND hopScotchHashingRemoveFuzzyTest -n 100003    -p 0.5)
add_test(NAME hopScotchHashingRemoveFuzzyTestP_78666   COMMAND hopScotchHashingRemoveFuzzyTest -n 1000003   -p 0.5)
add_test(NAME hopScotchHashingRemoveFuzzyTestP_665025  COMMAND hopScotchHashingRemoveFuzzyTest -n 10000019  -p 0.5)
add_test(NAME hopScotchHashingRemoveFuzzyTestP_5762684 COMMAND hopScotchHashingRemoveFuzzyTest -n 100000007 -p 0.5)

set_tests_properties(hopScotchHashingRemoveFuzzyTestP_29      PROPERTIES LABELS "hopscotch;remove;fuzzy;small")
set_tests_properties(hopScotchHashingRemoveFuzzyTestP_179     PROPERTIES LABELS "hopscotch;remove;fuzzy;small")
set_tests_properties(hopScotchHashingRemoveFuzzyTestP_1254    PROPERTIES LABELS "hopscotch;remove;fuzzy;small")
set_tests_properties(hopScotchHashingRemoveFuzzyTestP_9657    PROPERTIES LABELS "hopscotch;remove;fuzzy;small")
set_tests_properties(hopScotchHashingRemoveFuzzyTestP_78666   PROPERTIES LABELS "hopscotch;remove;fuzzy;small")
set_tests_properties(hopScotchHashingRemoveFuzzyTestP_665025  PROPERTIES LABELS "hopscotch;remove;fuzzy;stress")
set_tests_properties(hopScotchHashingRemoveFuzzyTestP_5762684 PROPERTIES LABELS "hopscotch;remove;fuzzy;stress")


add_executable(cuckooHashingRemoveFuzzyTest CuckooHashingRemoveFuzzyTest.cpp)

target_include_directories(cuckooHashingRemoveFuzzyTest PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
    ${boost_multiprecision_SOURCE_DIR}/include
)

# Assuming your executable/library is named HashTableTest
target_link_libraries(cuckooHashingRemoveFuzzyTest
    PRIVATE 
        absl::hash
)
target_compile_definitions(cuckooHashingRemoveFuzzyTest PRIVATE BOOST_MP_STANDALONE)

add_test(NAME cuckooHashingRemoveFuzzyTestP_29      COMMAND cuckooHashingRemoveFuzzyTest -n 101       -p 0.5)
add_test(NAME cuckooHashingRemoveFuzzyTestP_179     COMMAND cuckooHashingRemoveFuzzyTest -n 1009      -p 0.5)
add_test(NAME cuckooHashingRemoveFuzzyTestP_1254    COMMAND cuckooHashingRemoveFuzzyTest -n 10007     -p 0.5)
add_test(NAME cuckooHashingRemoveFuzzyTestP_9657    COMMAND cuckooHashingRemoveFuzzyTest -n 100003    -p 0.5)
add_test(NAME cuckooHashingRemoveFuzzyTestP_78666   COMMAND cuckooHashingRemoveFuzzyTest -n 1000003   -p 0.5)
add_test(NAME cuckooHashingRemoveFuzzyTestP_665025  COMMAND cuckooHashingRemoveFuzzyTest -n 10000019  -p 0.5)
add_test(NAME cuckooHashingRemoveFuzzyTestP_5762684 COMMAND cuckooHashingRemoveFuzzyTest -n 100000007 -p 0.5)

set_tests_properties(cuckooHashingRemoveFuzzyTestP_29      PROPERTIES LABELS "cuckoo;remove;fuzzy;small")
set_tests_properties(cuckooHashingRemoveFuzzyTestP_179     PROPERTIES LABELS "cuckoo;remove;fuzzy;small")
set_tests_properties(cuckooHashingRemoveFuzzyTestP_1254    PROPERTIES LABELS "cuckoo;remove;fuzzy;small")
set_tests_properties(cuckooHashingRemoveFuzzyTestP_9657    PROPERTIES LABELS "cuckoo;remove;fuzzy;small")
set_tests_properties(cuckooHashingRemoveFuzzyTestP_78666   PROPERTIES LABELS "cuckoo;remove;fuzzy;small")
set_tests_properties(cuckooHashingRemoveFuzzyTestP_665025  PROPERTIES LABELS "cuckoo;remove;fuzzy;stress")
set_tests_properties(cuckooHashingRemoveFuzzyTestP_5762684 PROPERTIES LABELS "cuckoo;remove;fuzzy;stress")


add_executable(elasticHashingRemoveFuzzyTest ElasticHashingRemoveFuzzyTest.cpp)

target_include_directories(elasticHashingRemoveFuzzyTest PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
    ${boost_multiprecision_SOURCE_DIR}/include
)

target_link_libraries(elasticHashingRemoveFuzzyTest
    PRIVATE
        absl::hash
)
target_compile_definitions(elasticHashingRemoveFuzzyTest PRIVATE BOOST_MP_STANDALONE)

add_test(NAME elasticHashingRemoveFuzzyTestP_29      COMMAND elasticHashingRemoveFuzzyTest -n 101       -p 0.5)
add_test(NAME elasticHashingRemoveFuzzyTestP_179     COMMAND elasticHashingRemoveFuzzyTest -n 1009      -p 0.5)
add_test(NAME elasticHashingRemoveFuzzyTestP_1254    COMMAND elasticHashingRemoveFuzzyTest -n 10007     -p 0.5)
add_test(NAME elasticHashingRemoveFuzzyTestP_9657    COMMAND elasticHashingRemoveFuzzyTest -n 100003    -p 0.5)
add_test(NAME elasticHashingRemoveFuzzyTestP_78666   COMMAND elasticHashingRemoveFuzzyTest -n 1000003   -p 0.5)
add_test(NAME elasticHashingRemoveFuzzyTestP_665025  COMMAND elasticHashingRemoveFuzzyTest -n 10000019  -p 0.5)
add_test(NAME elasticHashingRemoveFuzzyTestP_5762684 COMMAND elasticHashingRemoveFuzzyTest -n 100000007 -p 0.5)

set_tests_properties(elasticHashingRemoveFuzzyTestP_29      PROPERTIES LABELS "elastic;remove;fuzzy;small")
set_tests_properties(elasticHashingRemoveFuzzyTestP_179     PROPERTIES LABELS "elastic;remove;fuzzy;small")
set_tests_properties(elasticHashingRemoveFuzzyTestP_1254    PROPERTIES LABELS "elastic;remove;fuzzy;small")
set_tests_properties(elasticHashingRemoveFuzzyTestP_9657    PROPERTIES LABELS "elastic;remove;fuzzy;small")
set_tests_properties(elasticHashingRemoveFuzzyTestP_78666   PROPERTIES LABELS "elastic;remove;fuzzy;small")
set_tests_properties(elasticHashingRemoveFuzzyTestP_665025  PROPERTIES LABELS "elastic;remove;fuzzy;stress")
set_tests_properties(elasticHashingRemoveFuzzyTestP_5762684 PROPERTIES LABELS "elastic;remove;fuzzy;stress")

add_executable(uniformHashingRemoveFuzzyTest UniformHashingRemoveFuzzyTest.cpp)

target_include_directories(uniformHashingRemoveFuzzyTest PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
    ${boost_multiprecision_SOURCE_DIR}/include
)

target_link_libraries(uniformHashingRemoveFuzzyTest
    PRIVATE
        absl::hash
)
target_compile_definitions(uniformHashingRemoveFuzzyTest PRIVATE BOOST_MP_STANDALONE)

add_test(NAME uniformHashingRemoveFuzzyTestP_29      COMMAND uniformHashingRemoveFuzzyTest -n 101       -p 0.5)
add_test(NAME uniformHashingRemoveFuzzyTestP_179     COMMAND uniformHashingRemoveFuzzyTest -n 1009      -p 0.5)
add_test(NAME uniformHashingRemoveFuzzyTestP_1254    COMMAND uniformHashingRemoveFuzzyTest -n 10007     -p 0.5)
add_test(NAME uniformHashingRemoveFuzzyTestP_9657    COMMAND uniformHashingRemoveFuzzyTest -n 100003    -p 0.5)
add_test(NAME uniformHashingRemoveFuzzyTestP_78666   COMMAND uniformHashingRemoveFuzzyTest -n 1000003   -p 0.5)
add_test(NAME uniformHashingRemoveFuzzyTestP_665025  COMMAND uniformHashingRemoveFuzzyTest -n 10000019  -p 0.5)
add_test(NAME uniformHashingRemoveFuzzyTestP_5762684 COMMAND uniformHashingRemoveFuzzyTest -n 100000007 -p 0.5)

set_tests_properties(uniformHashingRemoveFuzzyTestP_29      PROPERTIES LABELS "uniform;remove;fuzzy;small")
set_tests_properties(uniformHashingRemoveFuzzyTestP_179     PROPERTIES LABELS "uniform;remove;fuzzy;small")
set_tests_properties(uniformHashingRemoveFuzzyTestP_1254    PROPERTIES LABELS "uniform;remove;fuzzy;small")
set_tests_properties(uniformHashingRemoveFuzzyTestP_9657    PROPERTIES LABELS "uniform;remove;fuzzy;small")
set_tests_properties(uniformHashingRemoveFuzzyTestP_78666   PROPERTIES LABELS "uniform;remove;fuzzy;small")
set_tests_properties(uniformHashingRemoveFuzzyTestP_665025  PROPERTIES LABELS "uniform;remove;fuzzy;stress")
set_tests_properties(uniformHashingRemoveFuzzyTestP_5762684 PROPERTIES LABELS "uniform;remove;fuzzy;stress")
