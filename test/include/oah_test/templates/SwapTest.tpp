#pragma once

#include <cstddef>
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
            std::is_same_v<Input, SwapUnitTestInput> ||
            std::is_same_v<Input, SwapFuzzyTestInput>
        )
    int swapTest(HashTable& table, Input input)
    {
        using Key = typename HashTable::key_type;

        NumberGenerator generator{input.seed};
        std::vector<Key> keys1 = generator.getRandomSequence(input.size, 0, 10 * input.size);
        std::vector<Key> keys2 = generator.getRandomSequence(input.size, 0, 10 * input.size, keys1);

        HashTable table1 =
        [] (auto& input) -> HashTable
        {
            if constexpr (std::is_same_v<Input, CopyConstructUnitTestInput>)
                return HashTable(input.capacity);
            else
                return HashTable();
        }(input);
        
        HashTable table2 =
        [] (auto& input) -> HashTable
        {
            if constexpr (std::is_same_v<Input, CopyConstructUnitTestInput>)
                return HashTable(input.capacity);
            else
                return HashTable();
        }(input);

        fill(table1, keys1);
        fill(table2, keys2);

        size_t size1 = table1.size();
        size_t size2 = table2.size();

        std::swap(table1, table2);

        if (table1.size() != size2 || table2.size() != size1)
        {
            std::cout << "Swap failed: size mismatch\n";
            return 1;
        }

        for (Key key : keys1)
        {
            if (!table2.contains(key))
            {
                std::cout << "Swap failed: table2 missing key " << key << "\n";
                return 1;
            }
            if (table1.contains(key))
            {
                std::cout << "Swap failed: table1 still has key " << key << "\n";
                return 1;
            }
        }

        for (Key key : keys2)
        {
            if (!table1.contains(key))
            {
                std::cout << "Swap failed: table1 missing key " << key << "\n";
                return 1;
            }
            if (table2.contains(key))
            {
                std::cout << "Swap failed: table2 still has key " << key << "\n";
                return 1;
            }
        }

        std::cout << "Swap test passed\n";
        return 0;
    }
}
