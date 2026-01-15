#include "ContainsUnitTest.hpp"

#include "tables/OpenAdressingTable.hpp"
#include "tables/hashing/TabulationHashFamily.hpp"
#include "tables/probingPolicies/ProbingPolicies.hpp"
#include "tables/resizePolicies/NoResize.hpp"

using HashFamily = TabulationHashFamily<int>;
using Probe = QuadraticProbing<0, 1>;
using HashTable = OpenAdressingTable<int, void, HashFamily, Probe, NoResize>;

int main(int argc, char** argv)
{
    auto userInput = handleUserInput(argc, argv);
    if(!userInput) return 1;
    size_t numElements = static_cast<size_t>(static_cast<double>(userInput->tableSize) * userInput->loadFactor) + 1;
    HashTable table = HashTable{userInput->tableSize};
    return containsTest<HashTable>(table, userInput.value());
}