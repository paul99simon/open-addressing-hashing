#pragma once

#include <iostream>
#include <random>
#include <optional>
#include <vector>
#include <algorithm>
#include <string>
#include <cstdlib>
#include <set>

#include "concepts/SetConcept.hpp"

#include "util/RandomGenerator.hpp"
#include "util/Progress.hpp"


struct UserInput
{
    size_t n = 0;
    double testPercentage = 0.5;
};

inline std::optional<UserInput> handleUserInput(int argc, char** argv)
{
    UserInput input;

    for (int i = 1; i < argc; ++i)
    {
        std::string arg = argv[i];

        if ((arg == "--number" || arg == "-n") && i + 1 < argc)
        {
            input.n = std::stoul(argv[++i]);
        }
        else if ((arg == "--testpercentage" || arg == "-p") && i + 1 < argc)
        {
            input.testPercentage = std::stod(argv[++i]);
        }
        else
        {
            std::cerr << "Unknown or incomplete flag: " << arg << "\n";
            return std::nullopt;
        }
    }

    if (input.n == 0)
    {
        std::cerr << "number of elements to be inserted must be greater than 0\n";
        return std::nullopt;
    }
    if (input.testPercentage < 0.0 || input.testPercentage > 1.0)
    {
        std::cerr << "Test percentage must be in [0, 1]\n";
        return std::nullopt;
    }

    return input;
}

template<typename Key>
void shuffle(std::vector<Key>& vector)
{
    auto rng = std::default_random_engine{};
    std::ranges::shuffle(vector, rng);
}

template<typename HashTable>
requires HashSetConcept<HashTable>
int containsTest(HashTable& table, UserInput input)
{
    using Key = HashTable::key_type;

    RandomGenerator<Key> generator;
    std::set<Key> keys;
    std::vector<Key> keys_vec;

    Progress progress{input.n};
    std::cout << "Inserting " << input.n << " elements...\n";

    for(size_t i = 0 ; i < input.n ; i++)
    {
        Key key = static_cast<Key>(generator.nextKey());

        size_t location = table.insert(key);
        if(location == static_cast<size_t>(-1))
        {
            std::cout << "Insertion failed at element " << i << "\n";
            return -1;
        }
        if(!keys.contains(key))
        {
            keys.insert(key);
            keys_vec.push_back(key);
        }

        progress.update(i + 1);
    }

    progress.finish();

    shuffle(keys_vec);
    size_t posTestElemets = static_cast<size_t>(static_cast<double>(keys_vec.size()) * input.testPercentage);
    size_t negTestElements = static_cast<size_t>(static_cast<double>(keys_vec.size()) * (1.0 - input.testPercentage));
    
    std::cout << "Testing contains() with " << posTestElemets << " positive elements...\n";
    progress = Progress{posTestElemets};

    for(size_t i = 0; i < posTestElemets; i++)
    {
        Key test = keys_vec.back();
        keys_vec.pop_back();
        if(!table.contains(test))
        {
            std::cout << "False negative for key " << test << "\n";
            return -1;
        }
        progress.update(i + 1);
    }

    progress.finish();

    std::cout << "Testing contains() with " << negTestElements << " negative elements...\n";
    progress = Progress{negTestElements};

    for(size_t i = 0; i < negTestElements ; i ++)
    {
        
        Key test = generator.nextKey();
        while(keys.contains(test))
        {
            test = generator.nextKey();
        }
        
        if(table.contains(test))
        {
            std::cout << "False positive for key " << test << "\n";
            return -1;
        }
        progress.update(i + 1);
    }
    
    progress.finish();
    return 0;
}