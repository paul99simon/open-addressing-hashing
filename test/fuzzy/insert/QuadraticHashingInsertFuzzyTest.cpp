#include "oah_test/util/Input.hpp"
#include "oah_test/templates/InsertTest.tpp"

#include "oah/tables/OpenAddressingTable.hpp"
#include "oah/hashing/TabulationHashFamily.hpp"
#include "oah/probingStrategies/QuadraticProbingStrategy.hpp"
#include "oah/resizeStrategies/DoubleAtHalfAtPrime.hpp"

using namespace oah;
using namespace oah_test;
using namespace oah;
using namespace oah_test;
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