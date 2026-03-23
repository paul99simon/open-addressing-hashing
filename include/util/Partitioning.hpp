#pragma once

#include<cstddef>
#include<vector>

namespace oah::partitioning
{
    static void compute_equal_split_partitions(size_t capacity, size_t partitions_count, std::vector<size_t>& out)
    {
        out.clear();

        size_t baseSize = capacity / partitions_count;
        size_t rest = capacity % partitions_count;

        for(size_t i = 0; i < partitions_count; i++)
        {
            size_t currentSize = baseSize;
            if(rest > 0)
            {
                currentSize++;
                rest--;
            }
            out.emplace_back(currentSize);
        }
    }

    static void compute_halfing_partition_sizes(size_t capacity, size_t partition_count, std::vector<size_t>& out)
    {
        out.clear();
        out.reserve(partition_count);

        size_t nextPartitionSize = capacity;
        size_t current_sum = 0;
        
        for(int i = 0; i < partition_count; i++)
        {
            nextPartitionSize = nextPartitionSize >> 1;
            current_sum += nextPartitionSize;
            out.emplace_back(nextPartitionSize);
        }

        for(size_t i = 0 ; i < partition_count; i++)
        {
            size_t index = partition_count - 1 - i;
            if(current_sum == capacity) break;
            if(current_sum < capacity)
            {
                out[index] = out[index] + 1;
                current_sum++;
            }
        }
    }

    static void computePartitionBoundaries(const std::vector<size_t>& sizes, std::vector<size_t>& start_indices, std::vector<size_t>& end_indices)
    {
        size_t partitionsCount = sizes.size();

        start_indices.clear();
        end_indices.clear();

        start_indices.reserve(partitionsCount);
        end_indices.reserve(partitionsCount);

        for(size_t i = 0; i < partitionsCount; i++)
        {
            start_indices[i] = i == 0 ? 0 : end_indices[i-1];
            end_indices[i] = start_indices[i] + sizes[i];
        }
    }
}
