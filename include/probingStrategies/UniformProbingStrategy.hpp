#pragma once

#include <cstddef>
#include <random>

namespace oah::probing_strategies
{
    struct UniformProbing
    {
        private:
            static constexpr size_t npos = static_cast<size_t>(-1);

            mutable std::uniform_int_distribution<size_t> distribution{0UL, npos};

            size_t random_offset(size_t seed, size_t i) const
            {
                std::mt19937 engine(seed);
                engine.discard(i);
                return distribution(engine);           
            }

        public:
            
            size_t operator()(size_t h, size_t i, size_t size) const
            {
                return (h + random_offset(h, i)) % size;
            }
    };
}