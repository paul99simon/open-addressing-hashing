#pragma once

#include <concepts>
#include "oah/core/Core.hpp"

#include "oah_test/test/ContainsTest.tpp"
#include "oah_test/test/CopyAssignInplace.tpp"
#include "oah_test/test/CopyAssignTest.tpp"
#include "oah_test/test/CopyConstructTest.tpp"
#include "oah_test/test/InsertTest.tpp"
#include "oah_test/test/MoveAssignTest.tpp"
#include "oah_test/test/MoveConstructTest.tpp"
#include "oah_test/test/RemoveTest.tpp"
#include "oah_test/test/SwapTest.tpp"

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


    template<typename HashTable, typename Input>
    requires is_set<HashTable> &&
    (
        std::is_same_v<Input, UnitTestInput> ||
        std::is_same_v<Input, FuzzyTestInput>
    )
    HashTable createHashTable(const Input& input)
    {
        using KeyType = typename HashTable::key_type;
        std::unique_ptr<IHashFamily<KeyType>> hash_family;
        hash_family = hash_families<KeyType>[static_cast<size_t>(input.hash_family_type)].create();
        if constexpr (std::is_same_v<Input, UnitTestInput>)
        {
            return HashTable(input.capacity, *hash_family);
        }
        else
        {
            return HashTable(*hash_family);
        }
    }

    template<typename HashTable, typename Input, TestType type>
    requires is_set<HashTable> &&
    (
        std::is_same_v<Input, UnitTestInput> ||
        std::is_same_v<Input, FuzzyTestInput>
    )
    int dispatch_test(const Input& input)
    {
        HashTable table = createHashTable<HashTable, Input>(input);
        return test_types<HashTable, Input>[static_cast<size_t>(type)].function(table, input);
    }
}