#include "RemoveFuzzyTest.hpp"

#include "tables/CuckooTable.hpp"
#include "tables/insertStrategies/CuckooRandomWalkInsert.hpp"
#include "tables/hashing/TabulationHashFamily.hpp"
#include "tables/probingPolicies/ProbingPolicies.hpp"
#include "tables/resizePolicies/DoubleAtHalfAtPrime.hpp"

static constexpr size_t Arity = 4;
using HashFamily = TabulationHashFamily<int, Arity>;
using InsertStrategy = CuckooRandomWalkInsert<Arity, 42>;
using ResizePolicy = DoubleAtHalfAtPrime<120, 20,80>;
using HashTable  = CuckooTable<int, void, Arity,  HashFamily, InsertStrategy, ResizePolicy>;

int main(int argc, char** argv)
{
    auto userInput = handleUserInput(argc, argv);
    if(!userInput) return 1;
    HashTable table = HashTable();
    return removeTest<HashTable>(table, userInput.value());
}