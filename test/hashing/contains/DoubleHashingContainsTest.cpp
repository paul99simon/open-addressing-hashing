#include "ContainsTest.hpp"
#include "OpenAdressingTable.hpp"
#include "ProbingPolicies/ProbingPolicies.hpp"
#include "ResizePolicies/NoResize.hpp"

using Hash = std::hash<int>;
using DoubleHashing = PrimeDoubleHashing<7>;
using DoubleHashTable = OpenAdressingTable<int, void, Hash, DoubleHashing, NoResize>;

int main(int argc, char** argv)
{
    auto userInput = handleUserInput(argc, argv);
    if(!userInput) return 1;
    size_t numElements = static_cast<size_t>(static_cast<double>(userInput->tableSize) * userInput->loadFactor) + 1;
    DoubleHashTable table = DoubleHashTable{userInput->tableSize};
    return containsTest<DoubleHashTable>(table, numElements, userInput->testPercentage);
}