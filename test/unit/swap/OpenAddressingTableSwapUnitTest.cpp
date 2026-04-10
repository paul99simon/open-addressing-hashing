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
    HashTable table1(10);
    std::vector<int> keys1 = {1, 2, 3};

    HashTable table2(10);
    std::vector<int> keys2 = {4, 5, 6};

    // Insert keys
    for (int key : keys1) {
        table1.insert(key);
    }
    for (int key : keys2) {
        table2.insert(key);
    }

    size_t size1 = table1.size();
    size_t size2 = table2.size();

    // Test swap
    std::swap(table1, table2);

    // Check sizes swapped
    if (table1.size() != size2 || table2.size() != size1) {
        std::cout << "Swap failed: size mismatch\n";
        return 1;
    }

    // Check contents swapped
    for (int key : keys1) {
        if (!table2.contains(key)) {
            std::cout << "Swap failed: table2 missing key " << key << "\n";
            return 1;
        }
        if (table1.contains(key)) {
            std::cout << "Swap failed: table1 still has key " << key << "\n";
            return 1;
        }
    }

    for (int key : keys2) {
        if (!table1.contains(key)) {
            std::cout << "Swap failed: table1 missing key " << key << "\n";
            return 1;
        }
        if (table2.contains(key)) {
            std::cout << "Swap failed: table2 still has key " << key << "\n";
            return 1;
        }
    }

    std::cout << "Swap test passed\n";
    return 0;
}