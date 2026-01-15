#pragma once

#include <iostream>
#include <random>
#include <optional>
#include <vector>
#include <set>
#include <algorithm>

#include "concepts/MapConcept.hpp"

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
requires HashMapConcept<HashTable>
int findTest(HashTable& table, UserInput input)
{
    using Key = typename HashTable::key_type;

    RandomGenerator<Key> generator;

    std::set<Key> keys;
    std::vector<Key> keys_vec;

    std::cout << "Inserting " << input.n << " elements...\n";
    Progress progress{input.n};

    for(size_t i = 0 ; i < input.n ; i++)
    {
        Key key = static_cast<Key>(generator.nextKey());

        size_t location = table.insert(key, key);
        if(location == static_cast<size_t>(-1))
        {
            std::cout << "Insertion failed at element " << i << "\n";
            return -1;
        }
        if(!keys.contains(key))
        {
            keys_vec.push_back(key);
            keys.insert(key);
        }
        progress.update(i + 1);
    }
    progress.finish();

    shuffle(keys_vec);
    size_t posTestElemets = static_cast<size_t>(static_cast<double>(keys_vec.size()) * input.testPercentage);
    size_t negTestElemets = static_cast<size_t>(static_cast<double>(keys_vec.size()) * (1.0 - input.testPercentage));
    
    std::cout << "Testing find() with " << posTestElemets << " positive elements...\n";
    progress = Progress{posTestElemets};

    for(size_t i = 0; i < posTestElemets; i++)
    {
        Key test = keys_vec.back();
        keys_vec.pop_back();
        auto search = table.find(test);
        if(!search)
        {
            std::cout << "False negative for key " << test << "\n";
            return 1;
        }
        if(! (search.value() == test))
        {
            std::cout << "False negative for key " << test << "\n";
            return 1;
        }
        progress.update(i + 1);
    }
    progress.finish();

    std::cout << "Testing find() with " << negTestElemets << " negative elements...\n";
    progress = Progress{negTestElemets};

    for(size_t i = 0; i < negTestElemets ; i ++)
    {
        Key test = generator.nextKey();
        while(keys.contains(test))
        {
            test = generator.nextKey();
        }
        if(table.find(test))
        {
            std::cout << "False positive for key " << test << "\n";
            return 1;
        }
        progress.update(i + 1);
    }
    
    progress.finish();
    return 0;
}