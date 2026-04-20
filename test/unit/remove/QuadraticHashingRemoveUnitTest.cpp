#include "oah_test/util/Input.hpp"
#include "oah_test/templates/RemoveTest.tpp"

#include "oah/tables/OpenAddressingTable.hpp"
#include "oah/hashing/TabulationHashFamily.hpp"
#include "oah/probingStrategies/QuadraticProbingStrategy.hpp"
#include "oah/resizeStrategies/NoResize.hpp"

using namespace oah;
using namespace oah_test;
using namespace oah;
using namespace oah_test;
using Probe = PowerOfTwoQuadraticProbing;
using HashTable = OpenAddressingTable<int, void, Probe, NoResize>;

int main(int argc, char** argv)
{
    RemoveUnitTestInput userInput(argc, argv);
    HashTable table(userInput.capacity);
    return removeTest<HashTable, RemoveUnitTestInput>(table, userInput);
}