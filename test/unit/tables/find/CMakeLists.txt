add_executable(linearHashingFindUnitTest LinearHashingFindUnitTest.cpp)

target_include_directories(linearHashingFindUnitTest PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
    ${boost_multiprecision_SOURCE_DIR}/include
)

target_link_libraries(linearHashingFindUnitTest
   PRIVATE
        absl::hash
)

target_compile_definitions(linearHashingFindUnitTest PRIVATE BOOST_MP_STANDALONE)

add_test(NAME linearHashingFindUnitTestP_29      COMMAND linearHashingFindUnitTest -n 101       -l 0.7 -p 0.5 -s 42)
add_test(NAME linearHashingFindUnitTestP_179     COMMAND linearHashingFindUnitTest -n 1009      -l 0.7 -p 0.5 -s 42)
add_test(NAME linearHashingFindUnitTestP_1254    COMMAND linearHashingFindUnitTest -n 10007     -l 0.7 -p 0.5 -s 42)
add_test(NAME linearHashingFindUnitTestP_9657    COMMAND linearHashingFindUnitTest -n 100003    -l 0.7 -p 0.5 -s 42)
add_test(NAME linearHashingFindUnitTestP_78666   COMMAND linearHashingFindUnitTest -n 1000003   -l 0.7 -p 0.5 -s 42)
add_test(NAME linearHashingFindUnitTestP_665025  COMMAND linearHashingFindUnitTest -n 10000019  -l 0.7 -p 0.5 -s 42)
add_test(NAME linearHashingFindUnitTestP_5762684 COMMAND linearHashingFindUnitTest -n 100000007 -l 0.7 -p 0.5 -s 42)

set_tests_properties(linearHashingFindUnitTestP_29      PROPERTIES LABELS "linear;find;unit;small")
set_tests_properties(linearHashingFindUnitTestP_179     PROPERTIES LABELS "linear;find;unit;small")
set_tests_properties(linearHashingFindUnitTestP_1254    PROPERTIES LABELS "linear;find;unit;small")
set_tests_properties(linearHashingFindUnitTestP_9657    PROPERTIES LABELS "linear;find;unit;small")
set_tests_properties(linearHashingFindUnitTestP_78666   PROPERTIES LABELS "linear;find;unit;small")
set_tests_properties(linearHashingFindUnitTestP_665025  PROPERTIES LABELS "linear;find;unit;stress")
set_tests_properties(linearHashingFindUnitTestP_5762684 PROPERTIES LABELS "linear;find;unit;stress")


add_executable(quadraticHashingFindUnitTest QuadraticHashingFindUnitTest.cpp)

target_include_directories(quadraticHashingFindUnitTest PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
    ${boost_multiprecision_SOURCE_DIR}/include
)

target_link_libraries(quadraticHashingFindUnitTest
   PRIVATE
        absl::hash
)

target_compile_definitions(quadraticHashingFindUnitTest PRIVATE BOOST_MP_STANDALONE)

target_compile_definitions(quadraticHashingFindUnitTest PRIVATE BOOST_MP_STANDALONE)

add_test(NAME quadraticHashingFindUnitTestP_29      COMMAND quadraticHashingFindUnitTest -n 101       -l 0.7 -p 0.5 -s 42)
add_test(NAME quadraticHashingFindUnitTestP_179     COMMAND quadraticHashingFindUnitTest -n 1009      -l 0.7 -p 0.5 -s 42)
add_test(NAME quadraticHashingFindUnitTestP_1254    COMMAND quadraticHashingFindUnitTest -n 10007     -l 0.7 -p 0.5 -s 42)
add_test(NAME quadraticHashingFindUnitTestP_9657    COMMAND quadraticHashingFindUnitTest -n 100003    -l 0.7 -p 0.5 -s 42)
add_test(NAME quadraticHashingFindUnitTestP_78666   COMMAND quadraticHashingFindUnitTest -n 1000003   -l 0.7 -p 0.5 -s 42)
add_test(NAME quadraticHashingFindUnitTestP_665025  COMMAND quadraticHashingFindUnitTest -n 10000019  -l 0.7 -p 0.5 -s 42)
add_test(NAME quadraticHashingFindUnitTestP_5762684 COMMAND quadraticHashingFindUnitTest -n 100000007 -l 0.7 -p 0.5 -s 42)

