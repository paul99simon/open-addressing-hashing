#include "FindUnitTest.hpp"

#include "tables/OpenAdressingTable.hpp"
#include "hashing/TabulationHashFamily.hpp"
#include "probingStrategies/LinearProbingStrategy.hpp"
#include "resizeStrategies/NoResize.hpp"

using HashFamily = TabulationHashFamily<int>;
using Probe = LinearProbing<1>;
using HashTable = OpenAdressingTable<int, int, HashFamily, Probe, NoResize>;

int main(int argc, char** argv)
{
    auto userInput = handleUserInput(argc, argv);
    if(!userInput) return 1;
    size_t numElements = static_cast<size_t>(static_cast<double>(userInput->tableSize) * userInput->loadFactor) + 1;
    HashTable table = HashTable{userInput->tableSize};
    return findTest<HashTable>(table, userInput.value());
}