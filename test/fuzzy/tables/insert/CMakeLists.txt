add_executable(linearHashingInsertFuzzyTest LinearHashingInsertFuzzyTest.cpp)

target_include_directories(linearHashingInsertFuzzyTest PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
    ${boost_multiprecision_SOURCE_DIR}/include
)

target_link_libraries(linearHashingInsertFuzzyTest
    PRIVATE
        absl::hash
)
target_compile_definitions(linearHashingInsertFuzzyTest PRIVATE BOOST_MP_STANDALONE)

add_test(NAME linearHashingInsertFuzzyTestP_29      COMMAND linearHashingInsertFuzzyTest -n 101      )
add_test(NAME linearHashingInsertFuzzyTestP_179     COMMAND linearHashingInsertFuzzyTest -n 1009     )
add_test(NAME linearHashingInsertFuzzyTestP_1254    COMMAND linearHashingInsertFuzzyTest -n 10007    )
add_test(NAME linearHashingInsertFuzzyTestP_9657    COMMAND linearHashingInsertFuzzyTest -n 100003   )
add_test(NAME linearHashingInsertFuzzyTestP_78666   COMMAND linearHashingInsertFuzzyTest -n 1000003  )
add_test(NAME linearHashingInsertFuzzyTestP_665025  COMMAND linearHashingInsertFuzzyTest -n 10000019 )
add_test(NAME linearHashingInsertFuzzyTestP_5762684 COMMAND linearHashingInsertFuzzyTest -n 100000007)

set_tests_properties(linearHashingInsertFuzzyTestP_29      PROPERTIES LABELS "linear;insert;fuzzy;small")
set_tests_properties(linearHashingInsertFuzzyTestP_179     PROPERTIES LABELS "linear;insert;fuzzy;small")
set_tests_properties(linearHashingInsertFuzzyTestP_1254    PROPERTIES LABELS "linear;insert;fuzzy;small")
set_tests_properties(linearHashingInsertFuzzyTestP_9657    PROPERTIES LABELS "linear;insert;fuzzy;small")
set_tests_properties(linearHashingInsertFuzzyTestP_78666   PROPERTIES LABELS "linear;insert;fuzzy;small")
set_tests_properties(linearHashingInsertFuzzyTestP_665025  PROPERTIES LABELS "linear;insert;fuzzy;stress")
set_tests_properties(linearHashingInsertFuzzyTestP_5762684 PROPERTIES LABELS "linear;insert;fuzzy;stress")


add_executable(quadraticHashingInsertFuzzyTest QuadraticHashingInsertFuzzyTest.cpp)

target_include_directories(quadraticHashingInsertFuzzyTest PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
    ${boost_multiprecision_SOURCE_DIR}/include
)

target_link_libraries(quadraticHashingInsertFuzzyTest
    PRIVATE
        absl::hash
)
target_compile_definitions(quadraticHashingInsertFuzzyTest PRIVATE BOOST_MP_STANDALONE)

add_test(NAME quadraticHashingInsertFuzzyTestP_29      COMMAND quadraticHashingInsertFuzzyTest -n 101       )
add_test(NAME quadraticHashingInsertFuzzyTestP_179     COMMAND quadraticHashingInsertFuzzyTest -n 1009      )
add_test(NAME quadraticHashingInsertFuzzyTestP_1254    COMMAND quadraticHashingInsertFuzzyTest -n 10007     )
add_test(NAME quadraticHashingInsertFuzzyTestP_9657    COMMAND quadraticHashingInsertFuzzyTest -n 100003    )
add_test(NAME quadraticHashingInsertFuzzyTestP_78666   COMMAND quadraticHashingInsertFuzzyTest -n 1000003   )
add_test(NAME quadraticHashingInsertFuzzyTestP_665025  COMMAND quadraticHashingInsertFuzzyTest -n 10000019  )
add_test(NAME quadraticHashingInsertFuzzyTestP_5762684 COMMAND quadraticHashingInsertFuzzyTest -n 100000007 )

