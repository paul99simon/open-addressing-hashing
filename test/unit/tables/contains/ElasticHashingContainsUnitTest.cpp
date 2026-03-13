#include "ContainsUnitTest.hpp"

#include "util/Partitioning.hpp"
#include "tables/ElasticTable.hpp"
#include "hashing/TabulationHashFamily.hpp"
#include "probingStrategies/DoubleProbingStrategy.hpp"
#include "resizeStrategies/NoResize.hpp"

using HashFamily = TabulationHashFamily<int>;
using Probe = PrimeDoubleProbing<7>;
using HashTable = ElasticTable<int, void, 25, HashFamily, Probe, NoResize>;

int main(int argc, char** argv)
{
    auto userInput = handleUserInput(argc, argv);
    if(!userInput) return 1;
    size_t numElements = static_cast<size_t>(static_cast<double>(userInput->tableSize) * userInput->loadFactor) + 1;
    size_t partitions_count = MathUtil::ceil_log2(userInput->tableSize);
    std::vector<unsigned int> seeds(partitions_count, 0);
    HashTable table = HashTable{userInput->tableSize, seeds};
    return containsTest<HashTable>(table, userInput.value());
}