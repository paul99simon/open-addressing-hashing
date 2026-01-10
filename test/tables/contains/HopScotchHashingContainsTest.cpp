#include "ContainsTest.hpp"

#include "tables/HopScotchTable.hpp"
#include "tables/hashing/TabulationHashFamily.hpp"
#include "tables/probingPolicies/ProbingPolicies.hpp"
#include "tables/resizePolicies/NoResize.hpp"

using HashFamily = TabulationHashFamily<int>;
using HopScotchHashTable = HopScotchTable<int, void, 32, HashFamily,  NoResize>;

int main(int argc, char** argv)
{
    auto userInput = handleUserInput(argc, argv);
    if(!userInput) return 1;
    size_t numElements = static_cast<size_t>(static_cast<double>(userInput->tableSize) * userInput->loadFactor) + 1;
    HopScotchHashTable table = HopScotchHashTable{userInput->tableSize};
    return containsTest<HopScotchHashTable>(table, userInput.value());
}