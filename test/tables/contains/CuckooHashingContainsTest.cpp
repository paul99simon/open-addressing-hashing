#include "ContainsTest.hpp"

#include "tables/CuckooTable.hpp"
#include "tables/hashing/TabulationHashFamily.hpp"
#include "tables/insertStrategies/CuckooRandomWalkInsert.hpp"
#include "tables/resizePolicies/NoResize.hpp"


using HashFamily = TabulationHashFamily<int, 4>;
using InsertStrategy = CuckooRandomWalkInsert<42>;
using HashTable  = CuckooTable<int, void, 4,  HashFamily, InsertStrategy, NoResize>;

int main(int argc, char** argv)
{
    auto userInput = handleUserInput(argc, argv);
    if(!userInput) return 1;
    size_t numElements = static_cast<size_t>(static_cast<double>(userInput->tableSize) * userInput->loadFactor) + 1;
    HashTable table = HashTable{userInput->tableSize};
    return containsTest<HashTable>(table, userInput.value());
}