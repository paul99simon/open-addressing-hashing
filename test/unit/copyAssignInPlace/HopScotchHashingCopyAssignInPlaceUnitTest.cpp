#include "oah_test/util/Input.hpp"
#include "oah_test/templates/CopyAssignInplace.tpp"

#include "oah/tables/HopscotchTable.hpp"
#include "oah/hashing/TabulationHashFamily.hpp"
#include "oah/resizeStrategies/NoResize.hpp"

using namespace oah;
using namespace oah_test;
using Key = int;
using Value = void;
using HashFamily = TabulationHashFamily<Key>;
using ResizeStrategy = NoResize;
static constexpr bool AssumeUniqueKeys = false;
static constexpr bool Analyzable = true;
static constexpr bool StoresHashFunctions = true;

using Generator = UniqueRandomGenerator<Key>;
using HashTable = HopscotchTable<Key, Value, 64, ResizeStrategy, AssumeUniqueKeys, StoresHashFunctions>;

int main(int argc, char** argv)
{
    CopyAssignInplaceUnitTestInput input(argc, argv);
    HashFamily family(input.seed);
    HashTable table(input.capacity, family);
    return copyAssignInplaceTest<HashTable, Generator>(table, input);
}