#pragma once

#include <cstddef>
#include <random>
#include <queue>
#include <array>
#include <vector>
#include <string>
#include <memory>

#include "oah/core/Core.hpp"
#include "oah/util/Type.hpp"

namespace oah
{
    template<typename Key>
    class TabulationHashFunction : public IHashFunction<Key>
    {
        
        private:
            unsigned int seed;
            std::array<std::array<size_t, 256>, sizeof(Key)> lookupTable;
            std::uniform_int_distribution<size_t> distribution;
            std::mt19937 engine;

        public:

            explicit TabulationHashFunction(uint seed = 0) :
                engine(seed),
                seed(seed),
                distribution(0, std::numeric_limits<size_t>::max())
            {
                for(size_t i = 0; i < sizeof(Key); i++)
                {
                    for(size_t k = 0; k < 256; k++)
                    {
                        this->lookupTable[i][k] = this->distribution(engine);
                    }
                }
            }

            std::unique_ptr<IHashFunction<Key>> clone() const
            {
                auto copy = std::make_unique<TabulationHashFunction>(this->seed);
                copy->lookupTable = this->lookupTable;
                return copy;
            }

            size_t operator()(const Key& k) const noexcept override
            {
                const unsigned char* bytes = reinterpret_cast<const unsigned char*>(&k);

                size_t result = lookupTable[0][bytes[0]];

                for(size_t i = 1 ; i < sizeof(Key) ; i++)
                {
                    result = result ^ lookupTable[i][bytes[i]];
                }

                return result;
            }

            std::string to_string() const override
            {
                std::string result;
                result += type_name<TabulationHashFunction<Key>>();
                result.pop_back();
                result += ", Seed = " + std::to_string(seed) + ">";
                return result;
            }
    };

    template<typename Key>
    class TabulationHashFamily : public IHashFamily<Key>
    {
        private:
            mutable std::mt19937 engine{};
            mutable std::uniform_int_distribution<unsigned int> distribution;
            mutable std::queue<unsigned int> queued_seeds;

        public:
            TabulationHashFamily(unsigned int initialSeed = 0, const std::vector<unsigned int>& seeds = {}) :
                engine(initialSeed),
                distribution(0, std::numeric_limits<unsigned int>::max())
            {
                for(unsigned int s : seeds)
                {
                    queued_seeds.push(s);
                }
            }

            std::unique_ptr<IHashFamily<Key>> create() const
            {
                return std::make_unique<TabulationHashFamily<Key>>();
            }

            std::unique_ptr<IHashFamily<Key>> clone() const
            {
                auto copy = std::make_unique<TabulationHashFamily<Key>>();
                copy->queued_seeds = this->queued_seeds;
                copy->engine = this->engine;
                copy->distribution = this->distribution;
                return copy;
            }

            std::vector<std::unique_ptr<IHashFunction<Key>>>
            constructFunctions(std::size_t numberOfFunctions) const override
            {
                std::vector<std::unique_ptr<IHashFunction<Key>>> result;
                result.reserve(numberOfFunctions);

                for(size_t i = 0; i < numberOfFunctions; i++)
                {
                    unsigned int seed;

                    if (!queued_seeds.empty())
                    {
                        seed = queued_seeds.front();
                        queued_seeds.pop();
                    }
                    else
                    {
                        seed = distribution(engine);
                    }

                    result.push_back(std::make_unique<TabulationHashFunction<Key>>(seed));
                }

                return result;
            }
    };
}