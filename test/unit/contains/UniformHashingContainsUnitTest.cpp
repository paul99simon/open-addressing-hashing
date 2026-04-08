#include "oah/util/Test.hpp"
#include "oah/test/ContainsTest.hpp"

#include "oah/tables/OpenAddressingTable.hpp"
#include "oah/probingStrategies/UniformProbingStrategy.hpp"
#include "oah/hashing/TabulationHashFamily.hpp"
#include "oah/resizeStrategies/NoResize.hpp"

using namespace oah;

using namespace oah;

using Probe = UniformProbing;
using HashTable = OpenAddressingTable<int, void, Probe, NoResize>;

int main(int argc, char** argv)
{
    ContainsUnitTestInput userInput(argc, argv);
    HashTable table(userInput.capacity);
    return containsTest<HashTable, ContainsUnitTestInput>(table, userInput);
}