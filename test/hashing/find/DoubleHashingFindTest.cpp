#include "FindTest.hpp"
#include "OpenAdressingTable.hpp"
#include "ProbingPolicies/ProbingPolicies.hpp"
#include "ResizePolicies/NoResize.hpp"

using Hash = std::hash<int>;
using DoubleHashing = PrimeDoubleHashing<7>;
using HashTable = OpenAdressingTable<int, int, Hash, DoubleHashing, NoResize>;

int main(int argc, char** argv)
{
    auto userInput = handleUserInput(argc, argv);
    if(!userInput) return 1;
    size_t numElements = static_cast<size_t>(static_cast<double>(userInput->tableSize) * userInput->loadFactor) + 1;
    HashTable table = HashTable{userInput->tableSize};
    return findTest<HashTable>(table, numElements, userInput->testPercentage);
}