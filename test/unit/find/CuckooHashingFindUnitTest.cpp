#include "oah/util/Test.hpp"
#include "oah/test/FindTest.hpp"

#include "oah/tables/CuckooTable.hpp"
#include "oah/hashing/TabulationHashFamily.hpp"
#include "oah/resizeStrategies/NoResize.hpp"

using namespace oah::test;

using namespace oah::hashing;
using namespace oah::resize_strategies;
using namespace oah::tables;

static constexpr size_t Arity = 4;
using InsertStrategy = CuckooRandomWalkInsert<Arity, 42>;
using HashTable  = CuckooTable<int, int, Arity, InsertStrategy, NoResize>;

int main(int argc, char** argv)
{
    FindUnitTestInput userInput(argc, argv);
    HashTable table(userInput.capacity);
    return findTest<HashTable, FindUnitTestInput>(table, userInput);
}