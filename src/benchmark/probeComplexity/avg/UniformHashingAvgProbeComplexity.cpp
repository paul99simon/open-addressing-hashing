#include <iostream>

#include "util/TypeInfo.hpp"
#include "util/FillToLoadFactor.hpp"
#include "util/userInput/InsertUserInput.hpp"
#include "benchmark/probeComplexity/AverageProbeComplexity.hpp"

#include "tables/OpenAdressingTable.hpp"
#include "hashing/TabulationHashFamily.hpp"
#include "probingStrategies/UniformProbingStrategy.hpp"
#include "resizeStrategies/NoResize.hpp"

using HashFamily = TabulationHashFamily<int>;
using Probe = UniformProbingStrategy;
static constexpr bool Analyzable = true;
using HashTable = OpenAdressingTable<int, void, HashFamily, Probe, NoResize, Analyzable>;

int main(int argc, char** argv)
{
    try
    {
        InsertUserInput userInput(argc, argv);
        HashTable table = HashTable{userInput.capacity};
        fillToLoadFactor(table, userInput.loadFactor, userInput.seed);
        double result = avg_probeComplexity(table);
        std::cout << type_name<HashTable>() << ";" << userInput.seed << ";" << table.getCapacity() << ";" << userInput.loadFactor << ";" << result << std::endl;
        return 0;
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
