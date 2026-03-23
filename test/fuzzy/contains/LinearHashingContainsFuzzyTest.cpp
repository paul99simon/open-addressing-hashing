#include <random>

#include "util/Test.hpp"
#include "test/ContainsTest.hpp"

#include "tables/OpenAddressingTable.hpp"
#include "probingStrategies/LinearProbingStrategy.hpp"
#include "hashing/TabulationHashFamily.hpp"
#include "resizeStrategies/DoubleAtHalfAtPrime.hpp"

using namespace oah::test;

using namespace oah::hashing;
using namespace oah::probing_strategies;
using namespace oah::resize_strategies;
using namespace oah::tables;

using HashFamily = TabulationHashFamily<int>;
using Probe = LinearProbing;
using ResizeStrategy = DoubleAtHalfAtPrime<120,20,80>;
using HashTable = OpenAddressingTable<int, void, Probe, ResizeStrategy>;

int main(int argc, char** argv)
{
    ContainsFuzzyTestInput userInput(argc, argv);
    userInput.seed = std::random_device{}();
    HashTable table = HashTable();
    return containsTest<HashTable, ContainsFuzzyTestInput>(table, userInput);
}