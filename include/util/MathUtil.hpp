#pragma once

#include <cstddef>
#include <bit>

namespace MathUtil
{
    static size_t ceil_log2(size_t n)
    {
        if(n == 0) return 0;
        if(n == 1) return 1;

        size_t log2_n = sizeof(size_t) * 8 - 1 - std::countl_zero(n);
        if(! ((n & (n - 1)) == 0) )
        {
            log2_n++;
        }

        return log2_n;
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