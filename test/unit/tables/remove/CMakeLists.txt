add_executable(linearHashingRemoveUnitTest LinearHashingRemoveUnitTest.cpp)

target_include_directories(linearHashingRemoveUnitTest PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
    ${boost_multiprecision_SOURCE_DIR}/include
)

target_link_libraries(linearHashingRemoveUnitTest
    PRIVATE
        absl::hash
)
target_compile_definitions(linearHashingRemoveUnitTest PRIVATE BOOST_MP_STANDALONE)

add_test(NAME linearHashingRemoveUnitTestP_29      COMMAND linearHashingRemoveUnitTest -n 101       -l 0.7 -p 0.5 -s 42)
add_test(NAME linearHashingRemoveUnitTestP_179     COMMAND linearHashingRemoveUnitTest -n 1009      -l 0.7 -p 0.5 -s 42)
add_test(NAME linearHashingRemoveUnitTestP_1254    COMMAND linearHashingRemoveUnitTest -n 10007     -l 0.7 -p 0.5 -s 42)
add_test(NAME linearHashingRemoveUnitTestP_9657    COMMAND linearHashingRemoveUnitTest -n 100003    -l 0.7 -p 0.5 -s 42)
add_test(NAME linearHashingRemoveUnitTestP_78666   COMMAND linearHashingRemoveUnitTest -n 1000003   -l 0.7 -p 0.5 -s 42)
add_test(NAME linearHashingRemoveUnitTestP_665025  COMMAND linearHashingRemoveUnitTest -n 10000019  -l 0.7 -p 0.5 -s 42)
add_test(NAME linearHashingRemoveUnitTestP_5762684 COMMAND linearHashingRemoveUnitTest -n 100000007 -l 0.7 -p 0.5 -s 42)

set_tests_properties(linearHashingRemoveUnitTestP_29      PROPERTIES LABELS "linear;remove;unit;small")
set_tests_properties(linearHashingRemoveUnitTestP_179     PROPERTIES LABELS "linear;remove;unit;small")
set_tests_properties(linearHashingRemoveUnitTestP_1254    PROPERTIES LABELS "linear;remove;unit;small")
set_tests_properties(linearHashingRemoveUnitTestP_9657    PROPERTIES LABELS "linear;remove;unit;small")
set_tests_properties(linearHashingRemoveUnitTestP_78666   PROPERTIES LABELS "linear;remove;unit;small")
set_tests_properties(linearHashingRemoveUnitTestP_665025  PROPERTIES LABELS "linear;remove;unit;stress")
set_tests_properties(linearHashingRemoveUnitTestP_5762684 PROPERTIES LABELS "linear;remove;unit;stress")


add_executable(quadraticHashingRemoveUnitTest QuadraticHashingRemoveUnitTest.cpp)

target_include_directories(quadraticHashingRemoveUnitTest PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
    ${boost_multiprecision_SOURCE_DIR}/include
)

target_link_libraries(quadraticHashingRemoveUnitTest
    PRIVATE
        absl::hash
)
target_compile_definitions(quadraticHashingRemoveUnitTest PRIVATE BOOST_MP_STANDALONE)

add_test(NAME quadraticHashingRemoveUnitTestP_29      COMMAND quadraticHashingRemoveUnitTest -n 101       -l 0.7 -p 0.5 -s 42)
add_test(NAME quadraticHashingRemoveUnitTestP_179     COMMAND quadraticHashingRemoveUnitTest -n 1009      -l 0.7 -p 0.5 -s 42)
add_test(NAME quadraticHashingRemoveUnitTestP_1254    COMMAND quadraticHashingRemoveUnitTest -n 10007     -l 0.7 -p 0.5 -s 42)
add_test(NAME quadraticHashingRemoveUnitTestP_9657    COMMAND quadraticHashingRemoveUnitTest -n 100003    -l 0.7 -p 0.5 -s 42)
add_test(NAME quadraticHashingRemoveUnitTestP_78666   COMMAND quadraticHashingRemoveUnitTest -n 1000003   -l 0.7 -p 0.5 -s 42)
add_test(NAME quadraticHashingRemoveUnitTestP_665025  COMMAND quadraticHashingRemoveUnitTest -n 10000019  -l 0.7 -p 0.5 -s 42)
add_test(NAME quadraticHashingRemoveUnitTestP_5762684 COMMAND quadraticHashingRemoveUnitTest -n 100000007 -l 0.7 -p 0.5 -s 42)

