#pragma once

#include <algorithm>
#include <cstddef>
#include <bit>

namespace MathUtil
{
    static size_t floor_log2(size_t n)
    {
        if(n <= 1) return 0;
        return sizeof(size_t) * 8 - 1 - std::countl_zero(n);
    }

    static size_t ceil_log2(size_t n)
    {
        if(n <= 1) return 0;
        return sizeof(size_t) * 8 - std::countl_zero(n-1);
    }

    static bool isPrime(size_t n)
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

    static size_t nextPrime(size_t n)
    {   
        if(n < 2) return 2;
        if(n % 2 == 0) n++;
        while(!isPrime(n))
        {
            n+=2;
        }
        return n;
    }
}