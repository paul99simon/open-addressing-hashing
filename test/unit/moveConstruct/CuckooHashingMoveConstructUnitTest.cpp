#include <iostream>
#include <vector>

#include "oah/tables/CuckooTable.hpp"
#include "oah/hashing/TabulationHashFamily.hpp"
#include "oah/resizeStrategies/NoResize.hpp"

#include "oah_test/util/Input.hpp"
#include "oah_test/templates/MoveConstructTest.tpp"
#include "oah_test/util/NumberGenerators.hpp"

using namespace oah;
using namespace oah_test;
using Key = int;
using Value = void;
using HashFamily = TabulationHashFamily<Key>;
static constexpr size_t Arity = 4;
using InsertStrategy = CuckooRandomWalkInsert<Arity, 42>;
using HashTable = CuckooTable<Key, Value, Arity, InsertStrategy, NoResize, true>;
using Generator = UniqueRandomGenerator<Key>;

int main(int argc, char** argv)
{
    MoveConstructUnitTestInput input(argc, argv);
    HashFamily family(input.seed);
    HashTable table(input.capacity, family);
    return moveConstructTest<HashTable, Generator>(table, input);
}
