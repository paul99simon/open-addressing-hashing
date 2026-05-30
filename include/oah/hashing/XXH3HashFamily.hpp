#pragma once

#include <xxhash.h>
#include <memory>
#include <string>
#include <cstddef>
#include <cstring>
#include <random>
#include <queue>

#include "oah/core/Core.hpp"
#include "oah/util/Type.hpp"

namespace oah
{
    template<typename Key>
    class XXH3HashFunction : public IHashFunction<Key>
    {
        private:
            uint64_t __seed;

        public:
            explicit XXH3HashFunction(uint64_t seed = 0)
                : __seed(seed)
            {}

            std::unique_ptr<IHashFunction<Key>> clone() const override
            {
                return std::make_unique<XXH3HashFunction<Key>>(__seed);
            }

            std::size_t operator()(const Key& key) const noexcept override
            {
                return static_cast<std::size_t>(
                    XXH3_64bits_withSeed(&key, sizeof(Key), __seed)
                );
            }

            std::string to_string() const override
            {
                std::string result;
                result += type_name<XXH3HashFunction<Key>>();
                result.pop_back();
                result += ", Seed = " + std::to_string(__seed) + ">";
                return result;
            }
    };

    template<typename Key>
    class XXH3HashFamily : public IHashFamily<Key>
    {
    private:
        mutable std::mt19937 __engine{};
        mutable std::uniform_int_distribution<uint64_t> __distribution;
        mutable std::queue<uint64_t> __queued_seeds;

    public:
        explicit XXH3HashFamily(
            uint64_t initialSeed = 0,
            const std::vector<uint64_t>& seeds = {}
        )
            : __engine(initialSeed),
              __distribution(0, std::numeric_limits<uint64_t>::max())
        {
            for (auto s : seeds)
                __queued_seeds.push(s);
        }

        static std::unique_ptr<IHashFamily<Key>> create()
        {
            return std::make_unique<XXH3HashFamily<Key>>();
        }

        std::unique_ptr<IHashFamily<Key>> clone() const override
        {
            auto copy = std::make_unique<XXH3HashFamily<Key>>();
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

            for (size_t i = 0; i < numberOfFunctions; i++)
            {
                uint64_t seed;

                if (!__queued_seeds.empty())
                {
                    seed = __queued_seeds.front();
                    __queued_seeds.pop();
                }
                else
                {
                    seed = __distribution(__engine);
                }

                result.push_back(
                    std::make_unique<XXH3HashFunction<Key>>(seed)
                );
            }

            return result;
        }
    };
}