#pragma once

#include <cstddef>
#include <cmath>
#include <random>
#include <typeinfo>
#include <sstream>

#include "util/TypeInfo.hpp"
#include "util/UniqueRandomGenerator.hpp"
#include "tables/SetConcept.hpp"

template<typename HashTable>
requires HashSetConcept<HashTable>
void fillToLoadFactor(HashTable& table, double load_factor, size_t seed = 0)
{
    using Key = HashTable::key_type;
    static constexpr size_t  npos = static_cast<size_t>(-1);

    if(load_factor < 0.0 || load_factor > 1.0) throw std::invalid_argument("load_factor must be in [0,1]");

    size_t num_elements = static_cast<size_t>(std::ceil(load_factor * table.getCapacity()));
    UniqueRandomGenerator<Key> generator(seed);
    
    for(size_t i = 0; i < num_elements ; i++)
    {
        Key key = static_cast<Key>(generator.nextKey());
        if(table.insert(key) == npos)
        {
            std::ostringstream oss;
            oss << "Insertion of the " << i << "th element " << key << " failed";
            throw std::runtime_error(oss.str());
        }
    }
}