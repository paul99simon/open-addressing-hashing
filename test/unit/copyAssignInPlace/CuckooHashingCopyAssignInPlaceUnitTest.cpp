#include "oah_test/util/Input.hpp"
#include "oah_test/util/TestDispatcher.hpp"

#include "oah/tables/CuckooTable.hpp"
#include "oah/hashing/TabulationHashFamily.hpp"
#include "oah/resizeStrategies/NoResize.hpp"

using namespace oah;
using namespace oah_test;

static constexpr size_t Arity = 4;
using InsertStrategy = CuckooRandomWalkInsert<Arity, 42>;
using HashTable = CuckooTable<int, void, Arity, InsertStrategy, NoResize, true>;

int main(int argc, char** argv)
{
    UnitTestInput userInput(argc, argv);
    return dispatch_test<HashTable, UnitTestInput, TestType::COPY_ASSIGN_INPLACE>(userInput);
}