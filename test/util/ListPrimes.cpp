#include <iostream>
#include "oah/util/Math.hpp"

using namespace oah::math;

int main(int argc, char** argv)
{

    if(argc != 2)
    {
        std::cerr << "Usage: " << argv[0] << " <number of primes to generate>\n";
        return 1;
    }

    size_t limit = std::stoull(argv[1]);
    size_t count = 0;
    size_t prime = 0;

    while(prime < limit)
    {
        prime = nextPrime(prime + 1);
        count++;
        std::cout << count << "," << prime << "\n";
    }

}