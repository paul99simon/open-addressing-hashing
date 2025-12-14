#include <iostream>


#include "LinearProbingHashTable.hpp"
#include "ResizePolicies/DoubleAt70HalfAt20.hpp"


int main(int argc, char** argv)
{
    LinearProbingHashTable<int, bool, DoubleAt70HalfAt20<8>> myTable{10};


    for(int i = 0 ; i < 100 ; i++)
    {
        std::cout << myTable.insert(1 + i * 10, true) << "\n";
    }

    std::cout<< myTable.contains(11) << "\n";
    std::cout<< myTable.contains(12) << "\n";

    std::cout<< myTable.find(11) << "\n";
    std::cout<< myTable.find(12) << "\n";

}