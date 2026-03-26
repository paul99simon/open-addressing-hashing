#pragma once

#include <cstddef>
#include <vector>

#include "oah/util/Math.hpp"

namespace oah::probing_strategies
{
    using namespace oah::math;

    struct ElasticProbing
    {
        static size_t probeBound(size_t c, size_t freeSlots, size_t capacity, size_t delta_inv)
        {
            if(freeSlots == 0) return 0;
            size_t epsilon_inv = capacity / freeSlots;
            size_t log_epsilon_inv = floor_log2(epsilon_inv);
            return c * std::min(log_epsilon_inv * log_epsilon_inv, floor_log2(delta_inv));
        }

        size_t operator()(size_t h, size_t i, size_t j, const std::vector<size_t>& start_indices, const std::vector<size_t>& capacities) const
        {
            return start_indices[i] + ((h + j) % capacities[i]);
        }
    };
}