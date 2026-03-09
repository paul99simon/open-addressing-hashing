#include "FindFuzzyTest.hpp"

#include "tables/OpenAdressingTable.hpp"
#include "hashing/TabulationHashFamily.hpp"
#include "probingStrategies/QuadraticProbingStrategy.hpp"
#include "resizeStrategies/DoubleAtHalfAtPrime.hpp"

using HashFamily = TabulationHashFamily<int>;
using Probe = QuadraticProbing<0,1>;
using ResizeStrategy = DoubleAtHalfAtPrime<120,20,80>;
using HashTable = OpenAdressingTable<int, int, HashFamily, Probe, ResizeStrategy>;

int main(int argc, char** argv)
{
    auto userInput = handleUserInput(argc, argv);
    if(!userInput) return 1;
    HashTable table = HashTable();
    return findTest<HashTable>(table, userInput.value());
}