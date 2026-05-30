#include "oah_test/util/Input.hpp"
#include "oah_test/util/TestDispatcher.hpp"

#include "oah/util/Partitioning.hpp"
#include "oah/tables/ElasticTable.hpp"
#include "oah/probingStrategies/DoubleProbingStrategy.hpp"
#include "oah/resizeStrategies/NoResize.hpp"

using namespace oah;
using namespace oah_test;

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
    UnitTestInput userInput(argc, argv);

    if(userInput.load_factor < 0.78125)
    {
        return dispatch_test<HashTable_D4, UnitTestInput, TestType::INSERT>(userInput);
    }
    else if (userInput.load_factor < 0.8125)
    {
        return dispatch_test<HashTable_D3, UnitTestInput, TestType::INSERT>(userInput);
    }
    else if (userInput.load_factor < 0.875)
    {
        return dispatch_test<HashTable_D2, UnitTestInput, TestType::INSERT>(userInput);
    }
    else
    {
        return dispatch_test<HashTable_D1, UnitTestInput, TestType::INSERT>(userInput);
    }
}