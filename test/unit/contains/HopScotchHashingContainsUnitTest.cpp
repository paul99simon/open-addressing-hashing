#include "util/Test.hpp"
#include "test/ContainsTest.hpp"

#include "tables/HopScotchTable.hpp"
#include "hashing/TabulationHashFamily.hpp"
#include "resizeStrategies/NoResize.hpp"

using namespace oah::test;

using namespace oah::hashing;
using namespace oah::resize_strategies;
using namespace oah::tables;

using HashTable = HopScotchTable<int, void, 64, NoResize>;

int main(int argc, char** argv)
{
    ContainsUnitTestInput userInput(argc, argv);
    HashTable table(userInput.capacity);
    return containsTest<HashTable, ContainsUnitTestInput>(table, userInput);
}