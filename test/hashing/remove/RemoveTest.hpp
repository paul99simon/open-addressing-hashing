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
int removeTest(HashTable& table, size_t numElements, double testPercentage)
{
    using Key = HashTable::key_type;

    std::random_device rd;
    UniqueRandomGenerator<Key> generator(rd());
    std::vector<Key> insertedKeys;
    std::vector<Key> removedKeys;

    std::cout << "Inserting " << numElements << " elements...\n";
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
    size_t removeTestElemets = static_cast<size_t>(static_cast<double>(numElements) * testPercentage);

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