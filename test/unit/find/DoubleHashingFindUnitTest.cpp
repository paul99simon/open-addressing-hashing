#include "oah/util/Test.hpp"
#include "oah/test/FindTest.hpp"

#include "oah/tables/OpenAddressingTable.hpp"
#include "oah/hashing/TabulationHashFamily.hpp"
#include "oah/probingStrategies/DoubleProbingStrategy.hpp"
#include "oah/resizeStrategies/NoResize.hpp"

using namespace oah;

using namespace oah;

using Probe = PrimeDoubleProbing<7>;
using HashTable = OpenAddressingTable<int, int, Probe, NoResize>;

int main(int argc, char** argv)
{
    FindUnitTestInput userInput(argc, argv);
    HashTable table(userInput.capacity);
    return findTest<HashTable, FindUnitTestInput>(table, userInput);
}