set_tests_properties(quadraticHashingRemoveUnitTestP_29      PROPERTIES LABELS "quadratic;remove;unit;small")
set_tests_properties(quadraticHashingRemoveUnitTestP_179     PROPERTIES LABELS "quadratic;remove;unit;small")
set_tests_properties(quadraticHashingRemoveUnitTestP_1254    PROPERTIES LABELS "quadratic;remove;unit;small")
set_tests_properties(quadraticHashingRemoveUnitTestP_9657    PROPERTIES LABELS "quadratic;remove;unit;small")
set_tests_properties(quadraticHashingRemoveUnitTestP_78666   PROPERTIES LABELS "quadratic;remove;unit;small")
set_tests_properties(quadraticHashingRemoveUnitTestP_665025  PROPERTIES LABELS "quadratic;remove;unit;stress")
set_tests_properties(quadraticHashingRemoveUnitTestP_5762684 PROPERTIES LABELS "quadratic;remove;unit;stress")


add_executable(doubleHashingRemoveUnitTest DoubleHashingRemoveUnitTest.cpp)

target_include_directories(doubleHashingRemoveUnitTest PRIVATE
                ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
${boost_multiprecision_SOURCE_DIR}/include
                )

# Assuming your executable/library is named HashTableTest
target_link_libraries(doubleHashingRemoveUnitTest 
    PRIVATE 
        absl::hash
)
target_compile_definitions(doubleHashingRemoveUnitTest  PRIVATE BOOST_MP_STANDALONE)

add_test(NAME doubleHashingRemoveUnitTestP_29      COMMAND doubleHashingRemoveUnitTest -n 101       -l 0.7 -p 0.5 -s 42)
add_test(NAME doubleHashingRemoveUnitTestP_179     COMMAND doubleHashingRemoveUnitTest -n 1009      -l 0.7 -p 0.5 -s 42)
add_test(NAME doubleHashingRemoveUnitTestP_1254    COMMAND doubleHashingRemoveUnitTest -n 10007     -l 0.7 -p 0.5 -s 42)
add_test(NAME doubleHashingRemoveUnitTestP_9657    COMMAND doubleHashingRemoveUnitTest -n 100003    -l 0.7 -p 0.5 -s 42)
add_test(NAME doubleHashingRemoveUnitTestP_78666   COMMAND doubleHashingRemoveUnitTest -n 1000003   -l 0.7 -p 0.5 -s 42)
add_test(NAME doubleHashingRemoveUnitTestP_665025  COMMAND doubleHashingRemoveUnitTest -n 10000019  -l 0.7 -p 0.5 -s 42)
add_test(NAME doubleHashingRemoveUnitTestP_5762684 COMMAND doubleHashingRemoveUnitTest -n 100000007 -l 0.7 -p 0.5 -s 42)

set_tests_properties(doubleHashingRemoveUnitTestP_29      PROPERTIES LABELS "double;remove;unit;small")
set_tests_properties(doubleHashingRemoveUnitTestP_179     PROPERTIES LABELS "double;remove;unit;small")
set_tests_properties(doubleHashingRemoveUnitTestP_1254    PROPERTIES LABELS "double;remove;unit;small")
set_tests_properties(doubleHashingRemoveUnitTestP_9657    PROPERTIES LABELS "double;remove;unit;small")
set_tests_properties(doubleHashingRemoveUnitTestP_78666   PROPERTIES LABELS "double;remove;unit;small")
set_tests_properties(doubleHashingRemoveUnitTestP_665025  PROPERTIES LABELS "double;remove;unit;stress")
set_tests_properties(doubleHashingRemoveUnitTestP_5762684 PROPERTIES LABELS "double;remove;unit;stress")


add_executable(robinHoodHashingRemoveUnitTest RobinHoodHashingRemoveUnitTest.cpp)

target_include_directories(robinHoodHashingRemoveUnitTest PRIVATE
                ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
${boost_multiprecision_SOURCE_DIR}/include
                )

# Assuming your executable/library is named HashTableTest
target_link_libraries(robinHoodHashingRemoveUnitTest 
    PRIVATE 
        absl::hash
)
target_compile_definitions(robinHoodHashingRemoveUnitTest  PRIVATE BOOST_MP_STANDALONE)

