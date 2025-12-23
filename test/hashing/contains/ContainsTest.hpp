#pragma once

#include <iostream>
#include <random>
#include <optional>
#include <vector>
#include <algorithm>

#include "UniqueRandomGenerator.hpp"
#include "HashTableConcept.hpp"
#include "Progress.hpp"

struct UserInput
{
    size_t tableSize = 0;
    double loadFactor = 0.0;
    double testPercentage = 0.5;
};

inline std::optional<UserInput> handleUserInput(int argc, char** argv)
{
    try
    {
        if(argc == 3)
        {
            size_t tableSize = std::stoul(argv[1]);
            double loadFactor = std::stod(argv[2]);
            
            if (loadFactor <= 0.0 || loadFactor >= 1.0)
            {
                std::cerr << "Load factor must be in (0, 1)\n";
                return std::nullopt;
            }
            return UserInput{tableSize, loadFactor};
        }
        else if(argc == 4)
        {
            size_t tableSize = std::stoul(argv[1]);
            double loadFactor = std::stod(argv[2]);
            double testPercentage = std::stod(argv[3]);
            
            if (loadFactor <= 0.0 || loadFactor >= 1.0)
            {
                std::cerr << "Load factor must be in (0, 1)\n";
                return std::nullopt;
            }
            if (testPercentage < 0.0 || testPercentage > 1.0)
            {
                std::cerr << "testPercentage must be in [0, 1]\n";
                return std::nullopt;
            }
            return UserInput{tableSize, loadFactor, testPercentage};
        }
        else
        {
            std::cerr << "Number of arguments should be 2 or 3 \n";
            return std::nullopt;
        }
    }
    catch (const std::exception& e)
    {
        std::cerr << "Invalid argument for table size " << argv[1] << " " << argv[2] << "\n";
        return std::nullopt; 
    }
}

template<typename Key>
void shuffle(std::vector<Key>& vector)
{
    auto rng = std::default_random_engine{};
    std::ranges::shuffle(vector, rng);
}

template<typename HashTable>
requires HashTableConcept<HashTable>
int containsTest(HashTable& table, size_t numElements, double testPercentage)
{
    using Key = HashTable::key_type;
    using Value = HashTable::value_type;

    std::random_device rd;
    UniqueRandomGenerator<Key> generator(rd());
    std::vector<Key> keys;

    Progress progress{numElements};
    std::cout << "Inserting " << numElements << " elements...\n";

    for(size_t i = 0 ; i < numElements ; i++)
    {
        Key key = static_cast<Key>(generator.nextKey());

        try
        {
            table.insert(key);
            keys.push_back(key);
            progress.update(i + 1);
        }

        catch(const std::runtime_error& e)
        {
            std::cout << "Insertion failed at element " << i << ": " << e.what() << "\n";
            return -1;
        }
    }

    progress.finish();

    shuffle(keys);
    size_t posTestElemets = static_cast<size_t>(static_cast<double>(numElements) * testPercentage);
    size_t negTestElements = static_cast<size_t>(static_cast<double>(numElements) * (1.0 - testPercentage));
    
    std::cout << "Testing contains() with " << posTestElemets << " positive elements...\n";
    progress = Progress{posTestElemets};

    for(size_t i = 0; i < posTestElemets; i++)
    {
        Key test = keys.back();
        keys.pop_back();
        if(!table.contains(test))
        {
            std::cout << "False negative for key " << test << "\n";
            return 1;
        }
        progress.update(i + 1);
    }

    progress.finish();

    std::cout << "Testing contains() with " << negTestElements << " negative elements...\n";
    progress = Progress{negTestElements};

    for(size_t i = 0; i < negTestElements ; i ++)
    {
        Key test = generator.nextKey();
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