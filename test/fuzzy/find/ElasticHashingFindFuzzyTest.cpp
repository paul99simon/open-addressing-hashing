#include "oah_test/util/Input.hpp"
#include "oah_test/templates/FindTest.tpp"

#include "oah/util/Partitioning.hpp"
#include "oah/tables/ElasticTable.hpp"
#include "oah/hashing/TabulationHashFamily.hpp"
#include "oah/probingStrategies/DoubleProbingStrategy.hpp"
#include "oah/resizeStrategies/DoubleAtHalfAtPrime.hpp"

using namespace oah;
using namespace oah_test;
using namespace oah;
using namespace oah_test;
using HashFamily = TabulationHashFamily<int>;
using ResizeStrategy = DoubleAtHalfAtPrime<120,20,80>;
using ProbingStrategy = LinearProbing;
using HashTable = ElasticTable<int, int, ProbingStrategy, 4, 4, ResizeStrategy>;

int main(int argc, char** argv)
{
    FindFuzzyTestInput userInput(argc, argv);
    userInput.seed = std::random_device{}();
    HashTable table = HashTable();
    return findTest<HashTable, FindFuzzyTestInput>(table, userInput);
}