add_test(NAME robinHoodHashingRemoveUnitTestP_29      COMMAND robinHoodHashingRemoveUnitTest -n 101       -l 0.7 -p 0.5 -s 42)
add_test(NAME robinHoodHashingRemoveUnitTestP_179     COMMAND robinHoodHashingRemoveUnitTest -n 1009      -l 0.7 -p 0.5 -s 42)
add_test(NAME robinHoodHashingRemoveUnitTestP_1254    COMMAND robinHoodHashingRemoveUnitTest -n 10007     -l 0.7 -p 0.5 -s 42)
add_test(NAME robinHoodHashingRemoveUnitTestP_9657    COMMAND robinHoodHashingRemoveUnitTest -n 100003    -l 0.7 -p 0.5 -s 42)
add_test(NAME robinHoodHashingRemoveUnitTestP_78666   COMMAND robinHoodHashingRemoveUnitTest -n 1000003   -l 0.7 -p 0.5 -s 42)
add_test(NAME robinHoodHashingRemoveUnitTestP_665025  COMMAND robinHoodHashingRemoveUnitTest -n 10000019  -l 0.7 -p 0.5 -s 42)
add_test(NAME robinHoodHashingRemoveUnitTestP_5762684 COMMAND robinHoodHashingRemoveUnitTest -n 100000007 -l 0.7 -p 0.5 -s 42)

set_tests_properties(robinHoodHashingRemoveUnitTestP_29      PROPERTIES LABELS "robinhood;remove;unit;small")
set_tests_properties(robinHoodHashingRemoveUnitTestP_179     PROPERTIES LABELS "robinhood;remove;unit;small")
set_tests_properties(robinHoodHashingRemoveUnitTestP_1254    PROPERTIES LABELS "robinhood;remove;unit;small")
set_tests_properties(robinHoodHashingRemoveUnitTestP_9657    PROPERTIES LABELS "robinhood;remove;unit;small")
set_tests_properties(robinHoodHashingRemoveUnitTestP_78666   PROPERTIES LABELS "robinhood;remove;unit;small")
set_tests_properties(robinHoodHashingRemoveUnitTestP_665025  PROPERTIES LABELS "robinhood;remove;unit;stress")
set_tests_properties(robinHoodHashingRemoveUnitTestP_5762684 PROPERTIES LABELS "robinhood;remove;unit;stress")


add_executable(hopScotchHashingRemoveUnitTest HopScotchHashingRemoveUnitTest.cpp)

target_include_directories(hopScotchHashingRemoveUnitTest PRIVATE
                ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
${boost_multiprecision_SOURCE_DIR}/include
                )

# Assuming your executable/library is named HashTableTest
target_link_libraries(hopScotchHashingRemoveUnitTest 
    PRIVATE 
        absl::hash
)
target_compile_definitions(hopScotchHashingRemoveUnitTest  PRIVATE BOOST_MP_STANDALONE)

add_test(NAME hopScotchHashingRemoveUnitTestP_29      COMMAND hopScotchHashingRemoveUnitTest -n 101       -l 0.7 -p 0.5 -s 42)
add_test(NAME hopScotchHashingRemoveUnitTestP_179     COMMAND hopScotchHashingRemoveUnitTest -n 1009      -l 0.7 -p 0.5 -s 42)
add_test(NAME hopScotchHashingRemoveUnitTestP_1254    COMMAND hopScotchHashingRemoveUnitTest -n 10007     -l 0.7 -p 0.5 -s 42)
add_test(NAME hopScotchHashingRemoveUnitTestP_9657    COMMAND hopScotchHashingRemoveUnitTest -n 100003    -l 0.7 -p 0.5 -s 42)
add_test(NAME hopScotchHashingRemoveUnitTestP_78666   COMMAND hopScotchHashingRemoveUnitTest -n 1000003   -l 0.7 -p 0.5 -s 42)
add_test(NAME hopScotchHashingRemoveUnitTestP_665025  COMMAND hopScotchHashingRemoveUnitTest -n 10000019  -l 0.7 -p 0.5 -s 42)
add_test(NAME hopScotchHashingRemoveUnitTestP_5762684 COMMAND hopScotchHashingRemoveUnitTest -n 100000007 -l 0.7 -p 0.5 -s 42)