set_tests_properties(quadraticHashingInsertFuzzyTestP_29      PROPERTIES LABELS "quadratic;insert;fuzzy;small")
set_tests_properties(quadraticHashingInsertFuzzyTestP_179     PROPERTIES LABELS "quadratic;insert;fuzzy;small")
set_tests_properties(quadraticHashingInsertFuzzyTestP_1254    PROPERTIES LABELS "quadratic;insert;fuzzy;small")
set_tests_properties(quadraticHashingInsertFuzzyTestP_9657    PROPERTIES LABELS "quadratic;insert;fuzzy;small")
set_tests_properties(quadraticHashingInsertFuzzyTestP_78666   PROPERTIES LABELS "quadratic;insert;fuzzy;small")
set_tests_properties(quadraticHashingInsertFuzzyTestP_665025  PROPERTIES LABELS "quadratic;insert;fuzzy;stress")
set_tests_properties(quadraticHashingInsertFuzzyTestP_5762684 PROPERTIES LABELS "quadratic;insert;fuzzy;stress")


add_executable(doubleHashingInsertFuzzyTest DoubleHashingInsertFuzzyTest.cpp)

target_include_directories(doubleHashingInsertFuzzyTest PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
    ${boost_multiprecision_SOURCE_DIR}/include
)

# Assuming your executable/library is named HashTableTest
target_link_libraries(doubleHashingInsertFuzzyTest 
    PRIVATE 
        absl::hash
)
target_compile_definitions(doubleHashingInsertFuzzyTest  PRIVATE BOOST_MP_STANDALONE)

add_test(NAME doubleHashingInsertFuzzyTestP_29      COMMAND doubleHashingInsertFuzzyTest -n 101       )
add_test(NAME doubleHashingInsertFuzzyTestP_179     COMMAND doubleHashingInsertFuzzyTest -n 1009      )
add_test(NAME doubleHashingInsertFuzzyTestP_1254    COMMAND doubleHashingInsertFuzzyTest -n 10007     )
add_test(NAME doubleHashingInsertFuzzyTestP_9657    COMMAND doubleHashingInsertFuzzyTest -n 100003    )
add_test(NAME doubleHashingInsertFuzzyTestP_78666   COMMAND doubleHashingInsertFuzzyTest -n 1000003   )
add_test(NAME doubleHashingInsertFuzzyTestP_665025  COMMAND doubleHashingInsertFuzzyTest -n 10000019  )
add_test(NAME doubleHashingInsertFuzzyTestP_5762684 COMMAND doubleHashingInsertFuzzyTest -n 100000007 )

set_tests_properties(doubleHashingInsertFuzzyTestP_29      PROPERTIES LABELS "double;insert;fuzzy;small")
set_tests_properties(doubleHashingInsertFuzzyTestP_179     PROPERTIES LABELS "double;insert;fuzzy;small")
set_tests_properties(doubleHashingInsertFuzzyTestP_1254    PROPERTIES LABELS "double;insert;fuzzy;small")
set_tests_properties(doubleHashingInsertFuzzyTestP_9657    PROPERTIES LABELS "double;insert;fuzzy;small")
set_tests_properties(doubleHashingInsertFuzzyTestP_78666   PROPERTIES LABELS "double;insert;fuzzy;small")
set_tests_properties(doubleHashingInsertFuzzyTestP_665025  PROPERTIES LABELS "double;insert;fuzzy;stress")
set_tests_properties(doubleHashingInsertFuzzyTestP_5762684 PROPERTIES LABELS "double;insert;fuzzy;stress")

add_executable(robinHoodHashingInsertFuzzyTest RobinHoodHashingInsertFuzzyTest.cpp)

target_include_directories(robinHoodHashingInsertFuzzyTest PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
    ${boost_multiprecision_SOURCE_DIR}/include
)

# Assuming your executable/library is named HashTableTest
target_link_libraries(robinHoodHashingInsertFuzzyTest 
    PRIVATE 
        absl::hash
)
target_compile_definitions(robinHoodHashingInsertFuzzyTest  PRIVATE BOOST_MP_STANDALONE)

