#include <iostream>
#include <vector>

#include "util/TypeInfo.hpp"
#include "util/FillToLoadFactor.hpp"
#include "util/MathUtil.hpp"
#include "util/userInput/InsertUserInput.hpp"
#include "benchmark/probeComplexity/AverageProbeComplexity.hpp"

#include "tables/ElasticTable.hpp"
#include "hashing/TabulationHashFamily.hpp"
#include "resizeStrategies/NoResize.hpp"

using HashFamily = TabulationHashFamily<int>;
using HashTable = ElasticTable<int, void, 2, 4, HashFamily, NoResize, true>;

int main(int argc, char** argv)
{
    try
    {
        InsertUserInput userInput(argc, argv);
        size_t partitions = MathUtil::ceil_log2(userInput.capacity);
        std::vector<unsigned int> seeds(partitions, static_cast<unsigned int>(userInput.seed));
        HashTable table{userInput.capacity, seeds};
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
