#pragma once

#include <random>

#include "concepts/CuckooAccessConcept.hpp"
#include "tables/resizePolicies/NoResize.hpp"

template<unsigned int Seed = 0, size_t MaxTries = 500>
struct CuckooRandomWalkInsert
{
    template<typename AccessType>
    requires CuckooAccessConcept<AccessType>
    static size_t insert(AccessType& access, typename AccessType::entry_type& entry)
    {
        static thread_local std::mt19937 engine;       

        if constexpr (Seed == 0)
        {
            static thread_local std::random_device rd;
            engine = std::mt19937{rd()};
        }
        else
        {
            engine = std::mt19937{Seed};
        }

        std::uniform_int_distribution<int> distribution {0, AccessType::arity - 1};
        std::array<typename AccessType::hashFunction_type, AccessType::arity> hashFunctions = access.getHashFunctions();

        bool inserted = false;
        size_t tries = 0;
        
        size_t randomIndex = 0;
        size_t lastUsedIndex = AccessType::arity + 1;

        while(!inserted)
        {
            while(tries < MaxTries)
            {

                while(randomIndex == lastUsedIndex)
                {
                    randomIndex = distribution(engine);
                }

                size_t hash = hashFunctions[randomIndex](entry.key);
                size_t index = hash % access.getTableSize(randomIndex);

                if(access.isEmpty(randomIndex, index))
                {
                    inserted = true;
                    return access.placeEntry(randomIndex, index, entry);
                }
                
                std::swap(entry, *access.getEntry(randomIndex, index));

                lastUsedIndex = randomIndex;
                tries++;
            }
            
            if constexpr (std::is_same_v<typename AccessType::resizePolicy_type, NoResize>)
            {
                throw std::runtime_error("insertion tries exceeded maximum number of tries" );
            }
            else
            {
                access.reHash();
            }
        }
    }
};
