#pragma once

#include <iostream>
#include <random>
#include <optional>
#include <vector>

#include "oah/core/Core.hpp"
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
            std::is_same_v<Input, InsertUnitTestInput> ||
            std::is_same_v<Input, InsertFuzzyTestInput>
        )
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