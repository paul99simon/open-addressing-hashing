#include "oah/util/Test.hpp"
#include "oah/test/RemoveTest.hpp"

#include "oah/tables/OpenAddressingTable.hpp"
#include "oah/hashing/TabulationHashFamily.hpp"
#include "oah/probingStrategies/UniformProbingStrategy.hpp"
#include "oah/resizeStrategies/NoResize.hpp"

using namespace oah;

using namespace oah;

using Probe = UniformProbing;
using HashTable = OpenAddressingTable<int, void, Probe, NoResize>;

int main(int argc, char** argv)
{
    RemoveUnitTestInput userInput(argc, argv);
    HashTable table(userInput.capacity);
    return removeTest<HashTable, RemoveUnitTestInput>(table, userInput);
}
