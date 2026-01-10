#include <iostream>
#include "util/UniqueRandomGenerator.hpp"

int main(int argc, char** argv)
{
    UniqueRandomGenerator<size_t> generator{};

    for(int i = 0 ; i < 10 ; i++)
    {
        std::cout << generator.nextKey() << "\n";
    }
}