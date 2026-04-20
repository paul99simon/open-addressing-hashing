#include <iostream>
#include <vector>

#include "oah/tables/ElasticTable.hpp"
#include "oah/probingStrategies/DoubleProbingStrategy.hpp"
#include "oah/hashing/TabulationHashFamily.hpp"
#include "oah/resizeStrategies/NoResize.hpp"

#include "oah_test/util/Input.hpp"
#include "oah_test/templates/MoveConstructTest.tpp"
#include "oah_test/util/NumberGenerators.hpp"

using namespace oah;
using namespace oah_test;
using Key = int;
using Value = void;
using HashFamily = TabulationHashFamily<int>;
using ProbingStrategy = PowerOfTwoDoubleProbing;
using ResizeStrategy = NoResize;
static constexpr bool AssumeUniqueKeys      = true;
static constexpr bool Analyzable            = true;
static constexpr bool StoreHashFunctions    = true;

using HashTable_D1 = ElasticTable<Key, Value, ProbingStrategy, 1, 4, ResizeStrategy, AssumeUniqueKeys, Analyzable, StoreHashFunctions>;
using HashTable_D2 = ElasticTable<Key, Value, ProbingStrategy, 2, 4, ResizeStrategy, AssumeUniqueKeys, Analyzable, StoreHashFunctions>;
using HashTable_D3 = ElasticTable<Key, Value, ProbingStrategy, 3, 4, ResizeStrategy, AssumeUniqueKeys, Analyzable, StoreHashFunctions>;
using HashTable_D4 = ElasticTable<Key, Value, ProbingStrategy, 4, 4, ResizeStrategy, AssumeUniqueKeys, Analyzable, StoreHashFunctions>;
using Generator = UniqueRandomGenerator<Key>;

int main(int argc, char** argv)
{
    MoveConstructUnitTestInput input(argc, argv);
    HashFamily family(input.seed);

    if(input.load_factor < 0.78125)
    {
        HashTable_D4 table(input.capacity, family);
        return moveConstructTest<HashTable_D4, Generator>(table, input);
    }
    else if (input.load_factor < 0.8125)
    {
        HashTable_D3 table(input.capacity, family);
        return moveConstructTest<HashTable_D3, Generator>(table, input);
    }
    else if (input.load_factor < 0.875)
    {
        HashTable_D2 table(input.capacity, family);
        return moveConstructTest<HashTable_D2, Generator>(table, input);
    }
    else
    {
        HashTable_D1 table(input.capacity, family);
        return moveConstructTest<HashTable_D1, Generator>(table, input);
    }
}