set_tests_properties(quadraticHashingFindUnitTestP_29      PROPERTIES LABELS "quadratic;find;unit;small")
set_tests_properties(quadraticHashingFindUnitTestP_179     PROPERTIES LABELS "quadratic;find;unit;small")
set_tests_properties(quadraticHashingFindUnitTestP_1254    PROPERTIES LABELS "quadratic;find;unit;small")
set_tests_properties(quadraticHashingFindUnitTestP_9657    PROPERTIES LABELS "quadratic;find;unit;small")
set_tests_properties(quadraticHashingFindUnitTestP_78666   PROPERTIES LABELS "quadratic;find;unit;small")
set_tests_properties(quadraticHashingFindUnitTestP_665025  PROPERTIES LABELS "quadratic;find;unit;stress")
set_tests_properties(quadraticHashingFindUnitTestP_5762684 PROPERTIES LABELS "quadratic;find;unit;stress")


add_executable(doubleHashingFindUnitTest DoubleHashingFindUnitTest.cpp)
target_include_directories(doubleHashingFindUnitTest PRIVATE
                ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
${boost_multiprecision_SOURCE_DIR}/include
                )

# Assuming your executable/library is named HashTableTest
target_link_libraries(doubleHashingFindUnitTest 
   PRIVATE 
        absl::hash
)

target_compile_definitions(doubleHashingFindUnitTest PRIVATE BOOST_MP_STANDALONE)

add_test(NAME doubleHashingFindUnitTestP_29     COMMAND doubleHashingFindUnitTest  -n 101       -l 0.7 -p 0.5 -s 42)
add_test(NAME doubleHashingFindUnitTestP_179     COMMAND doubleHashingFindUnitTest -n 1009      -l 0.7 -p 0.5 -s 42)
add_test(NAME doubleHashingFindUnitTestP_1254    COMMAND doubleHashingFindUnitTest -n 10007     -l 0.7 -p 0.5 -s 42)
add_test(NAME doubleHashingFindUnitTestP_9657    COMMAND doubleHashingFindUnitTest -n 100003    -l 0.7 -p 0.5 -s 42)
add_test(NAME doubleHashingFindUnitTestP_78666   COMMAND doubleHashingFindUnitTest -n 1000003   -l 0.7 -p 0.5 -s 42)
add_test(NAME doubleHashingFindUnitTestP_665025  COMMAND doubleHashingFindUnitTest -n 10000019  -l 0.7 -p 0.5 -s 42)
add_test(NAME doubleHashingFindUnitTestP_5762684 COMMAND doubleHashingFindUnitTest -n 100000007 -l 0.7 -p 0.5 -s 42)

set_tests_properties(doubleHashingFindUnitTestP_29      PROPERTIES LABELS "double;find;unit;small")
set_tests_properties(doubleHashingFindUnitTestP_179     PROPERTIES LABELS "double;find;unit;small")
set_tests_properties(doubleHashingFindUnitTestP_1254    PROPERTIES LABELS "double;find;unit;small")
set_tests_properties(doubleHashingFindUnitTestP_9657    PROPERTIES LABELS "double;find;unit;small")
set_tests_properties(doubleHashingFindUnitTestP_78666   PROPERTIES LABELS "double;find;unit;small")
set_tests_properties(doubleHashingFindUnitTestP_665025  PROPERTIES LABELS "double;find;unit;stress")
set_tests_properties(doubleHashingFindUnitTestP_5762684 PROPERTIES LABELS "double;find;unit;stress")


add_executable(robinHoodHashingFindUnitTest RobinHoodHashingFindUnitTest.cpp)
target_include_directories(robinHoodHashingFindUnitTest PRIVATE
                ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
${boost_multiprecision_SOURCE_DIR}/include
                )

# Assuming your executable/library is named HashTableTest
target_link_libraries(robinHoodHashingFindUnitTest 
   PRIVATE 
        absl::hash
)
target_compile_definitions(robinHoodHashingFindUnitTest PRIVATE BOOST_MP_STANDALONE)

