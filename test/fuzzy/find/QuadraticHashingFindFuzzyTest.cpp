#include "util/Test.hpp"
#include "test/FindTest.hpp"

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
using ResizeStrategy = DoubleAtHalfAtPrime<120,20,80>;
using HashTable = OpenAddressingTable<int, int, Probe, ResizeStrategy>;

int main(int argc, char** argv)
{
    FindFuzzyTestInput userInput(argc, argv);
    userInput.seed = std::random_device{}();
    HashTable table = HashTable();
    return findTest<HashTable, FindFuzzyTestInput>(table, userInput);
}