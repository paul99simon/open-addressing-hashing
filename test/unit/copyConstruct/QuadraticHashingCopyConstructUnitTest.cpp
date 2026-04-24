#include <iostream>
#include <vector>

#include "oah/tables/OpenAddressingTable.hpp"
#include "oah/hashing/TabulationHashFamily.hpp"
#include "oah/probingStrategies/QuadraticProbingStrategy.hpp"
#include "oah/resizeStrategies/NoResize.hpp"

#include "oah_test/util/Input.hpp"
#include "oah_test/templates/CopyConstructTest.tpp"
#include "oah_test/util/NumberGenerators.hpp"

using namespace oah;
using namespace oah_test;
using Key = int;
using Value = void;
using HashFamily = TabulationHashFamily<Key>;
using ProbingStrategy = PrimeQuadraticProbing<>;
using ResizeStrategy = NoResize;
static constexpr bool AssumeUniqueKeys = false;
static constexpr bool Analyzable = true;
static constexpr bool StoresHashFunctions = true;

using Generator = UniqueRandomGenerator<Key>;
using HashTable = OpenAddressingTable<Key, Value, ProbingStrategy, ResizeStrategy, AssumeUniqueKeys, Analyzable, StoresHashFunctions>;

int main(int argc, char** argv)
{
    CopyConstructUnitTestInput input(argc, argv);
    HashFamily family(input.seed);
    HashTable table(input.capacity, family);
    return copyConstructTest<HashTable, Generator>(table, input);
}
