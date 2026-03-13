#include "ContainsFuzzyTest.hpp"

#include "tables/ElasticTable.hpp"
#include "hashing/TabulationHashFamily.hpp"
#include "probingStrategies/DoubleProbingStrategy.hpp"
#include "resizeStrategies/DoubleAtHalfAtPrime.hpp"

using HashFamily = TabulationHashFamily<int>;
using Probe = PrimeDoubleProbing<7>;
using ResizeStrategy = DoubleAtHalfAtPrime<120,20,80>;
using HashTable = ElasticTable<int, void, 25, HashFamily, Probe, ResizeStrategy>;

int main(int argc, char** argv)
{
    auto userInput = handleUserInput(argc, argv);
    if(!userInput) return 1;
    HashTable table = HashTable();
    return containsTest<HashTable>(table, userInput.value());
}