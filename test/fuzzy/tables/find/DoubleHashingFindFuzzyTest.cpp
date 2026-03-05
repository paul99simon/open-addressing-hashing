#include "FindFuzzyTest.hpp"

#include "tables/OpenAdressingTable.hpp"
#include "tables/hashing/TabulationHashFamily.hpp"
#include "tables/probingPolicies/ProbingPolicies.hpp"
#include "tables/resizePolicies/DoubleAtHalfAtPrime.hpp"

using HashFamily = TabulationHashFamily<int>;
using Probe = PrimeDoubleProbing<7>;
using ResizePolicy = DoubleAtHalfAtPrime<120,20,80>;
using HashTable = OpenAdressingTable<int, int, HashFamily, Probe, ResizePolicy>;

int main(int argc, char** argv)
{
    auto userInput = handleUserInput(argc, argv);
    if(!userInput) return 1;
    HashTable table = HashTable();
    return findTest<HashTable>(table, userInput.value());
}