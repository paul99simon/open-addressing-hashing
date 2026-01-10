#pragma once

#include <iostream>
#include <random>
#include <optional>
#include <vector>
#include <algorithm>

#include "concepts/SetConcept.hpp"

#include "util/UniqueRandomGenerator.hpp"
#include "util/Progress.hpp"

struct UserInput
{
    size_t tableSize = 0;
    double loadFactor = 0.0;
    double testPercentage = 0.5;
    uint seed = 0;
};

inline std::optional<UserInput> handleUserInput(int argc, char** argv)
{
    UserInput input;

    for (int i = 1; i < argc; ++i)
    {
        std::string arg = argv[i];

        if ((arg == "--number" || arg == "-n") && i + 1 < argc)
        {
            input.tableSize = std::stoul(argv[++i]);
        }
        else if ((arg == "--loadfactor" || arg == "-l") && i + 1 < argc)
        {
            input.loadFactor = std::stod(argv[++i]);
        }
        else if ((arg == "--testpercentage" || arg == "-p") && i + 1 < argc)
        {
            input.testPercentage = std::stod(argv[++i]);
        }
        else if ((arg == "--seed" || arg == "-s") && i + 1 < argc)
        {
            input.seed = std::stoul(argv[++i]);
        }
        else
        {
            std::cerr << "Unknown or incomplete flag: " << arg << "\n";
            return std::nullopt;
        }
    }

    if (input.tableSize == 0)
    {
        std::cerr << "Table size must be greater than 0\n";
        return std::nullopt;
    }

    if (input.loadFactor <= 0.0 || input.loadFactor >= 1.0)
    {
        std::cerr << "Load factor must be in (0, 1)\n";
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

    uint seed = 0;

    if(input.seed == 0)
    {
        std::random_device rd;
        seed = rd();
    }
    else
    {
        seed = input.seed;
    }
    UniqueRandomGenerator<Key> generator(seed);
    std::vector<Key> insertedKeys;
    std::vector<Key> removedKeys;

    size_t numElements = static_cast<size_t>(static_cast<double>(input.tableSize) * input.loadFactor) + 1;
    std::cout << "Inserting " << numElements << " elements with seed " << seed << "...\n";
    Progress progress(numElements);

    for(size_t i = 0 ; i < numElements ; i++)
    {
        Key key = static_cast<Key>(generator.nextKey());

        try
        {
            table.insert(key);
            insertedKeys.push_back(key);
            progress.update(i + 1);
        }
        catch(const std::runtime_error& e)
        {
            std::cout << "Insertion failed at element " << i << ": " << e.what() << "\n";
            return -1;
        }
    }
    progress.finish();

    shuffle(insertedKeys);
    size_t removeTestElemets = static_cast<size_t>(static_cast<double>(numElements) * input.testPercentage);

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