#include "ContainsFuzzyTest.hpp"

#include "tables/HopScotchTable.hpp"
#include "hashing/TabulationHashFamily.hpp"
#include "resizeStrategies/DoubleAtHalfAtPrime.hpp"

using HashFamily = TabulationHashFamily<int>;
using ResizeStrategy = DoubleAtHalfAtPrime<120,20,80>;
using HashTable = HopScotchTable<int, void, 64, HashFamily, ResizeStrategy>;

int main(int argc, char** argv)
{
    auto userInput = handleUserInput(argc, argv);
    if(!userInput) return 1;
    HashTable table = HashTable();
    return containsTest<HashTable>(table, userInput.value());
}