#pragma once

#include <functional>
#include <type_traits>
#include <cstddef>
#include <array>

template<std::equality_comparable Key, size_t N = 1>
struct StdHashFamily
{
    using hash_type = std::hash<Key>;
    static constexpr std::size_t num_hashes = N;

    std::hash<Key> constructFunction(uint seed = 0) const
    {
        return std::hash<Key>{};
    }

    std::array<hash_type, N> constructFunctions(std::array<uint, N> seeds) const
    {
        std::array<hash_type, N> result;

        for(int i = 0; i < N ; i++)
        {
            result[i] = std::hash<Key>{};
        }

        return result;
    }
};