add_test(NAME robinHoodHashingInsertFuzzyTestP_29      COMMAND robinHoodHashingInsertFuzzyTest -n 101       )
add_test(NAME robinHoodHashingInsertFuzzyTestP_179     COMMAND robinHoodHashingInsertFuzzyTest -n 1009      )
add_test(NAME robinHoodHashingInsertFuzzyTestP_1254    COMMAND robinHoodHashingInsertFuzzyTest -n 10007     )
add_test(NAME robinHoodHashingInsertFuzzyTestP_9657    COMMAND robinHoodHashingInsertFuzzyTest -n 100003    )
add_test(NAME robinHoodHashingInsertFuzzyTestP_78666   COMMAND robinHoodHashingInsertFuzzyTest -n 1000003   )
add_test(NAME robinHoodHashingInsertFuzzyTestP_665025  COMMAND robinHoodHashingInsertFuzzyTest -n 10000019  )
add_test(NAME robinHoodHashingInsertFuzzyTestP_5762684 COMMAND robinHoodHashingInsertFuzzyTest -n 100000007 )

set_tests_properties(robinHoodHashingInsertFuzzyTestP_29      PROPERTIES LABELS "robinhood;insert;fuzzy;small")
set_tests_properties(robinHoodHashingInsertFuzzyTestP_179     PROPERTIES LABELS "robinhood;insert;fuzzy;small")
set_tests_properties(robinHoodHashingInsertFuzzyTestP_1254    PROPERTIES LABELS "robinhood;insert;fuzzy;small")
set_tests_properties(robinHoodHashingInsertFuzzyTestP_9657    PROPERTIES LABELS "robinhood;insert;fuzzy;small")
set_tests_properties(robinHoodHashingInsertFuzzyTestP_78666   PROPERTIES LABELS "robinhood;insert;fuzzy;small")
set_tests_properties(robinHoodHashingInsertFuzzyTestP_665025  PROPERTIES LABELS "robinhood;insert;fuzzy;stress")
set_tests_properties(robinHoodHashingInsertFuzzyTestP_5762684 PROPERTIES LABELS "robinhood;insert;fuzzy;stress")


add_executable(hopScotchHashingInsertFuzzyTest HopScotchHashingInsertFuzzyTest.cpp)

target_include_directories(hopScotchHashingInsertFuzzyTest PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
    ${boost_multiprecision_SOURCE_DIR}/include
)

# Assuming your executable/library is named HashTableTest
target_link_libraries(hopScotchHashingInsertFuzzyTest 
    PRIVATE 
        absl::hash
)
target_compile_definitions(hopScotchHashingInsertFuzzyTest  PRIVATE BOOST_MP_STANDALONE)

add_test(NAME hopScotchHashingInsertFuzzyTestP_29      COMMAND hopScotchHashingInsertFuzzyTest -n 101       )
add_test(NAME hopScotchHashingInsertFuzzyTestP_179     COMMAND hopScotchHashingInsertFuzzyTest -n 1009      )
add_test(NAME hopScotchHashingInsertFuzzyTestP_1254    COMMAND hopScotchHashingInsertFuzzyTest -n 10007     )
add_test(NAME hopScotchHashingInsertFuzzyTestP_9657    COMMAND hopScotchHashingInsertFuzzyTest -n 100003    )
add_test(NAME hopScotchHashingInsertFuzzyTestP_78666   COMMAND hopScotchHashingInsertFuzzyTest -n 1000003   )
add_test(NAME hopScotchHashingInsertFuzzyTestP_665025  COMMAND hopScotchHashingInsertFuzzyTest -n 10000019  )
add_test(NAME hopScotchHashingInsertFuzzyTestP_5762684 COMMAND hopScotchHashingInsertFuzzyTest -n 100000007 )

