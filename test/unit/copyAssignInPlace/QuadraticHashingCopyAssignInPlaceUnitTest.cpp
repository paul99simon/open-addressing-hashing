#include "oah_test/util/Input.hpp"
#include "oah_test/templates/CopyAssignInplace.tpp"

#include "oah/tables/OpenAddressingTable.hpp"
#include "oah/hashing/TabulationHashFamily.hpp"
#include "oah/probingStrategies/QuadraticProbingStrategy.hpp"
#include "oah/resizeStrategies/NoResize.hpp"

using namespace oah;
using namespace oah_test;
using Key = int;
using Value = void;
using HashFamily = TabulationHashFamily<Key>;
using ProbingStrategy = PowerOfTwoQuadraticProbing;
using ResizeStrategy = NoResize;
static constexpr bool AssumeUniqueKeys = false;
static constexpr bool Analyzable = true;
static constexpr bool StoresHashFunctions = true;

using Generator = UniqueRandomGenerator<Key>;
using HashTable = OpenAddressingTable<Key, Value, ProbingStrategy, ResizeStrategy, AssumeUniqueKeys, Analyzable, StoresHashFunctions>;

int main(int argc, char** argv)
{
    CopyAssignInplaceUnitTestInput input(argc, argv);
    HashFamily family(input.seed);
    HashTable table(input.capacity, family);
    return copyAssignInplaceTest<HashTable, Generator>(table, input);
}