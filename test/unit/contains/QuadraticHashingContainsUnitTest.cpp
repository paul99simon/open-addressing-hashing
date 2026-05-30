#include "oah_test/util/Input.hpp"
#include "oah_test/util/TestDispatcher.hpp"

#include "oah/tables/OpenAddressingTable.hpp"
#include "oah/probingStrategies/QuadraticProbingStrategy.hpp"
#include "oah/resizeStrategies/NoResize.hpp"

using namespace oah;
using namespace oah_test;

using Probe = PowerOfTwoQuadraticProbing;
using HashTable = OpenAddressingTable<int, void, Probe, NoResize>;

int main(int argc, char** argv)
{
    UnitTestInput userInput(argc, argv);
    return dispatch_test<HashTable, UnitTestInput, TestType::CONTAINS>(userInput);
}