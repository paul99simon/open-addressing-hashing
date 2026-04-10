set(TESTS
    linearHashingCopyConstructUnitTest
    quadraticHashingCopyConstructUnitTest
    doubleHashingCopyConstructUnitTest
    robinHoodHashingCopyConstructUnitTest
    hopScotchHashingCopyConstructUnitTest
    cuckooHashingCopyConstructUnitTest
    elasticHashingCopyConstructUnitTest
    uniformHashingCopyConstructUnitTest
)

set(CAPACITIES
    P29      101       small
    P179     1009      small
    P1254    10007     small
    P9657    100003    small
    P78666   1000003   stress
    P665025  10000019  stress
    P5762684 100000007 stress
)

list(LENGTH CAPACITIES CAP_LEN)
math(EXPR STOP_INDEX "${CAP_LEN} - 1")

foreach(test ${TESTS})
    string(SUBSTRING ${test} 0 1 FIRST_LETTER)
    string(TOUPPER ${FIRST_LETTER} FIRST_LETTER_UC)
    string(SUBSTRING ${test} 1 -1 REMAINDER)
    set(SOURCE_FILE "${FIRST_LETTER_UC}${REMAINDER}.cpp")
    
    add_executable(${test} ${SOURCE_FILE})
    target_link_libraries(${test} PRIVATE
        oah::tables
        oah::test
    )

    foreach(I RANGE 0 ${STOP_INDEX} 3)
        list(GET CAPACITIES ${I} NAME_SUFFIX)
        math(EXPR VAL_IDX "${I} + 1")
        math(EXPR TYPE_IDX "${I} + 2")
        list(GET CAPACITIES ${VAL_IDX} CAP_VALUE)
        list(GET CAPACITIES ${TYPE_IDX} CAP_LABEL)

        set(FULL_TEST_NAME "${test}_${NAME_SUFFIX}")
        add_test(NAME ${FULL_TEST_NAME} COMMAND ${test} -c ${CAP_VALUE} -l 0.7 -s 42)
        string(REPLACE "HashingCopyConstructorUnitTest" "" algoLabel ${test})
        set_tests_properties(${FULL_TEST_NAME} PROPERTIES 
            LABELS "${algoLabel};copyConstruct;unit;${CAP_LABEL};${NAME_SUFFIX}"
        )
    endforeach()
endforeach()
