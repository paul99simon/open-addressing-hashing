#pragma once

#include <concepts>
#include "oah/core/Core.hpp"
#include "oah_test/templates/Registry.hpp"

namespace oah_test
{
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