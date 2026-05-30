#include "oah_test/util/Input.hpp"
#include "oah_test/util/TestDispatcher.hpp"

#include "oah/tables/ElasticTable.hpp"
#include "oah/probingStrategies/DoubleProbingStrategy.hpp"
#include "oah/hashing/TabulationHashFamily.hpp"
#include "oah/resizeStrategies/DoubleAtHalfAt.hpp"

using namespace oah;
using namespace oah_test;

using ProbingStrategy = PowerOfTwoDoubleProbing;
using ResizeStrategy = DoubleAtHalfAt<120,20,80>;
static constexpr bool AssumeUniqueKeys      = true;
static constexpr bool Analyzable            = true;
static constexpr bool StoreHashFunctions    = true;

using HashTable = ElasticTable<int, void, ProbingStrategy, 4, 4, ResizeStrategy, AssumeUniqueKeys, Analyzable, StoreHashFunctions>;

int main(int argc, char** argv)
{
    FuzzyTestInput userInput(argc, argv);
    userInput.seed = std::random_device{}();
    return dispatch_test<HashTable, FuzzyTestInput, TestType::COPY_CONSTRUCT>(userInput);
}