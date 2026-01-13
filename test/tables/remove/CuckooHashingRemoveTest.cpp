#include "RemoveTest.hpp"

#include "tables/CuckooTable.hpp"
#include "tables/insertStrategies/CuckooRandomWalkInsert.hpp"
#include "tables/hashing/TabulationHashFamily.hpp"
#include "tables/probingPolicies/ProbingPolicies.hpp"
#include "tables/resizePolicies/NoResize.hpp"

using InsertionStrategy = CuckooRandomWalkInsert<42>;
using HashFamily = TabulationHashFamily<int, 4>;
using HashTable = CuckooTable<int, void, 4, HashFamily, InsertionStrategy , NoResize>;

int main(int argc, char** argv)
{
    auto userInput = handleUserInput(argc, argv);
    if(!userInput) return 1;
    size_t numElements = static_cast<size_t>(static_cast<double>(userInput->tableSize) * userInput->loadFactor) + 1;
    HashTable table = HashTable{userInput->tableSize};
    return removeTest<HashTable>(table, userInput.value());
}