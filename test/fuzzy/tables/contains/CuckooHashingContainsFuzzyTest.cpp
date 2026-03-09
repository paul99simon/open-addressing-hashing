#include "ContainsFuzzyTest.hpp"

#include "tables/CuckooTable.hpp"
#include "hashing/TabulationHashFamily.hpp"
#include "insertStrategies/CuckooRandomWalkInsert.hpp"
#include "resizeStrategies/DoubleAtHalfAtPrime.hpp"


static constexpr size_t Arity = 4;
using HashFamily = TabulationHashFamily<int, Arity>;
using InsertStrategy = CuckooRandomWalkInsert<Arity, 42>;
using ResizeStrategy = DoubleAtHalfAtPrime<120,20,80>;
using HashTable  = CuckooTable<int, void, Arity,  HashFamily, InsertStrategy, ResizeStrategy>;

int main(int argc, char** argv)
{
    auto userInput = handleUserInput(argc, argv);
    if(!userInput) return 1;
    HashTable table = HashTable();
    return containsTest<HashTable>(table, userInput.value());
}