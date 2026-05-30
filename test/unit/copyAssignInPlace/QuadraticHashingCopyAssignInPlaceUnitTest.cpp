#include "oah_test/util/Input.hpp"
#include "oah_test/util/TestDispatcher.hpp"

#include "oah/tables/OpenAddressingTable.hpp"
#include "oah/probingStrategies/QuadraticProbingStrategy.hpp"
#include "oah/resizeStrategies/NoResize.hpp"

using namespace oah;
using namespace oah_test;

using ProbingStrategy = PowerOfTwoQuadraticProbing;
using ResizeStrategy = NoResize;
static constexpr bool AssumeUniqueKeys = false;
static constexpr bool Analyzable = true;
static constexpr bool StoresHashFunctions = true;

using HashTable = OpenAddressingTable<int, void, ProbingStrategy, ResizeStrategy, AssumeUniqueKeys, Analyzable, StoresHashFunctions>;

int main(int argc, char** argv)
{
    UnitTestInput userInput(argc, argv);
    return dispatch_test<HashTable, UnitTestInput, TestType::COPY_ASSIGN_INPLACE>(userInput);
}