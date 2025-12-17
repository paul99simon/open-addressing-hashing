#include "InsertTest.hpp"
#include "RobinHoodTable.hpp"
#include "ProbingPolicies/ProbingPolicies.hpp"
#include "ResizePolicies/NoResize.hpp"

using Hash = std::hash<int>;
using DoubleHashing = PrimeDoubleHashing<7>;
using RobinHoodHashTable = RobinHoodTable<int, int, Hash, DoubleHashing, NoResize>;

int main(int argc, char** argv)
{
    try
    {
        if(argc == 3)
        {
            size_t tableSize = std::stoul(argv[1]);
            double loadFactor = std::stod(argv[2]);
            
            if (loadFactor <= 0.0 || loadFactor >= 1.0)
            {
                std::cerr << "Load factor must be in (0, 1)\n";
                return 1;
            }

            size_t numElements = static_cast<size_t>(static_cast<double>(tableSize) * loadFactor) + 1;
            std::cout << tableSize << " elements insertion test:\n";
            RobinHoodHashTable table = RobinHoodHashTable{tableSize};
            return testInsert<RobinHoodHashTable, int, int>(table, numElements);
        }
        else
        {
            std::cerr << "Number of arguments should be 2 \n";
            return 1;
        }
    }
    catch (const std::exception& e)
    {
        std::cerr << "Invalid argument for table size " << argv[1] << " " << argv[2] << "\n";
        return 1; 
    }
}