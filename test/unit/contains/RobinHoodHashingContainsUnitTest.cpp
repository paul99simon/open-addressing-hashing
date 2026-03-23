#include "util/Test.hpp"
#include "test/ContainsTest.hpp"

#include "tables/RobinHoodTable.hpp"
#include "probingStrategies/DoubleProbingStrategy.hpp"
#include "hashing/TabulationHashFamily.hpp"
#include "resizeStrategies/NoResize.hpp"

using namespace oah::test;

using namespace oah::hashing;
using namespace oah::probing_strategies;
using namespace oah::resize_strategies;
using namespace oah::tables;

using Probe = PrimeDoubleProbing<7>;
using HashTable = RobinHoodTable<int, void, Probe, NoResize>;

int main(int argc, char** argv)
{
    ContainsUnitTestInput userInput(argc, argv);
    HashTable table(userInput.capacity);
    return containsTest<HashTable, ContainsUnitTestInput>(table, userInput);
}