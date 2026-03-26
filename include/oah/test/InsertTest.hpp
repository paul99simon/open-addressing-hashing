#pragma once

#include <iostream>
#include <random>
#include <optional>
#include <vector>

#include "oah/tables/SetConcept.hpp"

#include "oah/util/Test.hpp"
#include "oah/util/NumberGenerators.hpp"

namespace oah::test
{
    using namespace oah::test;

    template<typename HashTable, typename Input>
    requires SetConcept<HashTable> && has_size_member<Input>
    int insertTest(HashTable& table, Input input)
    {
        static constexpr size_t  npos = static_cast<size_t>(-1);
        
        using Key = HashTable::key_type;
        
        Key min = static_cast<Key>(0);
        Key max = static_cast<Key>(input.size * 10);

        UniqueRandomGenerator<Key> generator(input.seed);
        std::vector<Key> keys = generator.getRandomSequence(input.size, min, max);

        Progress progress{keys.size()};
        
        for(size_t i = 0; i < keys.size() ; i++)
        {
            if(table.insert(keys[i]) == npos)
            {
                std::cout << "Insertion of the " << i << "th element " << keys[i] << " failed";
                return 1;
            }
            progress.update(i + 1);
        }

        progress.finish();
        return 0;
    }
}