#include "oah/util/Test.hpp"
#include "oah/test/ContainsTest.hpp"

#include "oah/tables/OpenAddressingTable.hpp"
#include "oah/probingStrategies/QuadraticProbingStrategy.hpp"
#include "oah/hashing/TabulationHashFamily.hpp"
#include "oah/resizeStrategies/NoResize.hpp"

using namespace oah::test;

using namespace oah::hashing;
using namespace oah::probing_strategies;
using namespace oah::resize_strategies;
using namespace oah::tables;

using Probe = QuadraticProbing<0, 1>;
using HashTable = OpenAddressingTable<int, void, Probe, NoResize>;

int main(int argc, char** argv)
{
    ContainsUnitTestInput userInput(argc, argv);
    HashTable table(userInput.capacity);
    return containsTest<HashTable, ContainsUnitTestInput>(table, userInput);
}