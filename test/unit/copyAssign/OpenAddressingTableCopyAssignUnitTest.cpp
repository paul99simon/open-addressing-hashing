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

    HashTable copy(10);
    copy.insert(10); // Add different key

    // Test copy assignment
    copy = original;

    // Check size
    if (copy.size() != original.size()) {
        std::cout << "Copy assignment failed: size mismatch\n";
        return 1;
    }

    // Check contains
    for (int key : keys) {
        if (!copy.contains(key)) {
            std::cout << "Copy assignment failed: missing key " << key << "\n";
            return 1;
        }
    }

    // Check old key is gone
    if (copy.contains(10)) {
        std::cout << "Copy assignment failed: old key still present\n";
        return 1;
    }

    // Modify original and check copy is independent
    original.insert(6);
    if (copy.contains(6)) {
        std::cout << "Copy assignment failed: copy affected by original modification\n";
        return 1;
    }

    if (copy.size() == original.size()) {
        std::cout << "Copy assignment failed: copy size changed with original\n";
        return 1;
    }

    std::cout << "Copy assignment test passed\n";
    return 0;
}