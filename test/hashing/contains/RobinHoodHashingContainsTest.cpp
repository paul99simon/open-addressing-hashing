#include "ContainsTest.hpp"
#include "RobinHoodTable.hpp"
#include "ProbingPolicies/ProbingPolicies.hpp"
#include "ResizePolicies/NoResize.hpp"

using Hash = std::hash<int>;
using DoubleHashing = PrimeDoubleHashing<7>;
using RobinHoodHashTable = RobinHoodTable<int, void, Hash, DoubleHashing, NoResize>;

int main(int argc, char** argv)
{
    auto userInput = handleUserInput(argc, argv);
    if(!userInput) return 1;
    size_t numElements = static_cast<size_t>(static_cast<double>(userInput->tableSize) * userInput->loadFactor) + 1;
    RobinHoodHashTable table = RobinHoodHashTable{userInput->tableSize};
    return containsTest<RobinHoodHashTable>(table, numElements, userInput->testPercentage);
}