set_tests_properties(hopScotchHashingInsertFuzzyTestP_29      PROPERTIES LABELS "hopscotch;insert;fuzzy;small")
set_tests_properties(hopScotchHashingInsertFuzzyTestP_179     PROPERTIES LABELS "hopscotch;insert;fuzzy;small")
set_tests_properties(hopScotchHashingInsertFuzzyTestP_1254    PROPERTIES LABELS "hopscotch;insert;fuzzy;small")
set_tests_properties(hopScotchHashingInsertFuzzyTestP_9657    PROPERTIES LABELS "hopscotch;insert;fuzzy;small")
set_tests_properties(hopScotchHashingInsertFuzzyTestP_78666   PROPERTIES LABELS "hopscotch;insert;fuzzy;small")
set_tests_properties(hopScotchHashingInsertFuzzyTestP_665025  PROPERTIES LABELS "hopscotch;insert;fuzzy;stress")
set_tests_properties(hopScotchHashingInsertFuzzyTestP_5762684 PROPERTIES LABELS "hopscotch;insert;fuzzy;stress")

add_executable(cuckooHashingInsertFuzzyTest CuckooHashingInsertFuzzyTest.cpp)

target_include_directories(cuckooHashingInsertFuzzyTest PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
    ${boost_multiprecision_SOURCE_DIR}/include
)

# Assuming your executable/library is named HashTableTest
target_link_libraries(cuckooHashingInsertFuzzyTest 
    PRIVATE 
        absl::hash
)
target_compile_definitions(cuckooHashingInsertFuzzyTest  PRIVATE BOOST_MP_STANDALONE)

add_test(NAME cuckooHashingInsertFuzzyTestP_29      COMMAND cuckooHashingInsertFuzzyTest -n 101       )
add_test(NAME cuckooHashingInsertFuzzyTestP_179     COMMAND cuckooHashingInsertFuzzyTest -n 1009      )
add_test(NAME cuckooHashingInsertFuzzyTestP_1254    COMMAND cuckooHashingInsertFuzzyTest -n 10007     )
add_test(NAME cuckooHashingInsertFuzzyTestP_9657    COMMAND cuckooHashingInsertFuzzyTest -n 100003    )
add_test(NAME cuckooHashingInsertFuzzyTestP_78666   COMMAND cuckooHashingInsertFuzzyTest -n 1000003   )
add_test(NAME cuckooHashingInsertFuzzyTestP_665025  COMMAND cuckooHashingInsertFuzzyTest -n 10000019  )
add_test(NAME cuckooHashingInsertFuzzyTestP_5762684 COMMAND cuckooHashingInsertFuzzyTest -n 100000007 )

set_tests_properties(cuckooHashingInsertFuzzyTestP_29      PROPERTIES LABELS "cuckoo;insert;fuzzy;small")
set_tests_properties(cuckooHashingInsertFuzzyTestP_179     PROPERTIES LABELS "cuckoo;insert;fuzzy;small")
set_tests_properties(cuckooHashingInsertFuzzyTestP_1254    PROPERTIES LABELS "cuckoo;insert;fuzzy;small")
set_tests_properties(cuckooHashingInsertFuzzyTestP_9657    PROPERTIES LABELS "cuckoo;insert;fuzzy;small")
set_tests_properties(cuckooHashingInsertFuzzyTestP_78666   PROPERTIES LABELS "cuckoo;insert;fuzzy;small")
set_tests_properties(cuckooHashingInsertFuzzyTestP_665025  PROPERTIES LABELS "cuckoo;insert;fuzzy;stress")
set_tests_properties(cuckooHashingInsertFuzzyTestP_5762684 PROPERTIES LABELS "cuckoo;insert;fuzzy;stress")


add_executable(elasticHashingInsertFuzzyTest ElasticHashingInsertFuzzyTest.cpp)

target_include_directories(elasticHashingInsertFuzzyTest PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
    ${boost_multiprecision_SOURCE_DIR}/include
)

target_link_libraries(elasticHashingInsertFuzzyTest
    PRIVATE
        absl::hash
)
target_compile_definitions(elasticHashingInsertFuzzyTest PRIVATE BOOST_MP_STANDALONE)

