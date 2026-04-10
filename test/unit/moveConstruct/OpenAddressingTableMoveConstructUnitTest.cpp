#include <iostream>
#include <vector>

#include "oah/tables/OpenAddressingTable.hpp"
#include "oah/probingStrategies/LinearProbingStrategy.hpp"
#include "oah/resizeStrategies/NoResize.hpp"

using namespace oah;
using namespace oah_test;
using HashTable = OpenAddressingTable<int, void, LinearProbing, NoResize>;

int main()
{
    HashTable original(10);
    std::vector<int> keys = {1, 2, 3, 4, 5};

    // Insert keys into original
    for (int key : keys) {
        original.insert(key);
    }

    size_t original_size = original.size();

    // Test move constructor
    HashTable moved = std::move(original);

    // Check moved has the keys
    if (moved.size() != original_size) {
        std::cout << "Move constructor failed: size mismatch\n";
        return 1;
    }

    for (int key : keys) {
        if (!moved.contains(key)) {
            std::cout << "Move constructor failed: missing key " << key << "\n";
            return 1;
        }
    }

    // Check original is empty (or in valid moved-from state)
    // Assuming moved-from table has size 0
    if (original.size() != 0) {
        std::cout << "Move constructor failed: original not emptied\n";
        return 1;
    }

    std::cout << "Move constructor test passed\n";
    return 0;
}