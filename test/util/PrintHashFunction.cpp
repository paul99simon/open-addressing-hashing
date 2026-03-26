#include <vector>
#include <iostream>

#include "oah/util/Math.hpp"
#include "oah/util/Partitioning.hpp"

#include "oah/hashing/TabulationHashFamily.hpp"

using namespace oah::hashing;

int main(int argc, char** argv)
{
    TabulationHashFunction<int> function;
    std::cout << function.to_string() << std::endl;
}