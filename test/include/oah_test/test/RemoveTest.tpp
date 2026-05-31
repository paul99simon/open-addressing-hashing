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
        is_set<HashTable> &&
        (
            std::is_same_v<Input, UnitTestInput> ||
            std::is_same_v<Input, FuzzyTestInput>
        )
    int removeTest(HashTable& table, const Input& input)
    {
        using Key = HashTable::key_type;

        Key min = static_cast<Key>(0);
        Key max = static_cast<Key>(input.size * 10);

        UniqueRandomGenerator<Key> generator(input.seed);
        std::vector<Key> keys = generator.getRandomSequence(input.size, min, max);
        fill(table, keys);

        size_t removeTestElemets = static_cast<size_t>(static_cast<double>(input.size) * input.percentage.value());
        std::vector<Key> inserted_keys = permute(keys);
        std::vector<Key> removed_keys;

        std::cout << "Removing " << removeTestElemets << " elements...\n";    
        
        Progress progress{removeTestElemets};

        for(size_t i = 0; i < removeTestElemets; i++)
        {
            Key test = inserted_keys.front();
            inserted_keys.erase(inserted_keys.begin());
            
            table.remove(test);
            removed_keys.push_back(test);

            progress.update(i + 1);
        }
        progress.finish();

        std::cout << "Verifying removed elements..." << "\n"; 
        progress = Progress{removed_keys.size()};

        for(size_t i = 0; i < removed_keys.size() ; i ++)
        {
            Key test = removed_keys[i];

            if(table.contains(test))
            {
                std::cout << "False positive for key " << test << "\n";
                return 1;
            }
            progress.update(i + 1);
        }
        progress.finish();

        std::cout << "Verifying remaining elements..." << "\n";
        progress = Progress{inserted_keys.size()};

        for(size_t i = 0 ; i < inserted_keys.size() ; i++)
        {
            Key test = inserted_keys[i];
            if(!table.contains(test))
            {
                std::cout << "False negative for key " << test << "\n";
                return 1;
            }
            progress.update(i + 1);
        }   
        
        progress.finish();
        return 0;
    }
}