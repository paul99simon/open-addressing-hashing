#pragma once

#include <iostream>
#include <random>
#include <optional>
#include <vector>
#include <algorithm>

#include "oah/core/Core.hpp"
#include "oah/util/Math.hpp"
#include "oah_test/util/NumberGenerators.hpp"

#include "oah_test/util/Progress.hpp"
#include "oah_test/util/Input.hpp"
#include "oah_test/util/TestHelpers.hpp"

namespace oah_test
{
    using namespace oah;

    template<
        typename HashTable,
        typename Input>
    requires 
        is_map<HashTable> && 
        (
            std::is_same_v<Input, FindUnitTestInput> || 
            std::is_same_v<Input, FindFuzzyTestInput>
        )
    int findTest(HashTable& table, Input input)
    {
        using Key   = typename HashTable::key_type;
        using Value = typename HashTable::value_type;
        
        Key min = static_cast<Key>(0);
        Key max = static_cast<Key>(input.size * 10);

        UniqueRandomGenerator<Key> generator(input.seed);
        std::vector<std::pair<Key, Value>> entries;
        
        std::vector<Key> keys = generator.getRandomSequence(input.size, min, max);
        
        for(size_t i = 0; i < keys.size(); i++)
        {
            entries.push_back(std::pair(keys[i], keys[i]));
        }
        
        fill(table, entries);

        size_t posTestElements = static_cast<size_t>(static_cast<double>(input.size) * input.percentage);
        std::vector<Key> pos_keys = permute(keys);
        std::cout << "Testing find() with " << posTestElements << " positive elements...\n";
        
        Progress progress{posTestElements};

        for(size_t i = 0; i < posTestElements; i++)
        {
            Key test = keys[i];
            auto result = table.find(test);
            if(!result.has_value() || result.value() != test)
            {
                std::cout << "False negative for key " << test << "\n";
                return 1;
            }
            progress.update(i + 1);
        }

        progress.finish();
        
        size_t negTestElements = static_cast<size_t>(static_cast<double>(input.size) * (1.0 - input.percentage));
        std::vector<Key> neg_keys = generator.getRandomSequence(negTestElements, min, max, keys);
        std::cout << "Testing find() with " << negTestElements << " negative elements...\n";

        progress = Progress{negTestElements};

        for(size_t i = 0; i < negTestElements ; i ++)
        {
            Key test = neg_keys[i];
            if(table.find(test).has_value())
            {
                std::cout << "False positive for key " << test << "\n";
                return 1;
            }
            progress.update(i + 1);
        }
        
        progress.finish();
        return 0;
    }
}