set_tests_properties(hopScotchHashingRemoveUnitTestP_29      PROPERTIES LABELS "hopscotch;remove;unit;small")
set_tests_properties(hopScotchHashingRemoveUnitTestP_179     PROPERTIES LABELS "hopscotch;remove;unit;small")
set_tests_properties(hopScotchHashingRemoveUnitTestP_1254    PROPERTIES LABELS "hopscotch;remove;unit;small")
set_tests_properties(hopScotchHashingRemoveUnitTestP_9657    PROPERTIES LABELS "hopscotch;remove;unit;small")
set_tests_properties(hopScotchHashingRemoveUnitTestP_78666   PROPERTIES LABELS "hopscotch;remove;unit;small")
set_tests_properties(hopScotchHashingRemoveUnitTestP_665025  PROPERTIES LABELS "hopscotch;remove;unit;stress")
set_tests_properties(hopScotchHashingRemoveUnitTestP_5762684 PROPERTIES LABELS "hopscotch;remove;unit;stress")


add_executable(cuckooHashingRemoveUnitTest CuckooHashingRemoveUnitTest.cpp)

target_include_directories(cuckooHashingRemoveUnitTest PRIVATE
                ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
${boost_multiprecision_SOURCE_DIR}/include
                )

# Assuming your executable/library is named HashTableTest
target_link_libraries(cuckooHashingRemoveUnitTest
    PRIVATE 
        absl::hash
)
target_compile_definitions(cuckooHashingRemoveUnitTest PRIVATE BOOST_MP_STANDALONE)

add_test(NAME cuckooHashingRemoveUnitTestP_29      COMMAND cuckooHashingRemoveUnitTest -n 101       -l 0.7 -p 0.5 -s 42)
add_test(NAME cuckooHashingRemoveUnitTestP_179     COMMAND cuckooHashingRemoveUnitTest -n 1009      -l 0.7 -p 0.5 -s 42)
add_test(NAME cuckooHashingRemoveUnitTestP_1254    COMMAND cuckooHashingRemoveUnitTest -n 10007     -l 0.7 -p 0.5 -s 42)
add_test(NAME cuckooHashingRemoveUnitTestP_9657    COMMAND cuckooHashingRemoveUnitTest -n 100003    -l 0.7 -p 0.5 -s 42)
add_test(NAME cuckooHashingRemoveUnitTestP_78666   COMMAND cuckooHashingRemoveUnitTest -n 1000003   -l 0.7 -p 0.5 -s 42)
add_test(NAME cuckooHashingRemoveUnitTestP_665025  COMMAND cuckooHashingRemoveUnitTest -n 10000019  -l 0.7 -p 0.5 -s 42)
add_test(NAME cuckooHashingRemoveUnitTestP_5762684 COMMAND cuckooHashingRemoveUnitTest -n 100000007 -l 0.7 -p 0.5 -s 42)

set_tests_properties(cuckooHashingRemoveUnitTestP_29      PROPERTIES LABELS "cuckoo;remove;unit;small")
set_tests_properties(cuckooHashingRemoveUnitTestP_179     PROPERTIES LABELS "cuckoo;remove;unit;small")
set_tests_properties(cuckooHashingRemoveUnitTestP_1254    PROPERTIES LABELS "cuckoo;remove;unit;small")
set_tests_properties(cuckooHashingRemoveUnitTestP_9657    PROPERTIES LABELS "cuckoo;remove;unit;small")
set_tests_properties(cuckooHashingRemoveUnitTestP_78666   PROPERTIES LABELS "cuckoo;remove;unit;small")
set_tests_properties(cuckooHashingRemoveUnitTestP_665025  PROPERTIES LABELS "cuckoo;remove;unit;stress")
set_tests_properties(cuckooHashingRemoveUnitTestP_5762684 PROPERTIES LABELS "cuckoo;remove;unit;stress")


add_executable(elasticHashingRemoveUnitTest ElasticHashingRemoveUnitTest.cpp)

target_include_directories(elasticHashingRemoveUnitTest PRIVATE
                ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
${boost_multiprecision_SOURCE_DIR}/include
                )

target_link_libraries(elasticHashingRemoveUnitTest
    PRIVATE
        absl::hash
)
target_compile_definitions(elasticHashingRemoveUnitTest PRIVATE BOOST_MP_STANDALONE)

