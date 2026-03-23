#include <vector>
#include <iostream>

#include "util/Math.hpp"
#include "util/Partitioning.hpp"

#include "hashing/TabulationHashFamily.hpp"

using namespace oah::hashing;

int main(int argc, char** argv)
{
    TabulationHashFunction<int> function;
    std::cout << function.to_string() << std::endl;
}