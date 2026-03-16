#pragma once

#include "benchmark/probeComplexity/ProbeComplexityIsAnalyzable.hpp"

template<typename HashTable>
requires ProbeComplexityIsAnalyzable<HashTable>
double avg_probeComplexity(HashTable& table)
{
    auto array = table.getArray();
    double probe_count = 0;
    double probe_sum = 0;

    for(size_t i = 0; i < table.getCapacity(); i++)
    {
        if(array[i].state == BucketState::OCCUPIED)
        {
            probe_count++;
            probe_sum += array[i].probeComplexity;
        }
    }

    return probe_sum / probe_count;
}
