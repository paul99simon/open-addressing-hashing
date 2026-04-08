#include "oah/util/Test.hpp"
#include "oah/test/RemoveTest.hpp"

#include "oah/tables/ElasticTable.hpp"
#include "oah/hashing/TabulationHashFamily.hpp"
#include "oah/probingStrategies/DoubleProbingStrategy.hpp"
#include "oah/resizeStrategies/DoubleAtHalfAtPrime.hpp"

using namespace oah;

using namespace oah;

using HashFamily = TabulationHashFamily<int>;
using ResizeStrategy = DoubleAtHalfAtPrime<120,20,80>;
using HashTable = ElasticTable<int, void, 4, 4, ResizeStrategy>;

int main(int argc, char** argv)
{
    RemoveFuzzyTestInput userInput(argc, argv);
    userInput.seed = std::random_device{}();
    HashTable table = HashTable();
    return removeTest<HashTable, RemoveFuzzyTestInput>(table, userInput);
}