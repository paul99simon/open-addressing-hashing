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
            uint64_t seed;

        public:
            explicit XXH3HashFunction(uint64_t seed = 0)
                : seed(seed)
            {}

            std::unique_ptr<IHashFunction<Key>> clone() const override
            {
                return std::make_unique<XXH3HashFunction<Key>>(seed);
            }

            std::size_t operator()(const Key& key) const noexcept override
            {
                return static_cast<std::size_t>(
                    XXH3_64bits_withSeed(&key, sizeof(Key), seed)
                );
            }

            std::string to_string() const override
            {
                std::string result;
                result += type_name<XXH3HashFunction<Key>>();
                result.pop_back();
                result += ", Seed = " + std::to_string(seed) + ">";
                return result;
            }
    };

    template<typename Key>
    class XXH3HashFamily : public IHashFamily<Key>
    {
    private:
        mutable std::mt19937 engine{};
        mutable std::uniform_int_distribution<uint64_t> distribution;
        mutable std::queue<uint64_t> queued_seeds;

    public:
        explicit XXH3HashFamily(
            uint64_t initialSeed = 0,
            const std::vector<uint64_t>& seeds = {}
        )
            : engine(initialSeed),
              distribution(0, std::numeric_limits<uint64_t>::max())
        {
            for (auto s : seeds)
                queued_seeds.push(s);
        }

        std::unique_ptr<IHashFamily<Key>> create() const override
        {
            return std::make_unique<XXH3HashFamily<Key>>();
        }

        std::unique_ptr<IHashFamily<Key>> clone() const override
        {
            auto copy = std::make_unique<XXH3HashFamily<Key>>();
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

            for (size_t i = 0; i < numberOfFunctions; i++)
            {
                uint64_t seed;

                if (!queued_seeds.empty())
                {
                    seed = queued_seeds.front();
                    queued_seeds.pop();
                }
                else
                {
                    seed = distribution(engine);
                }

                result.push_back(
                    std::make_unique<XXH3HashFunction<Key>>(seed)
                );
            }

            return result;
        }
    };
}