#pragma once

#include <algorithm>

#include "oah/resizeStrategies/ResizeStrategyConcept.hpp"

namespace oah::resize_strategies
{
    template<size_t MIN_CAPACITY, size_t Half = 20, size_t Double = 70>
    struct DoubleAtHalfAtPrime
    {
        private:
        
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

        public:
            
            static ResizeNeeds needsResize(size_t m, size_t n)
            {
                if(m * 100 / n >= Double) return ResizeNeeds::INCREASE;
                if(n == MIN_CAPACITY) return ResizeNeeds::NO_NEED;
                if(m * 100 / n <= Half) return ResizeNeeds::DECREASE;
                return ResizeNeeds::NO_NEED;
            }

            static size_t increase(size_t n)
            {
                return nextPrime(2 * n);
            }

            static size_t decrease(size_t n)
            {
                return nextPrime(n / 2);
            }
    };
}