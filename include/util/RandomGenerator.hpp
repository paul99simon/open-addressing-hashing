#pragma once

#include <concepts>
#include <random>
#include <limits>
#include <type_traits>

#include "concepts/NumericConcept.hpp"

template<typename T>
requires Numeric<T>
class RandomGenerator
{
    protected:
        std::mt19937 engine;

    using DistributionType = std::conditional_t<
        std::integral<T>,
        std::uniform_int_distribution<T>,
        std::uniform_real_distribution<T>
    >;

    DistributionType distribution;

    public:

        virtual ~RandomGenerator() = default;

        RandomGenerator(unsigned int seed = 0)
        {
            if(seed = 0)
            {
                seed = std::random_device{}();
            }

            engine = std::mt19937(seed);

            distribution = DistributionType(
                std::numeric_limits<T>::min(),
                std::numeric_limits<T>::max()
            );
        } 
        
        virtual T nextKey()
        {
            return distribution(engine);
        }
};