#include <iostream>
#include <vector>

#include "oah/oah.hpp"

using namespace oah;

using Key = int;
using Value = void;
using HashFamily = XXH3HashFamily<Key>;

using LinearTableType           = OpenAddressingTable<Key, Value, LinearProbing, NoResize, false, false, false>;
using QuadraticTableType        = OpenAddressingTable<Key, Value, PrimeQuadraticProbing<0, 1>, NoResize, false, false, false>;
using DoubleHashingTableType    = OpenAddressingTable<Key, Value, PowerOfTwoDoubleProbing, NoResize, false, false, false>;
using RobinHoodTableType        = RobinHoodTable<Key, Value, PowerOfTwoDoubleProbing, NoResize, false, false, false>;
using ElasticTableType          = ElasticTable<Key, Value, PowerOfTwoDoubleProbing, 4, 4, NoResize, false, false, false>;
using HopscotchTableType        = HopscotchTable<Key, Value, 64, NoResize, false, false>;
using CuckooTableType           = CuckooTable<Key, Value, 4, CuckooRandomWalkInsert<4, 42>, NoResize, false, false>;

int main(int charc, char** argv)
{
    LinearTableType linearTable(1000, HashFamily{42});
    QuadraticTableType quadraticTable(1000, HashFamily{42});
    DoubleHashingTableType doubleHashingTable(1000, HashFamily{42});
    RobinHoodTableType robinHoodTable(1000, HashFamily{42});
    ElasticTableType elasticTable(1000, HashFamily{42});
    HopscotchTableType hopScotchTable(1000, HashFamily{42});
    CuckooTableType cuckooTable(1000, HashFamily{42});

    std::cout << "Linear Probing Table Shallow Memory Footprint: " << linearTable.shallow_memory_footprint() << " bytes for capacity " << linearTable.capacity() << std::endl;
    std::cout << "Quadratic Probing Table Shallow Memory Footprint: " << quadraticTable.shallow_memory_footprint() << " bytes for capacity " << quadraticTable.capacity() << std::endl;
    std::cout << "Double Hashing Table Shallow Memory Footprint: " << doubleHashingTable.shallow_memory_footprint() << " bytes for capacity " << doubleHashingTable.capacity() << std::endl;
    std::cout << "Robin Hood Table Shallow Memory Footprint: " << robinHoodTable.shallow_memory_footprint() << " bytes for capacity " << robinHoodTable.capacity() << std::endl;
    std::cout << "Elastic Table Shallow Memory Footprint: " << elasticTable.shallow_memory_footprint() << " bytes for capacity " << elasticTable.capacity() << std::endl;
    std::cout << "Hopscotch Table Shallow Memory Footprint: " << hopScotchTable.shallow_memory_footprint() << " bytes for capacity " << hopScotchTable.capacity() << std::endl;
    std::cout << "Cuckoo Table Shallow Memory Footprint: " << cuckooTable.shallow_memory_footprint() << " bytes for capacity " << cuckooTable.capacity() << std::endl;
    return 0;
}