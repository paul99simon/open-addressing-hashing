#pragma once

#include <cstddef>
#include <concepts>

#include "oah/core/Core.hpp"
#include "oah_test/util/Input.hpp"

namespace oah_test
{
    using namespace oah;

    template<typename HashTable>
    requires is_set<HashTable>
    void fill(HashTable& table, const std::vector<typename HashTable::key_type>& keys)
    {
        using Key = HashTable::key_type;
        static constexpr size_t  npos = static_cast<size_t>(-1);

        for(size_t i = 0; i < keys.size() ; i++)
        {
            if(table.insert(keys[i]) == npos)
            {
                std::ostringstream oss;
                oss << "Inserting the " << i << "th element " << keys[i] << " failed";
                throw std::runtime_error(oss.str());
            }
        }
    }

    template<typename HashTable>
    requires is_map<HashTable>
    void fill(HashTable& table, const std::vector<std::pair<typename HashTable::key_type, typename HashTable::value_type>>& pairs)
    {
        using Key = HashTable::key_type;
        using Value = HashTable::value_type;

        static constexpr size_t  npos = static_cast<size_t>(-1);

        for(size_t i = 0; i <  pairs.size(); i++)
        {
            if(table.insert(pairs[i].first, pairs[i].second) == npos)
            {
                std::ostringstream oss;
                oss << "Inserting the " << i << "th element (" << pairs[i].first << ", " << pairs[i].second << ") failed";
                throw std::runtime_error(oss.str());
            }
        }
    }

    template<typename HashTable>
    requires is_set<HashTable>
    void remove(HashTable& table, const std::vector<typename HashTable::key_type>& keys)
    {
        using Key = HashTable::key_type;
        using Value = HashTable::value_type;

        static constexpr size_t  npos = static_cast<size_t>(-1);

        for(size_t i = 0; i <  keys.size(); i++)
        {
            if(table.insert(keys[i].first, keys[i].second) == npos)
            {
                std::ostringstream oss;
                oss << "Removing the " << i << "th element (" << keys[i].first << ", " << keys[i].second << ") failed";
                throw std::runtime_error(oss.str());
            }
        }
    }

    template<typename HashTable>
    requires is_map<HashTable>
    void remove(HashTable& table, const std::vector<typename HashTable::key_type>& keys)
    {
        using Key = HashTable::key_type;
        using Value = HashTable::value_type;

        static constexpr size_t  npos = static_cast<size_t>(-1);

        for(size_t i = 0; i <  keys.size(); i++)
        {
            if(table.remove(keys[i]) == npos)
            {
                std::ostringstream oss;
                oss << "Removing the " << i << "th element (" << keys[i].first << ", " << keys[i].second << ") failed";
                throw std::runtime_error(oss.str());
            }
        }
    }
}