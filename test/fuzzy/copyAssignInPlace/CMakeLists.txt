set(TESTS
    linearHashingCopyAssignInPlaceFuzzyTest
    quadraticHashingCopyAssignInPlaceFuzzyTest
    doubleHashingCopyAssignInPlaceFuzzyTest
    robinHoodHashingCopyAssignInPlaceFuzzyTest
    hopScotchHashingCopyAssignInPlaceFuzzyTest
    cuckooHashingCopyAssignInPlaceFuzzyTest
    elasticHashingCopyAssignInPlaceFuzzyTest
    
)

set(CAPACITIES
    B7  128        small
    P10 1024       small
    P14 16384      small
    P17 131072     small
    P20 1048576    stress
    B27 134217728  stress
    P30 1073741824 stress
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
        add_test(NAME ${FULL_TEST_NAME} COMMAND ${test} -n ${CAP_VALUE} -f ${SELECTED_HASH_FAMILY})
        string(REPLACE "HashingCopyAssignInPlaceFuzzyTest" "" algoLabel ${test})
        set_tests_properties(${FULL_TEST_NAME} PROPERTIES
            LABELS "${algoLabel};copyAssignInPlace;fuzzy;${CAP_LABEL};${NAME_SUFFIX}"
        )
    endforeach()
endforeach()