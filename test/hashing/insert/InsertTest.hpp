#pragma once

#include <iostream>
#include <random>
#include <optional>

#include "UniqueRandomGenerator.hpp"
#include "HashTableConcept.hpp"
#include "Progress.hpp"

struct UserInput
{
    size_t tableSize = 0;
    double loadFactor = 0.0;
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
        else
        {
            std::cerr << "Number of arguments should be 2 \n";
            return std::nullopt;
        }
    }
    catch (const std::exception& e)
    {
        std::cerr << "Invalid argument for table size " << argv[1] << " " << argv[2] << "\n";
        return std::nullopt; 
    }
}

template<typename HashTable>
requires HashTableConcept<HashTable>
int insertTest(HashTable& table, size_t numElements)
{
    using Key = HashTable::key_type;
    using Value = HashTable::value_type;

    std::random_device rd;
    UniqueRandomGenerator<Key> generator(rd());

    Progress progress(numElements);

    for(size_t i = 0 ; i < numElements ; i++)
    {
        Key key = static_cast<Key>(generator.nextKey());
        Value value = static_cast<Value>(generator.nextKey() % 2 == 0);

        try
        {
            table.insert(key, value);
        }
        catch(const std::runtime_error& e)
        {
            std::cout << "Insertion failed at element " << i << ": " << e.what() << "\n";
            return -1;
        }
        progress.update(i + 1);
    }
    progress.finish();
    return 0;
}