#include "oah_test/util/Input.hpp"
#include "oah_test/templates/RemoveTest.tpp"

#include "oah/util/Partitioning.hpp"
#include "oah/tables/ElasticTable.hpp"
#include "oah/hashing/TabulationHashFamily.hpp"
#include "oah/probingStrategies/DoubleProbingStrategy.hpp"
#include "oah/resizeStrategies/NoResize.hpp"
using namespace oah;
using namespace oah_test;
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

int main(int argc, char** argv)
{
    RemoveUnitTestInput userInput(argc, argv);
    if(userInput.load_factor < 0.78125)
    {
        HashTable_D4 table(userInput.capacity);
        return removeTest<HashTable_D4, RemoveUnitTestInput>(table, userInput);
    }
    else if (userInput.load_factor < 0.8125)
    {
        HashTable_D3 table(userInput.capacity);
        return removeTest<HashTable_D3, RemoveUnitTestInput>(table, userInput);
    }
    else if (userInput.load_factor < 0.875)
    {
        HashTable_D2 table(userInput.capacity);
        return removeTest<HashTable_D2, RemoveUnitTestInput>(table, userInput);
    }
    else
    {
        HashTable_D1 table(userInput.capacity);
        return removeTest<HashTable_D1, RemoveUnitTestInput>(table, userInput);
    }
}