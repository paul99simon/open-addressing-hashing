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
        typename Input
    >
    requires
        is_set<HashTable> &&
        (
            std::is_same_v<Input, UnitTestInput> ||
            std::is_same_v<Input, FuzzyTestInput>
        )
    int moveConstructTest(HashTable& table, const Input& input)
    {
        using Key = typename HashTable::key_type;

        UniqueRandomGenerator<Key> generator{input.seed};
        std::vector<Key> keys = generator.getRandomSequence(input.size, 0, 10 * input.size);

        HashTable original =
        [] (auto& input) -> HashTable
        {
            if constexpr (std::is_same_v<Input, UnitTestInput>)
                return HashTable(input.capacity);
            else
                return HashTable();
        }(input);
        
        fill(original, keys);
        
        size_t original_size = original.size();
        HashTable moved = std::move(original);

        if (moved.size() != original_size)
        {
            std::cout << "Move constructor failed: size mismatch\n";
            return 1;
        }

        for (Key key : keys)
        {
            if (!moved.contains(key))
            {
                std::cout << "Move constructor failed: missing key " << key << "\n";
                return 1;
            }
        }

        if (original.size() != 0)
        {
            std::cout << "Move constructor failed: original not emptied\n";
            return 1;
        }

        std::cout << "Move constructor test passed\n";
        return 0;
    }
}
