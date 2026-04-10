#include "oah_test/util/Input.hpp"
#include "oah_test/templates/RemoveTest.tpp"

#include "oah/tables/CuckooTable.hpp"
#include "oah/hashing/TabulationHashFamily.hpp"
#include "oah/resizeStrategies/NoResize.hpp"

using namespace oah;
using namespace oah_test;
using namespace oah;
using namespace oah_test;
static constexpr size_t Arity = 4;
using InsertStrategy = CuckooRandomWalkInsert<Arity, 42>;
using HashTable  = CuckooTable<int, void, Arity, InsertStrategy, NoResize>;

int main(int argc, char** argv)
{
    RemoveUnitTestInput userInput(argc, argv);
    HashTable table(userInput.capacity);
    return removeTest<HashTable, RemoveUnitTestInput>(table, userInput);
}