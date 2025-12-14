#pragma once

#include <stdexcept>
#include <unordered_set>
#include <cstdint>
#include <optional>

#include <iostream>

#include "NumericConcept.hpp"
#include "RandomGenerator.hpp"

template<typename T>
requires Numeric<T>
class UniqueRandomGenerator : public RandomGenerator<T>
{
    private:

        std::unordered_set<T> generated;

        const std::optional<std::uintmax_t> max_unique_keys;
        constexpr static size_t FLOAT_MAX_ATTEMPTS = 10000;

        // Helper function to calculate the range size using the safest type
        std::optional<std::uintmax_t> calculate_range_size() const
        {
            if constexpr (std::integral<T>)
            {
                using CalcType = std::uintmax_t;
                CalcType max_val = (CalcType)std::numeric_limits<T>::max();
                CalcType min_val = (CalcType)std::numeric_limits<T>::min();
                std::uintmax_t range = max_val - min_val;
                return range;
            }
            else
            {
                return std::nullopt; 
            }
        }

    public:

        UniqueRandomGenerator(unsigned int seed = 42) : RandomGenerator<T>(seed), max_unique_keys(calculate_range_size()) {}
    
        T nextKey() override
        {
            if constexpr (std::integral<T>) 
            {
                std::cout << max_unique_keys.value() << "\n";
                if (generated.size() >= max_unique_keys.value()) 
                {
                    throw std::runtime_error("Number of possible unique integral keys exceeded for type T");
                }
                
                T candidate;
                
                while(true) 
                {
                    candidate = this->distribution(this->engine);
                    if(candidate == 0) continue;
                    if(!generated.contains(candidate)) 
                    {
                        generated.insert(candidate);
                        return candidate; 
                    }
                }
            } 
            else
            {
                T candidate;
                size_t attempts = 0;
                
                while(true)
                {
                    if (attempts >= FLOAT_MAX_ATTEMPTS) throw std::runtime_error("Unique key generation failed: Max attempts exceeded for floating-point type.");
                    
                    
                    candidate = this->distribution(this->engine);
                    
                    if(!generated.contains(candidate)) 
                    {
                        generated.insert(candidate);
                        return candidate; 
                    }
                    attempts++;
                }
            }
        }
};