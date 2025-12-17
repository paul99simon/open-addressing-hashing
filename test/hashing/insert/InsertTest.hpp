#pragma once

#include <iostream>
#include <random>

#include "UniqueRandomGenerator.hpp"
#include "HashTableConcept.hpp"


template<typename HashTable, typename Key, typename Value>
requires HashTableConcept<HashTable, Key, Value>
int testInsert(HashTable& table, size_t numElements)
{
    std::random_device rd;
    UniqueRandomGenerator<Key> generator(rd());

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
    }
    return 0;
}
