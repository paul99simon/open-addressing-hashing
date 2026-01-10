#include <iostream>

#include "util/PrimeUtil.hpp"

bool isPrime(size_t n)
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

size_t nextPrime(size_t n)
{   
    if(n < 2) return 2;
    if(n % 2 == 0) n++;
    while(!isPrime(n))
    {
        n+=2;
    }
    return n;
}

