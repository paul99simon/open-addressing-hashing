#include "oah_test/util/Input.hpp"
#include "oah_test/templates/CopyAssignInplace.tpp"

#include "oah/tables/HopscotchTable.hpp"
#include "oah/hashing/TabulationHashFamily.hpp"
#include "oah/resizeStrategies/DoubleAtHalfAt.hpp"

using namespace oah;
using namespace oah_test;

using HashFamily = TabulationHashFamily<int>;
using ResizeStrategy = DoubleAtHalfAt<120,20,80>;
using HashTable = HopscotchTable<int, void, 64, ResizeStrategy>;

int main(int argc, char** argv)
{
    CopyAssignInplaceFuzzyTestInput userInput(argc, argv);
    userInput.seed = std::random_device{}();
    HashTable table = HashTable{};
    return copyAssignInplaceTest<HashTable, UniqueRandomGenerator<int>, CopyAssignInplaceFuzzyTestInput>(table, userInput);
}