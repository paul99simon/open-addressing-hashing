#pragma once

#include <cstddef>
#include <utility>
#include <vector>
#include <type_traits>
#include <concepts>

#include "oah/core/Core.hpp"
#include "oah_test/util/NumberGenerators.hpp"
#include "oah/util/Math.hpp"

#include "oah_test/util/Progress.hpp"
#include "oah_test/util/Input.hpp"
#include "oah_test/util/TestHelpers.hpp"

namespace oah_test
{
    using namespace oah;

    template<
        typename HashTable,
        typename NumberGenerator,
        typename Input
    >
    requires
        is_set<HashTable> &&
        is_number_generator<NumberGenerator, typename HashTable::key_type> &&
        (
            std::is_same_v<Input, MoveAssignUnitTestInput> ||
            std::is_same_v<Input, MoveAssignFuzzyTestInput>
        )
    int moveAssignTest(HashTable& table, Input input)
    {
        using Key = typename HashTable::key_type;

        NumberGenerator generator{input.seed};
        std::vector<Key> keys        = generator.getRandomSequence(input.size, 0, 10 * input.size);
        std::vector<Key> insert_keys = generator.getRandomSequence(1, 0, 10 * input.size, keys);

        HashTable original =
        [] (auto& input) -> HashTable
        {
            if constexpr (std::is_same_v<Input, CopyConstructUnitTestInput>)
                return HashTable(input.capacity);
            else
                return HashTable();
        }(input);
        
        fill(original, keys);

        size_t original_size = original.size();

        HashTable moved =
        [] (auto& input) -> HashTable
        {
            if constexpr (std::is_same_v<Input, CopyConstructUnitTestInput>)
                return HashTable(input.capacity);
            else
                return HashTable();
        }(input);

        moved.insert(insert_keys[0]);
        moved = std::move(original);

        if (moved.size() != original_size)
        {
            std::cout << "Move assignment failed: size mismatch\n";
            return 1;
        }

        for (Key key : keys)
        {
            if (!moved.contains(key))
            {
                std::cout << "Move assignment failed: missing key " << key << "\n";
                return 1;
            }
        }

        if (moved.contains(insert_keys[0]))
        {
            std::cout << "Move assignment failed: old key still present\n";
            return 1;
        }

        std::cout << "Move assignment test passed\n";
        return 0;
    }
}
