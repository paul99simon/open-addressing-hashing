#include "oah_test/util/Input.hpp"
#include "oah_test/templates/CopyAssignInplace.tpp"

#include "oah/tables/OpenAddressingTable.hpp"
#include "oah/hashing/TabulationHashFamily.hpp"
#include "oah/probingStrategies/QuadraticProbingStrategy.hpp"
#include "oah/resizeStrategies/DoubleAtHalfAt.hpp"

using namespace oah;
using namespace oah_test;

using HashFamily = TabulationHashFamily<int>;
using Probe = PowerOfTwoQuadraticProbing;
using ResizeStrategy = DoubleAtHalfAt<120,20,80>;
using HashTable = OpenAddressingTable<int, void, Probe, ResizeStrategy>;

int main(int argc, char** argv)
{
    CopyAssignInplaceFuzzyTestInput userInput(argc, argv);
    userInput.seed = std::random_device{}();
    HashTable table = HashTable{};
    return copyAssignInplaceTest<HashTable, UniqueRandomGenerator<int>, CopyAssignInplaceFuzzyTestInput>(table, userInput);
}