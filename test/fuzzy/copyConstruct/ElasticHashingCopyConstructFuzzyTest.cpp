#include "oah_test/util/Input.hpp"
#include "oah_test/templates/CopyConstructTest.tpp"

#include "oah/tables/ElasticTable.hpp"
#include "oah/probingStrategies/DoubleProbingStrategy.hpp"
#include "oah/hashing/TabulationHashFamily.hpp"
#include "oah/resizeStrategies/DoubleAtHalfAtPrime.hpp"

using namespace oah;
using namespace oah_test;

using Key = int;
using Value = void;
using HashFamily = TabulationHashFamily<int>;
using ProbingStrategy = LinearProbing;
using ResizeStrategy = DoubleAtHalfAtPrime<120,20,80>;
static constexpr bool AssumeUniqueKeys      = true;
static constexpr bool Analyzable            = true;
static constexpr bool StoreHashFunctions    = true;

using HashTable_D1 = ElasticTable<Key, Value, ProbingStrategy, 1, 4, ResizeStrategy, AssumeUniqueKeys, Analyzable, StoreHashFunctions>;
using HashTable_D2 = ElasticTable<Key, Value, ProbingStrategy, 2, 4, ResizeStrategy, AssumeUniqueKeys, Analyzable, StoreHashFunctions>;
using HashTable_D3 = ElasticTable<Key, Value, ProbingStrategy, 3, 4, ResizeStrategy, AssumeUniqueKeys, Analyzable, StoreHashFunctions>;
using HashTable_D4 = ElasticTable<Key, Value, ProbingStrategy, 4, 4, ResizeStrategy, AssumeUniqueKeys, Analyzable, StoreHashFunctions>;

int main(int argc, char** argv)
{
    CopyConstructFuzzyTestInput userInput(argc, argv);
    userInput.seed = std::random_device{}();

    if(userInput.size < 1000)
    {
        HashTable_D4 table = HashTable_D4{};
        return copyConstructTest<HashTable_D4, UniqueRandomGenerator<int>, CopyConstructFuzzyTestInput>(table, userInput);
    }
    else if (userInput.size < 10000)
    {
        HashTable_D3 table = HashTable_D3{};
        return copyConstructTest<HashTable_D3, UniqueRandomGenerator<int>, CopyConstructFuzzyTestInput>(table, userInput);
    }
    else if (userInput.size < 100000)
    {
        HashTable_D2 table = HashTable_D2{};
        return copyConstructTest<HashTable_D2, UniqueRandomGenerator<int>, CopyConstructFuzzyTestInput>(table, userInput);
    }
    else
    {
        HashTable_D1 table = HashTable_D1{};
        return copyConstructTest<HashTable_D1, UniqueRandomGenerator<int>, CopyConstructFuzzyTestInput>(table, userInput);
    }
}