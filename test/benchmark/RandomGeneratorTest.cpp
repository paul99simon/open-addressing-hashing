#include <iostream>
#include "util/RandomGenerator.hpp"

int main(int argc, char** argv)
{
    RandomGenerator<size_t> generator{};

    for(int i = 0 ; i < 10 ; i++)
    {
        std::cout << generator.nextKey() << "\n";
    }
}