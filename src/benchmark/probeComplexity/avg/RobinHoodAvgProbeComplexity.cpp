#include <iostream>

#include "util/FillToLoadFactor.hpp"
#include "util/userInput/InsertUserInput.hpp"
#include "benchmark/probeComplexity/AverageProbeComplexity.hpp"

#include "tables/RobinHoodTable.hpp"
#include "hashing/TabulationHashFamily.hpp"
#include "probingStrategies/DoubleProbingStrategy.hpp"
#include "resizeStrategies/NoResize.hpp"

using HashFamily = TabulationHashFamily<int>;
using Probe = PrimeDoubleProbing<7>;
using HashTable = RobinHoodTable<int, void, HashFamily, Probe, NoResize>;

int main(int argc, char** argv)
{
    try
    {
        InsertUserInput userInput(argc, argv);
        HashTable table = HashTable{userInput.capacity};
        fillToLoadFactor(table, userInput.loadFactor, userInput.seed);
        double result = avg_probeComplexity(table);

        std::cout << result << "\n";
        return 0;
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
        return 1;
    }
}