add_test(NAME elasticHashingRemoveUnitTestP_29      COMMAND elasticHashingRemoveUnitTest -n 101       -l 0.7 -p 0.5 -s 42)
add_test(NAME elasticHashingRemoveUnitTestP_179     COMMAND elasticHashingRemoveUnitTest -n 1009      -l 0.7 -p 0.5 -s 42)
add_test(NAME elasticHashingRemoveUnitTestP_1254    COMMAND elasticHashingRemoveUnitTest -n 10007     -l 0.7 -p 0.5 -s 42)
add_test(NAME elasticHashingRemoveUnitTestP_9657    COMMAND elasticHashingRemoveUnitTest -n 100003    -l 0.7 -p 0.5 -s 42)
add_test(NAME elasticHashingRemoveUnitTestP_78666   COMMAND elasticHashingRemoveUnitTest -n 1000003   -l 0.7 -p 0.5 -s 42)
add_test(NAME elasticHashingRemoveUnitTestP_665025  COMMAND elasticHashingRemoveUnitTest -n 10000019  -l 0.7 -p 0.5 -s 42)
add_test(NAME elasticHashingRemoveUnitTestP_5762684 COMMAND elasticHashingRemoveUnitTest -n 100000007 -l 0.7 -p 0.5 -s 42)

set_tests_properties(elasticHashingRemoveUnitTestP_29      PROPERTIES LABELS "elastic;remove;unit;small")
set_tests_properties(elasticHashingRemoveUnitTestP_179     PROPERTIES LABELS "elastic;remove;unit;small")
set_tests_properties(elasticHashingRemoveUnitTestP_1254    PROPERTIES LABELS "elastic;remove;unit;small")
set_tests_properties(elasticHashingRemoveUnitTestP_9657    PROPERTIES LABELS "elastic;remove;unit;small")
set_tests_properties(elasticHashingRemoveUnitTestP_78666   PROPERTIES LABELS "elastic;remove;unit;small")
set_tests_properties(elasticHashingRemoveUnitTestP_665025  PROPERTIES LABELS "elastic;remove;unit;stress")
set_tests_properties(elasticHashingRemoveUnitTestP_5762684 PROPERTIES LABELS "elastic;remove;unit;stress")

add_executable(uniformHashingRemoveUnitTest UniformHashingRemoveUnitTest.cpp)

target_include_directories(uniformHashingRemoveUnitTest PRIVATE
                ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
${boost_multiprecision_SOURCE_DIR}/include
                )

target_link_libraries(uniformHashingRemoveUnitTest
    PRIVATE
        absl::hash
)
target_compile_definitions(uniformHashingRemoveUnitTest PRIVATE BOOST_MP_STANDALONE)

add_test(NAME uniformHashingRemoveUnitTestP_29      COMMAND uniformHashingRemoveUnitTest -n 101       -l 0.7 -p 0.5 -s 42)
add_test(NAME uniformHashingRemoveUnitTestP_179     COMMAND uniformHashingRemoveUnitTest -n 1009      -l 0.7 -p 0.5 -s 42)
add_test(NAME uniformHashingRemoveUnitTestP_1254    COMMAND uniformHashingRemoveUnitTest -n 10007     -l 0.7 -p 0.5 -s 42)
add_test(NAME uniformHashingRemoveUnitTestP_9657    COMMAND uniformHashingRemoveUnitTest -n 100003    -l 0.7 -p 0.5 -s 42)
add_test(NAME uniformHashingRemoveUnitTestP_78666   COMMAND uniformHashingRemoveUnitTest -n 1000003   -l 0.7 -p 0.5 -s 42)
add_test(NAME uniformHashingRemoveUnitTestP_665025  COMMAND uniformHashingRemoveUnitTest -n 10000019  -l 0.7 -p 0.5 -s 42)
add_test(NAME uniformHashingRemoveUnitTestP_5762684 COMMAND uniformHashingRemoveUnitTest -n 100000007 -l 0.7 -p 0.5 -s 42)

set_tests_properties(uniformHashingRemoveUnitTestP_29      PROPERTIES LABELS "uniform;remove;unit;small")
set_tests_properties(uniformHashingRemoveUnitTestP_179     PROPERTIES LABELS "uniform;remove;unit;small")
set_tests_properties(uniformHashingRemoveUnitTestP_1254    PROPERTIES LABELS "uniform;remove;unit;small")
set_tests_properties(uniformHashingRemoveUnitTestP_9657    PROPERTIES LABELS "uniform;remove;unit;small")
set_tests_properties(uniformHashingRemoveUnitTestP_78666   PROPERTIES LABELS "uniform;remove;unit;small")
set_tests_properties(uniformHashingRemoveUnitTestP_665025  PROPERTIES LABELS "uniform;remove;unit;stress")
set_tests_properties(uniformHashingRemoveUnitTestP_5762684 PROPERTIES LABELS "uniform;remove;unit;stress")
