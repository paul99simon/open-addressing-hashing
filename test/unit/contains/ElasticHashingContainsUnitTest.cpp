#include "oah_test/util/Input.hpp"
#include "oah_test/templates/ContainsTest.tpp"

#include "oah/tables/ElasticTable.hpp"
#include "oah/probingStrategies/DoubleProbingStrategy.hpp"
#include "oah/hashing/TabulationHashFamily.hpp"
#include "oah/resizeStrategies/NoResize.hpp"

using namespace oah;
using namespace oah_test;

using HashFamily = TabulationHashFamily<int>;
using ProbingStrategy = PowerOfTwoDoubleProbing;
using ResizeStrategy = NoResize;
static constexpr bool AssumeUniqueKeys      = true;
static constexpr bool Analyzable            = true;
static constexpr bool StoreHashFunctions    = true;

using HashTable_D1 = ElasticTable<int, void, ProbingStrategy, 1, 4, ResizeStrategy, AssumeUniqueKeys, Analyzable, StoreHashFunctions>;
using HashTable_D2 = ElasticTable<int, void, ProbingStrategy, 2, 4, ResizeStrategy, AssumeUniqueKeys, Analyzable, StoreHashFunctions>;
using HashTable_D3 = ElasticTable<int, void, ProbingStrategy, 3, 4, ResizeStrategy, AssumeUniqueKeys, Analyzable, StoreHashFunctions>;
using HashTable_D4 = ElasticTable<int, void, ProbingStrategy, 4, 4, ResizeStrategy, AssumeUniqueKeys, Analyzable, StoreHashFunctions>;

int main(int argc, char** argv)
{
    ContainsUnitTestInput userInput(argc, argv);
    if(userInput.load_factor < 0.78125)
    {
        HashTable_D4 table(userInput.capacity);
        return containsTest<HashTable_D4, ContainsUnitTestInput>(table, userInput);
    }
    else if (userInput.load_factor < 0.8125)
    {
        HashTable_D3 table(userInput.capacity);
        return containsTest<HashTable_D3, ContainsUnitTestInput>(table, userInput);
    }
    else if (userInput.load_factor < 0.875)
    {
        HashTable_D2 table(userInput.capacity);
        return containsTest<HashTable_D2, ContainsUnitTestInput>(table, userInput);
    }
    else
    {
        HashTable_D1 table(userInput.capacity);
        return containsTest<HashTable_D1, ContainsUnitTestInput>(table, userInput);
    }
}