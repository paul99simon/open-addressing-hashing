#include "oah/util/Test.hpp"
#include "oah/test/InsertTest.hpp"

#include "oah/util/Partitioning.hpp"
#include "oah/tables/ElasticTable.hpp"
#include "oah/hashing/TabulationHashFamily.hpp"
#include "oah/probingStrategies/DoubleProbingStrategy.hpp"
#include "oah/resizeStrategies/NoResize.hpp"

using namespace oah::test;

using namespace oah::hashing;
using namespace oah::probing_strategies;
using namespace oah::resize_strategies;
using namespace oah::tables;

using HashTable_D1 = ElasticTable<int, void, 1, 4, NoResize>;
using HashTable_D2 = ElasticTable<int, void, 2, 4, NoResize>;
using HashTable_D3 = ElasticTable<int, void, 3, 4, NoResize>;
using HashTable_D4 = ElasticTable<int, void, 4, 4, NoResize>;

int main(int argc, char** argv)
{
    InsertUnitTestInput userInput(argc, argv);
    if(userInput.load_factor < 0.78125)
    {
        HashTable_D4 table(userInput.capacity);
        return insertTest<HashTable_D4, InsertUnitTestInput>(table, userInput);
    }
    else if (userInput.load_factor < 0.8125)
    {
        HashTable_D3 table(userInput.capacity);
        return insertTest<HashTable_D3, InsertUnitTestInput>(table, userInput);
    }
    else if (userInput.load_factor < 0.875)
    {
        HashTable_D2 table(userInput.capacity);
        return insertTest<HashTable_D2, InsertUnitTestInput>(table, userInput);
    }
    else
    {
        HashTable_D1 table(userInput.capacity);
        return insertTest<HashTable_D1, InsertUnitTestInput>(table, userInput);
    }
}