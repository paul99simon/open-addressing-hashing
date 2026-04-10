#include "oah_test/util/Input.hpp"
#include "oah_test/templates/CopyConstructTest.tpp"

#include "oah/tables/HopScotchTable.hpp"
#include "oah/hashing/TabulationHashFamily.hpp"
#include "oah/resizeStrategies/DoubleAtHalfAtPrime.hpp"

using namespace oah;
using namespace oah_test;

using HashFamily = TabulationHashFamily<int>;
using ResizeStrategy = DoubleAtHalfAtPrime<120,20,80>;
using HashTable = HopScotchTable<int, void, 64, ResizeStrategy>;

int main(int argc, char** argv)
{
    CopyConstructFuzzyTestInput userInput(argc, argv);
    userInput.seed = std::random_device{}();
    HashTable table = HashTable{};
    return copyConstructTest<HashTable, UniqueRandomGenerator<int>, CopyConstructFuzzyTestInput>(table, userInput);
}