add_test(NAME robinHoodHashingFindUnitTestP_29      COMMAND robinHoodHashingFindUnitTest -n 101       -l 0.7 -p 0.5 -s 42) 
add_test(NAME robinHoodHashingFindUnitTestP_179     COMMAND robinHoodHashingFindUnitTest -n 1009      -l 0.7 -p 0.5 -s 42)
add_test(NAME robinHoodHashingFindUnitTestP_1254    COMMAND robinHoodHashingFindUnitTest -n 10007     -l 0.7 -p 0.5 -s 42)
add_test(NAME robinHoodHashingFindUnitTestP_9657    COMMAND robinHoodHashingFindUnitTest -n 100003    -l 0.7 -p 0.5 -s 42)
add_test(NAME robinHoodHashingFindUnitTestP_78666   COMMAND robinHoodHashingFindUnitTest -n 1000003   -l 0.7 -p 0.5 -s 42)
add_test(NAME robinHoodHashingFindUnitTestP_665025  COMMAND robinHoodHashingFindUnitTest -n 10000019  -l 0.7 -p 0.5 -s 42)
add_test(NAME robinHoodHashingFindUnitTestP_5762684 COMMAND robinHoodHashingFindUnitTest -n 100000007 -l 0.7 -p 0.5 -s 42)

set_tests_properties(robinHoodHashingFindUnitTestP_29      PROPERTIES LABELS "robinhood;find;unit;small")
set_tests_properties(robinHoodHashingFindUnitTestP_179     PROPERTIES LABELS "robinhood;find;unit;small")
set_tests_properties(robinHoodHashingFindUnitTestP_1254    PROPERTIES LABELS "robinhood;find;unit;small")
set_tests_properties(robinHoodHashingFindUnitTestP_9657    PROPERTIES LABELS "robinhood;find;unit;small")
set_tests_properties(robinHoodHashingFindUnitTestP_78666   PROPERTIES LABELS "robinhood;find;unit;small")
set_tests_properties(robinHoodHashingFindUnitTestP_665025  PROPERTIES LABELS "robinhood;find;unit;stress")
set_tests_properties(robinHoodHashingFindUnitTestP_5762684 PROPERTIES LABELS "robinhood;find;unit;stress")


add_executable(hopScotchHashingFindUnitTest HopScotchHashingFindUnitTest.cpp)
target_include_directories(hopScotchHashingFindUnitTest PRIVATE
                ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
${boost_multiprecision_SOURCE_DIR}/include
                )

# Assuming your executable/library is named HashTableTest
target_link_libraries(hopScotchHashingFindUnitTest 
   PRIVATE 
        absl::hash
)
target_compile_definitions(hopScotchHashingFindUnitTest PRIVATE BOOST_MP_STANDALONE)

add_test(NAME hopScotchHashingFindUnitTestP_29      COMMAND hopScotchHashingFindUnitTest -n 101       -l 0.7 -p 0.5 -s 42) 
add_test(NAME hopScotchHashingFindUnitTestP_179     COMMAND hopScotchHashingFindUnitTest -n 1009      -l 0.7 -p 0.5 -s 42)
add_test(NAME hopScotchHashingFindUnitTestP_1254    COMMAND hopScotchHashingFindUnitTest -n 10007     -l 0.7 -p 0.5 -s 42)
add_test(NAME hopScotchHashingFindUnitTestP_9657    COMMAND hopScotchHashingFindUnitTest -n 100003    -l 0.7 -p 0.5 -s 42)
add_test(NAME hopScotchHashingFindUnitTestP_78666   COMMAND hopScotchHashingFindUnitTest -n 1000003   -l 0.7 -p 0.5 -s 42)
add_test(NAME hopScotchHashingFindUnitTestP_665025  COMMAND hopScotchHashingFindUnitTest -n 10000019  -l 0.7 -p 0.5 -s 42)
add_test(NAME hopScotchHashingFindUnitTestP_5762684 COMMAND hopScotchHashingFindUnitTest -n 100000007 -l 0.7 -p 0.5 -s 42)

