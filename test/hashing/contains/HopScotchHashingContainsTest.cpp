#include "ContainsTest.hpp"
#include "HopScotchTable.hpp"
#include "ProbingPolicies/ProbingPolicies.hpp"
#include "ResizePolicies/NoResize.hpp"

using Hash = std::hash<int>;
using HopScotchHashTable = HopScotchTable<int, void, 32, Hash,  NoResize>;

int main(int argc, char** argv)
{
    auto userInput = handleUserInput(argc, argv);
    if(!userInput) return 1;
    size_t numElements = static_cast<size_t>(static_cast<double>(userInput->tableSize) * userInput->loadFactor) + 1;
    HopScotchHashTable table = HopScotchHashTable{userInput->tableSize};
    return containsTest<HopScotchHashTable>(table, numElements, userInput->testPercentage);
}