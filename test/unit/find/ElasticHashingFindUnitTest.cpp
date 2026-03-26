#include "oah/util/Test.hpp"
#include "oah/test/FindTest.hpp"

#include "oah/util/Partitioning.hpp"
#include "oah/tables/ElasticTable.hpp"
#include "oah/hashing/TabulationHashFamily.hpp"
#include "oah/probingStrategies/DoubleProbingStrategy.hpp"
#include "oah/resizeStrategies/NoResize.hpp"

using namespace oah::test;

using namespace oah::hashing;
using namespace oah::probing_strategies;
using namespace oah::resize_strategies;
using namespace oah::tables;

using HashTable = ElasticTable<int, int, 2, 4, NoResize>;

int main(int argc, char** argv)
{
    FindUnitTestInput userInput(argc, argv);
    HashTable table(userInput.capacity);
    return findTest<HashTable, FindUnitTestInput>(table, userInput);
}