#include "oah/util/Test.hpp"
#include "oah/test/InsertTest.hpp"

#include "oah/tables/OpenAddressingTable.hpp"
#include "oah/probingStrategies/DoubleProbingStrategy.hpp"
#include "oah/hashing/TabulationHashFamily.hpp"
#include "oah/resizeStrategies/NoResize.hpp"

using namespace oah::test;

using namespace oah::hashing;
using namespace oah::probing_strategies;
using namespace oah::resize_strategies;
using namespace oah::tables;

using Probe = PrimeDoubleProbing<7>;
using HashTable = OpenAddressingTable<int, void, Probe, NoResize>;

int main(int argc, char** argv)
{
    InsertUnitTestInput userInput(argc, argv);
    HashTable table(userInput.capacity);
    return insertTest<HashTable, InsertUnitTestInput>(table, userInput);
}