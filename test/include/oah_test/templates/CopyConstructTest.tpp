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
        typename Input>
    requires
        is_set<HashTable> &&
        is_number_generator<NumberGenerator, typename HashTable::key_type> &&
        (
            std::is_same_v<Input, CopyConstructUnitTestInput> ||
            std::is_same_v<Input, CopyConstructFuzzyTestInput>
        )
    int copyConstructTest(HashTable& table, Input input)
    {
        using Key = typename HashTable::key_type;

        NumberGenerator generator{input.seed};
        std::vector<Key> keys = generator.getRandomSequence(input.size, 0, 10 * input.size);
        std::vector<Key> insert_keys = generator.getRandomSequence(1, 0, 10 * input.size, keys);
        std::vector<Key> remove_keys = permute(keys, input.seed);  
        
        HashTable original =
        [] (auto& input) -> HashTable
        {
            if constexpr (std::is_same_v<Input, CopyConstructUnitTestInput>)
                return HashTable(input.capacity);
            else
                return HashTable();
        }(input);
        
        fill(original, keys);
        
        // Test copy constructor
        HashTable copy = original;

        // Check size
        if (copy.size() != original.size())
        {
            std::cout << "Copy constructor failed: size mismatch\n";
            return 1;
        }

        // Check contains
        for (Key key : keys)
        {
            if (!copy.contains(key))
            {
                std::cout << "Copy constructor failed: missing key " << key << "\n";
                return 1;
            }
        }

        size_t original_pos = original.insert(insert_keys[0]);       
        size_t copy_pos     = copy.insert(insert_keys[0]);   
        
        if(copy_pos != original_pos)
        {
            std::cout << "Copy constructor failed: state of table was not fully preserved\n";
            return 1;
        }
        
        // Modify original and check copy is independent
        original.remove(remove_keys[0]);
        if (!copy.contains(remove_keys[0]))
        {
            std::cout << "Copy constructor failed: copy affected by original modification\n";
            return 1;
        }

        if (copy.size() == original.size()) {
            std::cout << "Copy constructor failed: copy size changed with original\n";
            return 1;
        }

        std::cout << "Copy constructor test passed\n";
        return 0;
    }
}