#include "util/Test.hpp"
#include "test/InsertTest.hpp"

#include "util/Partitioning.hpp"
#include "tables/ElasticTable.hpp"
#include "hashing/TabulationHashFamily.hpp"
#include "probingStrategies/DoubleProbingStrategy.hpp"
#include "resizeStrategies/NoResize.hpp"

using namespace oah::test;

using namespace oah::hashing;
using namespace oah::probing_strategies;
using namespace oah::resize_strategies;
using namespace oah::tables;

using HashTable = ElasticTable<int, void, 4, 4, NoResize>;

int main(int argc, char** argv)
{
    InsertUnitTestInput userInput(argc, argv);
    HashTable table(userInput.capacity);
    return insertTest<HashTable, InsertUnitTestInput>(table, userInput);
}