add_test(NAME elasticHashingInsertFuzzyTestP_29      COMMAND elasticHashingInsertFuzzyTest -n 101       )
add_test(NAME elasticHashingInsertFuzzyTestP_179     COMMAND elasticHashingInsertFuzzyTest -n 1009      )
add_test(NAME elasticHashingInsertFuzzyTestP_1254    COMMAND elasticHashingInsertFuzzyTest -n 10007     )
add_test(NAME elasticHashingInsertFuzzyTestP_9657    COMMAND elasticHashingInsertFuzzyTest -n 100003    )
add_test(NAME elasticHashingInsertFuzzyTestP_78666   COMMAND elasticHashingInsertFuzzyTest -n 1000003   )
add_test(NAME elasticHashingInsertFuzzyTestP_665025  COMMAND elasticHashingInsertFuzzyTest -n 10000019  )
add_test(NAME elasticHashingInsertFuzzyTestP_5762684 COMMAND elasticHashingInsertFuzzyTest -n 100000007 )

set_tests_properties(elasticHashingInsertFuzzyTestP_29      PROPERTIES LABELS "elastic;insert;fuzzy;small")
set_tests_properties(elasticHashingInsertFuzzyTestP_179     PROPERTIES LABELS "elastic;insert;fuzzy;small")
set_tests_properties(elasticHashingInsertFuzzyTestP_1254    PROPERTIES LABELS "elastic;insert;fuzzy;small")
set_tests_properties(elasticHashingInsertFuzzyTestP_9657    PROPERTIES LABELS "elastic;insert;fuzzy;small")
set_tests_properties(elasticHashingInsertFuzzyTestP_78666   PROPERTIES LABELS "elastic;insert;fuzzy;small")
set_tests_properties(elasticHashingInsertFuzzyTestP_665025  PROPERTIES LABELS "elastic;insert;fuzzy;stress")
set_tests_properties(elasticHashingInsertFuzzyTestP_5762684 PROPERTIES LABELS "elastic;insert;fuzzy;stress")

add_executable(uniformHashingInsertFuzzyTest UniformHashingInsertFuzzyTest.cpp)

target_include_directories(uniformHashingInsertFuzzyTest PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
    ${boost_multiprecision_SOURCE_DIR}/include
)

target_link_libraries(uniformHashingInsertFuzzyTest
    PRIVATE
        absl::hash
)
target_compile_definitions(uniformHashingInsertFuzzyTest PRIVATE BOOST_MP_STANDALONE)

add_test(NAME uniformHashingInsertFuzzyTestP_29      COMMAND uniformHashingInsertFuzzyTest -n 101       )
add_test(NAME uniformHashingInsertFuzzyTestP_179     COMMAND uniformHashingInsertFuzzyTest -n 1009      )
add_test(NAME uniformHashingInsertFuzzyTestP_1254    COMMAND uniformHashingInsertFuzzyTest -n 10007     )
add_test(NAME uniformHashingInsertFuzzyTestP_9657    COMMAND uniformHashingInsertFuzzyTest -n 100003    )
add_test(NAME uniformHashingInsertFuzzyTestP_78666   COMMAND uniformHashingInsertFuzzyTest -n 1000003   )
add_test(NAME uniformHashingInsertFuzzyTestP_665025  COMMAND uniformHashingInsertFuzzyTest -n 10000019  )
add_test(NAME uniformHashingInsertFuzzyTestP_5762684 COMMAND uniformHashingInsertFuzzyTest -n 100000007 )

set_tests_properties(uniformHashingInsertFuzzyTestP_29      PROPERTIES LABELS "uniform;insert;fuzzy;small")
set_tests_properties(uniformHashingInsertFuzzyTestP_179     PROPERTIES LABELS "uniform;insert;fuzzy;small")
set_tests_properties(uniformHashingInsertFuzzyTestP_1254    PROPERTIES LABELS "uniform;insert;fuzzy;small")
set_tests_properties(uniformHashingInsertFuzzyTestP_9657    PROPERTIES LABELS "uniform;insert;fuzzy;small")
set_tests_properties(uniformHashingInsertFuzzyTestP_78666   PROPERTIES LABELS "uniform;insert;fuzzy;small")
set_tests_properties(uniformHashingInsertFuzzyTestP_665025  PROPERTIES LABELS "uniform;insert;fuzzy;stress")
set_tests_properties(uniformHashingInsertFuzzyTestP_5762684 PROPERTIES LABELS "uniform;insert;fuzzy;stress")
