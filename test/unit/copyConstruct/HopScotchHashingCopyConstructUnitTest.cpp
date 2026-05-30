#include "oah_test/util/Input.hpp"
#include "oah_test/util/TestDispatcher.hpp"

#include "oah/tables/HopscotchTable.hpp"
#include "oah/hashing/TabulationHashFamily.hpp"
#include "oah/resizeStrategies/NoResize.hpp"

using namespace oah;
using namespace oah_test;

using ResizeStrategy = NoResize;
static constexpr bool AssumeUniqueKeys = false;
static constexpr bool Analyzable = true;
static constexpr bool StoresHashFunctions = true;

using HashTable = HopscotchTable<int, void, 64, ResizeStrategy>;

int main(int argc, char** argv)
{
    UnitTestInput userInput(argc, argv);
    return dispatch_test<HashTable, UnitTestInput, TestType::COPY_CONSTRUCT>(userInput);
}
