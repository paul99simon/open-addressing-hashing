#include "oah_test/util/Input.hpp"
#include "oah_test/templates/RemoveTest.tpp"

#include "oah/tables/ElasticTable.hpp"
#include "oah/hashing/TabulationHashFamily.hpp"
#include "oah/probingStrategies/DoubleProbingStrategy.hpp"
#include "oah/resizeStrategies/DoubleAtHalfAt.hpp"

using namespace oah;
using namespace oah_test;
using namespace oah;
using namespace oah_test;

using HashFamily = TabulationHashFamily<int>;
using ResizeStrategy = DoubleAtHalfAt<120,20,80>;
using ProbingStrategy = PowerOfTwoDoubleProbing;
using HashTable = ElasticTable<int, void, ProbingStrategy, 4, 4, ResizeStrategy>;
int main(int argc, char** argv)
{
    RemoveFuzzyTestInput userInput(argc, argv);
    userInput.seed = std::random_device{}();
    HashTable table = HashTable();
    return removeTest<HashTable, RemoveFuzzyTestInput>(table, userInput);
}