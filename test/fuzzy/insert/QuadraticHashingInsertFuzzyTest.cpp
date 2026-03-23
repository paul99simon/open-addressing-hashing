#include "util/Test.hpp"
#include "test/InsertTest.hpp"

#include "tables/OpenAddressingTable.hpp"
#include "hashing/TabulationHashFamily.hpp"
#include "probingStrategies/QuadraticProbingStrategy.hpp"
#include "resizeStrategies/DoubleAtHalfAtPrime.hpp"

using namespace oah::test;

using namespace oah::hashing;
using namespace oah::probing_strategies;
using namespace oah::resize_strategies;
using namespace oah::tables;

using HashFamily = TabulationHashFamily<int>;
using Probe = QuadraticProbing<0,1>;
using ResizeStrategy = DoubleAtHalfAtPrime<20,70>;
using HashTable = OpenAddressingTable<int, void, Probe, ResizeStrategy>;

int main(int argc, char** argv)
{
    InsertFuzzyTestInput userInput(argc, argv);
    userInput.seed = std::random_device{}();
    HashTable table = HashTable{};
    return insertTest<HashTable, InsertFuzzyTestInput>(table, userInput);
}