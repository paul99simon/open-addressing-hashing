#pragma once

#include <cstddef>
#include <random>
#include <vector>

template<typename Key>
struct TabulationHashFunction
{
    
    private:
        std::array<std::array<size_t, 256>, sizeof(Key)> lookupTable;

        std::uniform_int_distribution<size_t> distribution;
        std::mt19937 engine;

    public:

        TabulationHashFunction(uint seed = 42) : engine(seed)
        {
            distribution =  std::uniform_int_distribution<size_t>(0, std::numeric_limits<size_t>::max());

            for(size_t i = 0; i < sizeof(Key); i++)
            {
                for(size_t k = 0; k < 256; k++)
                {
                    lookupTable[i][k] = distribution(engine);
                }
            }
        }

        size_t operator()(const Key& k) const noexcept
        {
            const unsigned char* bytes = reinterpret_cast<const unsigned char*>(&k);

            size_t result = lookupTable[0][bytes[0]];

            for(size_t i = 1 ; i < sizeof(Key) ; i++)
            {
                result = result ^ lookupTable[i][bytes[i]];
            }

            return result;
        }
};


template<typename Key>
struct TabulationHashFamily
{
    using hash_type = TabulationHashFunction<Key>;

    hash_type constructFunction(uint seed = 0) const
    {
        if(seed == 0)
        {
            return hash_type{};
        }
        else
        {
            std::random_device rd;
            return hash_type{rd()};
        }
    }

    std::vector<hash_type> constructFunctions(std::vector<uint> seeds) const
    {
        std::random_device rd;

        size_t size = seeds.size();

        for(size_t i = 0; i < size; i++)
        {
            if(seeds[i] == 0)
            {
                seeds[i] = rd(); 
            }
        }

        std::vector<hash_type> result;
        result.resize(size);
       
        for(int i = 0; i < size ; i++)
        {
            result[i] = constructFunction(seeds[i]);
        }

        return result;
    }
};