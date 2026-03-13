#include <vector>

#include "ContainsUnitTest.hpp"

#include "tables/CuckooTable.hpp"
#include "hashing/TabulationHashFamily.hpp"
#include "insertStrategies/CuckooRandomWalkInsert.hpp"
#include "resizeStrategies/NoResize.hpp"


static constexpr size_t Arity = 4;
using HashFamily = TabulationHashFamily<int>;
using InsertStrategy = CuckooRandomWalkInsert<Arity, 42>;
using HashTable  = CuckooTable<int, void, Arity,  HashFamily, InsertStrategy, NoResize>;

int main(int argc, char** argv)
{
    auto userInput = handleUserInput(argc, argv);
    if(!userInput) return 1;
    size_t numElements = static_cast<size_t>(static_cast<double>(userInput->tableSize) * userInput->loadFactor) + 1;
    std::vector<unsigned int> seeds{ 42, 73, 127, 191 };
    HashTable table = HashTable(userInput->tableSize, seeds);
    return containsTest<HashTable>(table, userInput.value());
}