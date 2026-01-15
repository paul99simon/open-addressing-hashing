#pragma once

#include <iostream>
#include <random>
#include <optional>
#include <set>
#include <vector>
#include <algorithm>

#include "concepts/SetConcept.hpp"

#include "util/UniqueRandomGenerator.hpp"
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
int removeTest(HashTable& table, UserInput input)
{
    using Key = HashTable::key_type;

    RandomGenerator<Key> generator;

    std::set<Key> keys;
    std::vector<Key> insertedKeys;
    std::vector<Key> removedKeys;

    std::cout << "Inserting " << input.n << " elements...\n";
    Progress progress(input.n);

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
            insertedKeys.push_back(key);
        }

        progress.update(i + 1);
    }
    progress.finish();

    shuffle(insertedKeys);
    size_t removeTestElemets = static_cast<size_t>(static_cast<double>(insertedKeys.size()) * input.testPercentage);

    std::cout << "Removing " << removeTestElemets << " elements...\n";    
    progress = Progress{removeTestElemets};

    for(size_t i = 0; i < removeTestElemets; i++)
    {
        Key test = insertedKeys.back();
        insertedKeys.pop_back();
        table.remove(test);
        removedKeys.push_back(test);
        progress.update(i + 1);
    }
    progress.finish();


    std::cout << "Verifiying removed elements..." << "\n"; 
    progress = Progress{removedKeys.size()};

    for(size_t i = 0; i < removedKeys.size() ; i ++)
    {
        Key test = removedKeys.back();
        removedKeys.pop_back();

        if(table.contains(test))
        {
            std::cout << "False positive for key " << test << "\n";
            return 1;
        }
        progress.update(i + 1);
    }
    progress.finish();

    std::cout << "Verifying remaining elements..." << "\n";
    progress = Progress{insertedKeys.size()};

    for(size_t i = 0 ; i < insertedKeys.size() ; i++)
    {
        Key test = insertedKeys.back();
        insertedKeys.pop_back();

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