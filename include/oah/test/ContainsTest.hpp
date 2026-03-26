#pragma once

#include <iostream>
#include <random>
#include <optional>
#include <vector>
#include <algorithm>

#include "oah/tables/SetConcept.hpp"

#include "oah/util/Test.hpp"
#include "oah/util/Math.hpp"
#include "oah/util/NumberGenerators.hpp"

namespace oah::test
{
    using namespace oah::test;
    using namespace oah::math;
    using namespace oah::tables;

    template<typename HashTable, typename Input>
    requires SetConcept<HashTable> && has_size_member<Input>
    int containsTest(HashTable& table, Input input)
    {
        using Key = HashTable::key_type;
        
        Key min = static_cast<Key>(0);
        Key max = static_cast<Key>(input.size * 10);

        UniqueRandomGenerator<Key> generator(input.seed);
        std::vector<Key> keys = generator.getRandomSequence(input.size, min, max);
        fill(table, keys);

        size_t posTestElemets = static_cast<size_t>(static_cast<double>(input.size) * input.percentage);
        std::vector<Key> pos_keys = permute(keys);
        std::cout << "Testing contains() with " << posTestElemets << " positive elements...\n";
        
        Progress progress{posTestElemets};

        for(size_t i = 0; i < posTestElemets; i++)
        {
            Key test = keys[i];
            if(!table.contains(test))
            {
                std::cout << "False negative for key " << test << "\n";
                return 1;
            }
            progress.update(i + 1);
        }

        progress.finish();
        
        size_t negTestElements = static_cast<size_t>(static_cast<double>(input.size) * (1.0 - input.percentage));
        std::vector<Key> neg_keys = generator.getRandomSequence(negTestElements, min, max, keys);
        std::cout << "Testing contains() with " << negTestElements << " negative elements...\n";

        progress = Progress{negTestElements};

        for(size_t i = 0; i < negTestElements ; i ++)
        {
            Key test = neg_keys[i];
            if(table.contains(test))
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