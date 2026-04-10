#include "oah_test/util/Input.hpp"
#include "oah_test/templates/MoveAssignTest.tpp"

#include "oah/tables/OpenAddressingTable.hpp"
#include "oah/hashing/TabulationHashFamily.hpp"
#include "oah/probingStrategies/QuadraticProbingStrategy.hpp"
#include "oah/resizeStrategies/DoubleAtHalfAtPrime.hpp"

using namespace oah;
using namespace oah_test;

using HashFamily = TabulationHashFamily<int>;
using Probe = QuadraticProbing<>;
using ResizeStrategy = DoubleAtHalfAtPrime<120,20,80>;
using HashTable = OpenAddressingTable<int, void, Probe, ResizeStrategy>;

int main(int argc, char** argv)
{
    MoveAssignFuzzyTestInput userInput(argc, argv);
    userInput.seed = std::random_device{}();
    HashTable table = HashTable{};
    return moveAssignTest<HashTable, UniqueRandomGenerator<int>, MoveAssignFuzzyTestInput>(table, userInput);
}