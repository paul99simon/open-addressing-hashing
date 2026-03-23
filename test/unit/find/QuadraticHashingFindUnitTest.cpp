#include "util/Test.hpp"
#include "test/FindTest.hpp"

#include "tables/OpenAddressingTable.hpp"
#include "hashing/TabulationHashFamily.hpp"
#include "probingStrategies/QuadraticProbingStrategy.hpp"
#include "resizeStrategies/NoResize.hpp"

using namespace oah::test;

using namespace oah::hashing;
using namespace oah::probing_strategies;
using namespace oah::resize_strategies;
using namespace oah::tables;

using Probe = QuadraticProbing<0,1>;
using HashTable = OpenAddressingTable<int, int, Probe, NoResize>;

int main(int argc, char** argv)
{
    FindUnitTestInput userInput(argc, argv);
    HashTable table(userInput.capacity);
    return findTest<HashTable, FindUnitTestInput>(table, userInput);
}