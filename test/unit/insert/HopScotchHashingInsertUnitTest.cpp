#include "oah/util/Test.hpp"
#include "oah/test/InsertTest.hpp"

#include "oah/tables/HopScotchTable.hpp"
#include "oah/hashing/TabulationHashFamily.hpp"
#include "oah/resizeStrategies/NoResize.hpp"

using namespace oah;

using namespace oah;

using HashTable = HopScotchTable<int, void, 64, NoResize>;

int main(int argc, char** argv)
{
    InsertUnitTestInput userInput(argc, argv);
    HashTable table(userInput.capacity);
    return insertTest<HashTable, InsertUnitTestInput>(table, userInput);
}