#pragma once

#include <cstddef>
#include <functional>
#include <type_traits>
#include <vector>

template<std::equality_comparable Key>
struct StdHashFamily
{
    using hash_type = std::hash<Key>;

    std::hash<Key> constructFunction(uint seed = 0) const
    {
        return std::hash<Key>{};
    }

    std::vector<hash_type> constructFunctions(std::vector<uint> seeds) const
    {
        size_t size = seeds.size();
        std::vector<hash_type> result;

        for(int i = 0; i < size ; i++)
        {
            result[i] = constructFunction(seeds[i]);
        }

        return result;
    }
};