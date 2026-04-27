#include "oah_test/util/Input.hpp"
#include "oah_test/templates/CopyAssignInplace.tpp"

#include "oah/tables/CuckooTable.hpp"
#include "oah/hashing/TabulationHashFamily.hpp"
#include "oah/resizeStrategies/DoubleAtHalfAt.hpp"

using namespace oah;
using namespace oah_test;

using HashFamily = TabulationHashFamily<int>;
static constexpr size_t Arity = 4;
using InsertStrategy = CuckooRandomWalkInsert<Arity, 42>;
using ResizeStrategy = DoubleAtHalfAt<120,20,80>;
using HashTable = CuckooTable<int, void, Arity, InsertStrategy, ResizeStrategy, true>;

int main(int argc, char** argv)
{
    CopyAssignInplaceFuzzyTestInput userInput(argc, argv);
    userInput.seed = std::random_device{}();
    HashTable table = HashTable{};
    return copyAssignInplaceTest<HashTable, UniqueRandomGenerator<int>, CopyAssignInplaceFuzzyTestInput>(table, userInput);
}