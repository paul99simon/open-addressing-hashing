#include <vector>
#include <iostream>

#include "oah/util/Math.hpp"
#include "oah/util/Partitioning.hpp"


using namespace oah::math;
using namespace oah::partitioning;

int main(int argc, char** argv)
{
    if(argc != 2)
    {
        std::cerr << "Usage: " << argv[0] << " <generate halfing sequence for capacity n>\n";
        return 1;
    }

    size_t capacity = std::stoull(argv[1]);
    size_t partition_count = ceil_log2(capacity);

    std::vector<size_t>  partition_capacities;
    partition_capacities.reserve(64);

    compute_halfing_partition_sizes(capacity, partition_count, partition_capacities);
    
    std::cout << "sequence for " << capacity << ": ";
    for(size_t i = 0 ; i < partition_count; i++)
    {
        std::cout << partition_capacities[i] << " ";
    }

    std::cout << "\n";
}