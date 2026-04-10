#pragma once

#include <cstddef>
#include <vector>
#include <type_traits>
#include <concepts>
#include <chrono>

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
            std::is_same_v<Input, CopyAssignUnitTestInput> ||
            std::is_same_v<Input, CopyAssignFuzzyTestInput>
        )
    int copyAssignTest(HashTable& table, Input input)
    {
        using Key = typename HashTable::key_type;

        NumberGenerator generator{input.seed};
        std::vector<Key> keys           = generator.getRandomSequence(input.size, 0, 10 * input.size);
        std::vector<Key> insert_keys    = generator.getRandomSequence(1, 0, 10 * input.size, keys);
        std::vector<Key> remove_keys    = permute(keys, input.seed);

        HashTable original =
        [] (auto& input) -> HashTable
        {
            if constexpr (std::is_same_v<Input, CopyConstructUnitTestInput>)
                return HashTable(input.capacity);
            else
                return HashTable();
        }(input);

        // Assuming HashTable original and vector<Key> keys exist
        auto start = std::chrono::steady_clock::now();

        fill(original, keys);

        auto end = std::chrono::steady_clock::now();
        std::chrono::duration<double> elapsed = end - start;

        std::cout << "fill() took " << elapsed.count() << " seconds\n";
        std::cout << "original capacity: " << original.capacity() << std::endl;
        std::cout << "original Size: " << original.size() << std::endl;

        HashTable copy =
        [] (auto& input) -> HashTable
        {
            if constexpr (std::is_same_v<Input, CopyConstructUnitTestInput>)
                return HashTable(input.capacity);
            else
                return HashTable();
        }(input);
        
        copy.insert(insert_keys[0]);


        auto start2 = std::chrono::steady_clock::now();

        copy = original;

        auto end2 = std::chrono::steady_clock::now();
        std::chrono::duration<double> elapsed2= end2 - start2;

        std::cout << "copyAssign took " << elapsed2.count() << " seconds\n";
        
        if (copy.size() != original.size())
        {
            std::cout << "Copy assignment failed: size mismatch\n";
            return 1;
        }

        for (Key key : keys)
        {
            if (!copy.contains(key))
            {
                std::cout << "Copy assignment failed: missing key " << key << "\n";
                return 1;
            }
        }

        if (copy.contains(insert_keys[0]))
        {
            std::cout << "Copy assignment failed: old key still present\n";
            return 1;
        }

        original.remove(remove_keys[0]);
        if (!copy.contains(remove_keys[0]))
        {
            std::cout << "Copy assignment failed: copy affected by original modification\n";
            return 1;
        }

        if (copy.size() == original.size())
        {
            std::cout << "Copy assignment failed: copy size changed with original\n";
            return 1;
        }

        std::cout << "Copy assignment test passed\n";
        return 0;
    }
}
