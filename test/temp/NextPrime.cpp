#include <iostream>
#include "oah/util/Math.hpp"

using namespace oah;

int main(int argc, char** argv)
{

    if(argc != 2)
    {
        std::cerr << "Usage: " << argv[0] << " <number>" << std::endl;
        return 1;
    }

    size_t number = std::stoull(argv[1]);
    size_t prime = nextPrime(number);
    std::cout << prime << std::endl;
}