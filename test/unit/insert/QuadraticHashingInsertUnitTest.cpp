#include "oah/util/Test.hpp"
#include "oah/test/InsertTest.hpp"

#include "oah/tables/OpenAddressingTable.hpp"
#include "oah/probingStrategies/QuadraticProbingStrategy.hpp"
#include "oah/hashing/TabulationHashFamily.hpp"
#include "oah/resizeStrategies/NoResize.hpp"

using namespace oah;

using namespace oah;

using Probe = QuadraticProbing<0,1>;
using HashTable = OpenAddressingTable<int, void, Probe, NoResize>;

int main(int argc, char** argv)
{
    InsertUnitTestInput userInput(argc, argv);
    HashTable table(userInput.capacity);
    return insertTest<HashTable, InsertUnitTestInput>(table, userInput);
}