set_tests_properties(hopScotchHashingFindUnitTestP_29      PROPERTIES LABELS "hopscotch;find;unit;small")
set_tests_properties(hopScotchHashingFindUnitTestP_179     PROPERTIES LABELS "hopscotch;find;unit;small")
set_tests_properties(hopScotchHashingFindUnitTestP_1254    PROPERTIES LABELS "hopscotch;find;unit;small")
set_tests_properties(hopScotchHashingFindUnitTestP_9657    PROPERTIES LABELS "hopscotch;find;unit;small")
set_tests_properties(hopScotchHashingFindUnitTestP_78666   PROPERTIES LABELS "hopscotch;find;unit;small")
set_tests_properties(hopScotchHashingFindUnitTestP_665025  PROPERTIES LABELS "hopscotch;find;unit;stress")
set_tests_properties(hopScotchHashingFindUnitTestP_5762684 PROPERTIES LABELS "hopscotch;find;unit;stress")


add_executable(cuckooHashingFindUnitTest CuckooHashingFindUnitTest.cpp)
target_include_directories(cuckooHashingFindUnitTest PRIVATE
                ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
${boost_multiprecision_SOURCE_DIR}/include
                )

# Assuming your executable/library is named HashTableTest
target_link_libraries(cuckooHashingFindUnitTest 
   PRIVATE 
        absl::hash
)
target_compile_definitions(cuckooHashingFindUnitTest PRIVATE BOOST_MP_STANDALONE)

add_test(NAME cuckooHashingFindUnitTestP_29      COMMAND cuckooHashingFindUnitTest -n 101       -l 0.7 -p 0.5 -s 42) 
add_test(NAME cuckooHashingFindUnitTestP_179     COMMAND cuckooHashingFindUnitTest -n 1009      -l 0.7 -p 0.5 -s 42)
add_test(NAME cuckooHashingFindUnitTestP_1254    COMMAND cuckooHashingFindUnitTest -n 10007     -l 0.7 -p 0.5 -s 42)
add_test(NAME cuckooHashingFindUnitTestP_9657    COMMAND cuckooHashingFindUnitTest -n 100003    -l 0.7 -p 0.5 -s 42)
add_test(NAME cuckooHashingFindUnitTestP_78666   COMMAND cuckooHashingFindUnitTest -n 1000003   -l 0.7 -p 0.5 -s 42)
add_test(NAME cuckooHashingFindUnitTestP_665025  COMMAND cuckooHashingFindUnitTest -n 10000019  -l 0.7 -p 0.5 -s 42)
add_test(NAME cuckooHashingFindUnitTestP_5762684 COMMAND cuckooHashingFindUnitTest -n 100000007 -l 0.7 -p 0.5 -s 42)

set_tests_properties(cuckooHashingFindUnitTestP_29      PROPERTIES LABELS "cuckoo;find;unit;small")
set_tests_properties(cuckooHashingFindUnitTestP_179     PROPERTIES LABELS "cuckoo;find;unit;small")
set_tests_properties(cuckooHashingFindUnitTestP_1254    PROPERTIES LABELS "cuckoo;find;unit;small")
set_tests_properties(cuckooHashingFindUnitTestP_9657    PROPERTIES LABELS "cuckoo;find;unit;small")
set_tests_properties(cuckooHashingFindUnitTestP_78666   PROPERTIES LABELS "cuckoo;find;unit;small")
set_tests_properties(cuckooHashingFindUnitTestP_665025  PROPERTIES LABELS "cuckoo;find;unit;stress")
set_tests_properties(cuckooHashingFindUnitTestP_5762684 PROPERTIES LABELS "cuckoo;find;unit;stress")


add_executable(elasticHashingFindUnitTest ElasticHashingFindUnitTest.cpp)

target_include_directories(elasticHashingFindUnitTest PRIVATE
                ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
${boost_multiprecision_SOURCE_DIR}/include
                )

target_link_libraries(elasticHashingFindUnitTest
   PRIVATE
        absl::hash
)
target_compile_definitions(elasticHashingFindUnitTest PRIVATE BOOST_MP_STANDALONE)

