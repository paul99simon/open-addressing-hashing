#pragma once

#include <array>

#include "oah_test/templates/ContainsTest.tpp"
#include "oah_test/templates/CopyAssignInplace.tpp"
#include "oah_test/templates/CopyAssignTest.tpp"
#include "oah_test/templates/CopyConstructTest.tpp"
#include "oah_test/templates/InsertTest.tpp"
#include "oah_test/templates/MoveAssignTest.tpp"
#include "oah_test/templates/MoveConstructTest.tpp"
#include "oah_test/templates/RemoveTest.tpp"
#include "oah_test/templates/SwapTest.tpp"

namespace oah_test
{
    enum class TestType : size_t
    {
        INSERT,
        CONTAINS,
        COPY_ASSIGN,
        COPY_ASSIGN_INPLACE,
        COPY_CONSTRUCT,
        MOVE_ASSIGN,
        MOVE_CONSTRUCT,
        REMOVE,
        SWAP
    };

    template<typename HashTable, typename Input>
    struct TestTypeDescriptor
    {
        TestType type;
        int(*function)(HashTable&, const Input&);
    };

    template<typename HashTable, typename Input>
    inline const std::array<TestTypeDescriptor<HashTable, Input>, 9> test_types = {{
        {TestType::INSERT,              &insertTest<HashTable, Input>},
        {TestType::CONTAINS,            &containsTest<HashTable, Input>},
        {TestType::COPY_ASSIGN,         &copyAssignTest<HashTable, Input>},
        {TestType::COPY_ASSIGN_INPLACE, &copyAssignInplaceTest<HashTable, Input>},
        {TestType::COPY_CONSTRUCT,      &copyConstructTest<HashTable, Input> },
        {TestType::MOVE_ASSIGN,         &moveAssignTest<HashTable, Input>},
        {TestType::MOVE_CONSTRUCT,      &moveConstructTest<HashTable, Input>},
        {TestType::REMOVE,              &removeTest<HashTable, Input>},
        {TestType::SWAP,                &swapTest<HashTable, Input>}
    }};
}