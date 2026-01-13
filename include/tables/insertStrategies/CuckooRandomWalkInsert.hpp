#pragma once

#include <cstddef>
#include <random>

#include "concepts/CuckooAccessConcept.hpp"
#include "tables/resizePolicies/NoResize.hpp"

template<size_t Arity, unsigned int Seed = 0, size_t MaxTries = 500>
struct CuckooRandomWalkInsert
{
    private:

        inline static thread_local std::mt19937 engine = []
        {
            if constexpr (Seed == 0)
            {
                return std::mt19937{std::random_device{}()};
            } 
            else
            {
               return std::mt19937{Seed};
            }
        }();

        inline static std::uniform_int_distribution<size_t> distribution{0, Arity-1};

    public:

        template<typename AccessType>
        requires CuckooAccessConcept<AccessType> && (AccessType::arity == Arity)
        static size_t insert(AccessType& access, typename AccessType::entry_type& entry)
        {
            auto hashFunctions = access.getHashFunctions();

            size_t tries = 0;
            size_t randomIndex = 0;
            size_t lastUsedIndex = Arity;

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
                    return access.placeEntry(randomIndex, index, entry);
                }

                std::swap(entry, *access.getEntry(randomIndex, index));
                lastUsedIndex = randomIndex;
                tries++;
            }
            return static_cast<size_t>(-1);
        }
};