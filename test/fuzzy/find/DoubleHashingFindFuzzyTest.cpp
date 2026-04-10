#include "oah_test/util/Input.hpp"
#include "oah_test/templates/FindTest.tpp"

#include "oah/tables/OpenAddressingTable.hpp"
#include "oah/hashing/TabulationHashFamily.hpp"
#include "oah/probingStrategies/DoubleProbingStrategy.hpp"
#include "oah/resizeStrategies/DoubleAtHalfAtPrime.hpp"

using namespace oah;
using namespace oah_test;
using namespace oah;
using namespace oah_test;
using HashFamily = TabulationHashFamily<int>;
using Probe = PrimeDoubleProbing<7>;
using ResizeStrategy = DoubleAtHalfAtPrime<120,20,80>;
using HashTable = OpenAddressingTable<int, int, Probe, ResizeStrategy>;

int main(int argc, char** argv)
{
    FindFuzzyTestInput userInput(argc, argv);
    userInput.seed = std::random_device{}();
    HashTable table = HashTable();
    return findTest<HashTable, FindFuzzyTestInput>(table, userInput);
}