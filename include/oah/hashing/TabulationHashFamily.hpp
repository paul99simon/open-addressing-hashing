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
            unsigned int __seed;
            std::array<std::array<size_t, 256>, sizeof(Key)> __lookupTable;
            std::uniform_int_distribution<size_t> __distribution;
            std::mt19937 __engine;

        public:

            explicit TabulationHashFunction(uint seed = 0) :
                __engine(seed),
                __seed(seed),
                __distribution(0, std::numeric_limits<size_t>::max())
            {
                for(size_t i = 0; i < sizeof(Key); i++)
                {
                    for(size_t k = 0; k < 256; k++)
                    {
                        this->__lookupTable[i][k] = this->__distribution(__engine);
                    }
                }
            }

            std::unique_ptr<IHashFunction<Key>> clone() const
            {
                auto copy = std::make_unique<TabulationHashFunction>(this->__seed);
                copy->__lookupTable = this->__lookupTable;
                return copy;
            }

            size_t operator()(const Key& k) const noexcept override
            {
                const unsigned char* bytes = reinterpret_cast<const unsigned char*>(&k);

                size_t result = __lookupTable[0][bytes[0]];

                for(size_t i = 1 ; i < sizeof(Key) ; i++)
                {
                    result = result ^ __lookupTable[i][bytes[i]];
                }

                return result;
            }

            std::string to_string() const override
            {
                std::string result;
                result += type_name<TabulationHashFunction<Key>>();
                result.pop_back();
                result += ", Seed = " + std::to_string(__seed) + ">";
                return result;
            }
    };

    template<typename Key>
    class TabulationHashFamily : public IHashFamily<Key>
    {
        private:
            mutable std::mt19937 __engine{};
            mutable std::uniform_int_distribution<unsigned int> __distribution;
            mutable std::queue<unsigned int> __queued_seeds;

        public:
            TabulationHashFamily(unsigned int initialSeed = 0, const std::vector<unsigned int>& seeds = {}) :
                __engine(initialSeed),
                __distribution(0, std::numeric_limits<unsigned int>::max())
            {
                for(unsigned int s : seeds)
                {
                    __queued_seeds.push(s);
                }
            }

            static std::unique_ptr<IHashFamily<Key>> create()
            {
                return std::make_unique<TabulationHashFamily<Key>>();
            }

            std::unique_ptr<IHashFamily<Key>> clone() const
            {
                auto copy = std::make_unique<TabulationHashFamily<Key>>();
                copy->__queued_seeds = this->__queued_seeds;
                copy->__engine = this->__engine;
                copy->__distribution = this->__distribution;
                return copy;
            }

            void reset()
            {
                __queued_seeds = {};
                __engine = std::mt19937{std::random_device{}()};
            }

            std::vector<std::unique_ptr<IHashFunction<Key>>>
            constructFunctions(std::size_t numberOfFunctions) const override
            {
                std::vector<std::unique_ptr<IHashFunction<Key>>> result;
                result.reserve(numberOfFunctions);

                for(size_t i = 0; i < numberOfFunctions; i++)
                {
                    unsigned int seed;

                    if (!__queued_seeds.empty())
                    {
                        seed = __queued_seeds.front();
                        __queued_seeds.pop();
                    }
                    else
                    {
                        seed = __distribution(__engine);
                    }

                    result.push_back(std::make_unique<TabulationHashFunction<Key>>(seed));
                }

                return result;
            }
    };
}