#include "oah/util/Test.hpp"
#include "oah/test/RemoveTest.hpp"

#include "oah/tables/HopScotchTable.hpp"
#include "oah/hashing/TabulationHashFamily.hpp"
#include "oah/resizeStrategies/NoResize.hpp"

using namespace oah;

using namespace oah;

using HashTable = HopScotchTable<int, void, 64, NoResize>;

int main(int argc, char** argv)
{
    RemoveUnitTestInput userInput(argc, argv);
    HashTable table(userInput.capacity);
    return removeTest<HashTable, RemoveUnitTestInput>(table, userInput);
}