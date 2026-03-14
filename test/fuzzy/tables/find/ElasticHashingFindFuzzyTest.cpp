#include "FindFuzzyTest.hpp"

#include "tables/ElasticTable.hpp"
#include "hashing/TabulationHashFamily.hpp"
#include "probingStrategies/DoubleProbingStrategy.hpp"
#include "resizeStrategies/DoubleAtHalfAtPrime.hpp"

using HashFamily = TabulationHashFamily<int>;
using ResizeStrategy = DoubleAtHalfAtPrime<120,20,80>;
using HashTable = ElasticTable<int, int, 4, 4, HashFamily, ResizeStrategy>;

int main(int argc, char** argv)
{
    auto userInput = handleUserInput(argc, argv);
    if(!userInput) return 1;
    HashTable table = HashTable();
    return findTest<HashTable>(table, userInput.value());
}