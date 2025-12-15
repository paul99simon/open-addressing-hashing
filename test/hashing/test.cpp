#include <iostream>


#include "OpenAdressingTable.hpp"
#include "DoubleAt70HalfAt20.hpp"

using Hash = std::hash<int>;
using Probe = DoubleHashing<7>;


int main(int argc, char** argv)
{
    
    OpenAdressingTable<int, bool, Hash, Probe, NoResize> myTable{11};


    for(int i = 0 ; i < 11 ; i++)
    {
        std::cout << myTable.insert(1 + i * 10, true) << "\n";
    }

    std::cout<< myTable.contains(11) << "\n";
    std::cout<< myTable.contains(12) << "\n";

    std::cout<< myTable.find(11) << "\n";
    std::cout<< myTable.find(12) << "\n";

}