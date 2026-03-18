#pragma once

#include "benchmark/probeComplexity/ProbeComplexityIsAnalyzable.hpp"

template<typename HashTable>
requires ProbeComplexityIsAnalyzable<HashTable>
double avg_probeComplexity(HashTable& table)
{
    auto array = table.getArray();

    using ProbeType = decltype(array[0].probeComplexity);

    ProbeType probe_sum = 0;
    size_t probe_count = 0;

    for (size_t i = 0; i < table.getCapacity(); i++)
    {
        if (array[i].state == BucketState::OCCUPIED)
        {
            probe_count++;
            probe_sum += array[i].probeComplexity;
        }
    }

    if (probe_count == 0)
        return 0.0;

    return static_cast<double>(probe_sum) / static_cast<double>(probe_count);
}