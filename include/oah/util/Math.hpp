#pragma once

#include <optional>
#include <algorithm>
#include <cstddef>
#include <bit>
#include <random>

#include <boost/multiprecision/cpp_int.hpp>

namespace oah::math
{
    inline boost::multiprecision::cpp_int elastic_hashing_probe_complexity(size_t i, size_t j)
    {
        using boost::multiprecision::cpp_int;

        cpp_int probeComplexity = 1;

        size_t bits_i = sizeof(size_t) * 8 - std::countl_zero(i);
        size_t bits_j = sizeof(size_t) * 8 - std::countl_zero(j);
        
        if (i == 0) bits_i = 1;
        if (j == 0) bits_j = 1;

        for(int k = bits_j - 1; k >= 0; k--)
        {
            probeComplexity <<= 1;
            probeComplexity |= 1;

            probeComplexity <<= 1;
            probeComplexity |= (j >> k) & 1;
        }

        probeComplexity <<= 1;
        probeComplexity |= ((j >> (bits_j - 1)) & 1);

        probeComplexity <<= 1;

        for (int k = bits_i - 1; k >= 0; k--)
        {
            probeComplexity <<= 1;
            probeComplexity |= (i >> k) & 1;
        }

        return probeComplexity;
    }

    inline size_t ceil_div(size_t a, size_t b)
    {
        size_t q = a / b;
        if(a % b != 0)
        {
            q++;
        }
        return q;
    }

    inline size_t floor_log2(size_t n)
    {
        if(n <= 1) return 0;
        return sizeof(size_t) * 8 - 1 - std::countl_zero(n);
    }

    inline size_t ceil_log2(size_t n)
    {
        if(n <= 1) return 0;
        return sizeof(size_t) * 8 - std::countl_zero(n-1);
    }

    inline bool isPrime(size_t n)
    {
        if(n <2) return false;
        if(n== 2 || n == 3) return true;

        if(n % 2 == 0) return false;

        for(size_t i = 3; i * i < n ; i += 2)
        {
            if(n % i == 0) return false;
        }
        return true;
    }

    inline size_t nextPrime(size_t n)
    {   
        if(n < 2) return 2;
        if(n % 2 == 0) n++;
        while(!isPrime(n))
        {
            n+=2;
        }
        return n;
    }

    template<typename T>
    std::vector<T> permute(const std::vector<T>& vector, std::optional<unsigned int> seed = std::nullopt)
    {
        std::vector<T> result = vector;
        unsigned int seed_value = seed.value_or(std::random_device{}());
        std::mt19937 rng(seed_value);
        std::ranges::shuffle(result, rng);
        return result;
    }
}