add_test(NAME elasticHashingFindUnitTestP_29      COMMAND elasticHashingFindUnitTest -n 101       -l 0.7 -p 0.5 -s 42)
add_test(NAME elasticHashingFindUnitTestP_179     COMMAND elasticHashingFindUnitTest -n 1009      -l 0.7 -p 0.5 -s 42)
add_test(NAME elasticHashingFindUnitTestP_1254    COMMAND elasticHashingFindUnitTest -n 10007     -l 0.7 -p 0.5 -s 42)
add_test(NAME elasticHashingFindUnitTestP_9657    COMMAND elasticHashingFindUnitTest -n 100003    -l 0.7 -p 0.5 -s 42)
add_test(NAME elasticHashingFindUnitTestP_78666   COMMAND elasticHashingFindUnitTest -n 1000003   -l 0.7 -p 0.5 -s 42)
add_test(NAME elasticHashingFindUnitTestP_665025  COMMAND elasticHashingFindUnitTest -n 10000019  -l 0.7 -p 0.5 -s 42)
add_test(NAME elasticHashingFindUnitTestP_5762684 COMMAND elasticHashingFindUnitTest -n 100000007 -l 0.7 -p 0.5 -s 42)

set_tests_properties(elasticHashingFindUnitTestP_29      PROPERTIES LABELS "elastic;find;unit;small")
set_tests_properties(elasticHashingFindUnitTestP_179     PROPERTIES LABELS "elastic;find;unit;small")
set_tests_properties(elasticHashingFindUnitTestP_1254    PROPERTIES LABELS "elastic;find;unit;small")
set_tests_properties(elasticHashingFindUnitTestP_9657    PROPERTIES LABELS "elastic;find;unit;small")
set_tests_properties(elasticHashingFindUnitTestP_78666   PROPERTIES LABELS "elastic;find;unit;small")
set_tests_properties(elasticHashingFindUnitTestP_665025  PROPERTIES LABELS "elastic;find;unit;stress")
set_tests_properties(elasticHashingFindUnitTestP_5762684 PROPERTIES LABELS "elastic;find;unit;stress")

add_executable(uniformHashingFindUnitTest UniformHashingFindUnitTest.cpp)

target_include_directories(uniformHashingFindUnitTest PRIVATE
                ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
${boost_multiprecision_SOURCE_DIR}/include
                )

target_link_libraries(uniformHashingFindUnitTest
   PRIVATE
        absl::hash
)
target_compile_definitions(uniformHashingFindUnitTest PRIVATE BOOST_MP_STANDALONE)

add_test(NAME uniformHashingFindUnitTestP_29      COMMAND uniformHashingFindUnitTest -n 101       -l 0.7 -p 0.5 -s 42)
add_test(NAME uniformHashingFindUnitTestP_179     COMMAND uniformHashingFindUnitTest -n 1009      -l 0.7 -p 0.5 -s 42)
add_test(NAME uniformHashingFindUnitTestP_1254    COMMAND uniformHashingFindUnitTest -n 10007     -l 0.7 -p 0.5 -s 42)
add_test(NAME uniformHashingFindUnitTestP_9657    COMMAND uniformHashingFindUnitTest -n 100003    -l 0.7 -p 0.5 -s 42)
add_test(NAME uniformHashingFindUnitTestP_78666   COMMAND uniformHashingFindUnitTest -n 1000003   -l 0.7 -p 0.5 -s 42)
add_test(NAME uniformHashingFindUnitTestP_665025  COMMAND uniformHashingFindUnitTest -n 10000019  -l 0.7 -p 0.5 -s 42)
add_test(NAME uniformHashingFindUnitTestP_5762684 COMMAND uniformHashingFindUnitTest -n 100000007 -l 0.7 -p 0.5 -s 42)

set_tests_properties(uniformHashingFindUnitTestP_29      PROPERTIES LABELS "uniform;find;unit;small")
set_tests_properties(uniformHashingFindUnitTestP_179     PROPERTIES LABELS "uniform;find;unit;small")
set_tests_properties(uniformHashingFindUnitTestP_1254    PROPERTIES LABELS "uniform;find;unit;small")
set_tests_properties(uniformHashingFindUnitTestP_9657    PROPERTIES LABELS "uniform;find;unit;small")
set_tests_properties(uniformHashingFindUnitTestP_78666   PROPERTIES LABELS "uniform;find;unit;small")
set_tests_properties(uniformHashingFindUnitTestP_665025  PROPERTIES LABELS "uniform;find;unit;stress")
set_tests_properties(uniformHashingFindUnitTestP_5762684 PROPERTIES LABELS "uniform;find;unit;stress")
