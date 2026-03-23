#include "util/Test.hpp"
#include "test/ContainsTest.hpp"

#include "tables/CuckooTable.hpp"
#include "hashing/TabulationHashFamily.hpp"
#include "resizeStrategies/DoubleAtHalfAtPrime.hpp"

using namespace oah::test;

using namespace oah::hashing;
using namespace oah::resize_strategies;
using namespace oah::tables;

static constexpr size_t Arity = 4;
using HashFamily = TabulationHashFamily<int>;
using InsertStrategy = CuckooRandomWalkInsert<Arity, 42>;
using ResizeStrategy = DoubleAtHalfAtPrime<120,20,80>;
using HashTable  = CuckooTable<int, void, Arity, InsertStrategy, ResizeStrategy>;

int main(int argc, char** argv)
{
    ContainsFuzzyTestInput userInput(argc, argv);
    userInput.seed = std::random_device{}();
    HashTable table = HashTable();
    return containsTest<HashTable, ContainsFuzzyTestInput>(table, userInput);
}