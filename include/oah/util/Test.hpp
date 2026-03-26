#pragma once

#include <cstddef>
#include <limits>
#include <cmath>
#include <random>
#include <string>
#include <sstream>
#include <concepts>
#include <iomanip>

#include "oah/util/Type.hpp"
#include "oah/util/NumberGenerators.hpp"
#include "oah/tables/SetConcept.hpp"
#include "oah/tables/MapConcept.hpp"

namespace oah::test
{
    using namespace oah::test;
    using namespace oah::tables;
    using namespace oah::number_generators;

    static constexpr size_t npos = static_cast<size_t>(-1);
    static constexpr double NaN = std::numeric_limits<double>::quiet_NaN();

    template<typename Input>
    concept has_size_member = requires (Input input)
    {
        {input.size} -> std::convertible_to<size_t>;
    };

    namespace
    {
        static size_t extract_capacity(int argc, char** argv)
        {
            size_t result = npos;

            for (int i = 1; i < argc; i++)
            {
                std::string arg = argv[i];

                if ((arg == "--capacity" || arg == "-c") && i + 1 < argc)
                {
                    if (result == npos)
                    {
                        result = std::stoul(argv[++i]);
                    }
                    else
                    {
                        throw std::invalid_argument("--capacity, -c specified multiple times");
                    }
                }
            }
            if(result == 0) throw std::invalid_argument("--capacity, -c must be larger then 0");
            return result;
        }

        static double extract_load_factor(int argc, char** argv)
        {
            double result = NaN;

            for (int i = 1; i < argc; i++)
            {
                std::string arg = argv[i];

                if ((arg == "--load_factor" || arg == "-l") && i + 1 < argc)
                {
                    if(std::isnan(result))
                    {
                        result = std::stod(argv[++i]);
                    }
                    else
                    {
                        throw std::invalid_argument("argument --load_factor, -l specified multiple times");
                    }
                }
            }
            if (result <= 0.0 || result >= 1.0)
            {
                throw std::invalid_argument("argument --load_factor, -l must be in (0, 1)");
            }
            return result;
        }

        static size_t extract_size(int argc, char** argv)
        {
            size_t result = npos;
            for (int i = 1; i < argc; i++)
            {
                std::string arg = argv[i];

                if ((arg == "--size" || arg == "-n") && i + 1 < argc)
                {
                    if (result == npos)
                    {
                        result = std::stoul(argv[++i]);
                    }
                    else
                    {
                        throw std::invalid_argument("argument --size, -n specified multiple times");
                    }
                }
            }
            if(result == 0) throw std::invalid_argument("argument --size, -n must be larger then 0");
            return result;
        }

        unsigned int extract_seed(int argc, char** argv)
        {
            std::optional<unsigned int> result;

            for (int i = 1; i < argc; i++)
            {
                std::string arg = argv[i];

                if ((arg == "--seed" || arg == "-s") && i + 1 < argc)
                {
                    if (!result.has_value())
                    {
                        result = static_cast<unsigned int>(std::stoul(argv[++i]));
                    }
                    else
                    {
                        throw std::invalid_argument("argument --seed, -s specified multiple times");
                    }
                }
            }
            return result.value_or(0);
        }

        static double extract_percentage(int argc, char** argv)
        {
            double result = NaN;

            for (int i = 1; i < argc; i++)
            {
                std::string arg = argv[i];

                if ((arg == "--percentage" || arg == "-p") && i + 1 < argc)
                {
                    if(std::isnan(result))
                    {
                        result = std::stod(argv[++i]);
                    }
                    else
                    {
                        throw std::invalid_argument("argument --percentage | -p specified multiple times");
                    }
                }
            }
            if (result < 0.0 || result > 1.0)
            {
                throw std::invalid_argument("argument --percentage, -p must be in [0, 1]");
            }
            return result;
        }
    }

    struct InsertUnitTestInput
    {
        size_t capacity = npos;
        size_t size = npos;              
        unsigned int seed = 0;;

        InsertUnitTestInput(int argc, char** argv)
        {
            capacity            = extract_capacity(argc, argv);
            double load_factor  = extract_load_factor(argc, argv);
            seed                = extract_seed(argc, argv);

            if (capacity == npos)  throw std::invalid_argument("argument --capacity, -l is missing");
            if(std::isnan(load_factor)) throw std::invalid_argument("argument --load_factor, -l is missing");
            size = static_cast<size_t>(std::round(static_cast<double>(capacity) * load_factor));
        }
    };

    struct InsertFuzzyTestInput 
    {
        size_t size = npos;
        unsigned int seed = 0;

        InsertFuzzyTestInput(int argc, char** argv)
        {
            size = extract_size(argc, argv);
            seed = extract_seed(argc, argv);
            
            if (size == npos) throw std::invalid_argument("argument --size, -n is missing");
        }
    };
    
    namespace
    {
        struct NotInsertUnitTestInput
        {
            size_t capacity = 0;
            size_t size = 0;
            double percentage = NaN;
            unsigned int seed = 0;
        
            NotInsertUnitTestInput(int argc, char** argv)
            {
                capacity            = extract_capacity(argc, argv);
                double load_factor  = extract_load_factor(argc, argv);
                percentage          = extract_percentage(argc, argv);
                seed                = extract_seed(argc, argv);


                if (capacity == npos)       throw std::invalid_argument("argument --capacity, -l is missing");
                if(std::isnan(load_factor)) throw std::invalid_argument("argument --load_factor, -l is missing");
                if(std::isnan(percentage))  throw std::invalid_argument("argument --percentage, -p is missing");
                size = static_cast<size_t>(std::round(static_cast<double>(capacity) * load_factor));
            }
        };

        struct NotInsertFuzzyTestInput
        {
            size_t size = 0;
            double percentage = NaN;
            unsigned int seed = 0;
        
            NotInsertFuzzyTestInput(int argc, char** argv)
            {
                size        = extract_size(argc, argv);
                percentage  = extract_percentage(argc, argv);
                seed        = extract_seed(argc, argv);


                if (size == npos) throw std::invalid_argument("argument --size, -n is missing");
                if(std::isnan(percentage))  throw std::invalid_argument("argument --percentage, -p is missing");
            }
        };
    }

    using ContainsUnitTestInput = NotInsertUnitTestInput;
    using FindUnitTestInput     = NotInsertUnitTestInput;
    using RemoveUnitTestInput   = NotInsertUnitTestInput;

    using ContainsFuzzyTestInput = NotInsertFuzzyTestInput;
    using FindFuzzyTestInput     = NotInsertFuzzyTestInput;
    using RemoveFuzzyTestInput   = NotInsertFuzzyTestInput;


    struct Progress
    {
        private:
            std::size_t total;
            std::size_t width;
            std::size_t step;
            std::size_t last = 0;

        public:

            explicit Progress(std::size_t total, std::size_t width = 50) : total(total), width(width)
            {
                step = std::max<std::size_t>(1, total / 100);
            }
            
            void update(std::size_t current)
            {
                if (current == last || current % step != 0) return;
                last = current;

                double ratio = static_cast<double>(current) / static_cast<double>(total);
                std::size_t filled = static_cast<std::size_t>(ratio * width);

                std::cout << "\r[";
                for (std::size_t i = 0; i < width; ++i)
                    std::cout << (i < filled ? '=' : ' ');
                std::cout << "] "
                            << std::setw(3) << current << "/" << total << " " << static_cast<int>(ratio * 100) << "%";
                std::cout.flush();
            }

            void finish()
            {
                std::cout << "\r[";
                for (std::size_t i = 0; i < width; ++i)
                    std::cout << "=";
                std::cout << "] " << total << "/" << total << " 100%\n";
            }
    };

    template<typename HashTable>
    requires SetConcept<HashTable>
    void fill(HashTable& table, const std::vector<typename HashTable::key_type>& keys)
    {
        using Key = HashTable::key_type;
        static constexpr size_t  npos = static_cast<size_t>(-1);

        for(size_t i = 0; i < keys.size() ; i++)
        {
            if(table.insert(keys[i]) == npos)
            {
                std::ostringstream oss;
                oss << "Inserting the " << i << "th element " << keys[i] << " failed";
                throw std::runtime_error(oss.str());
            }
        }
    }

    template<typename HashTable>
    requires MapConcept<HashTable>
    void fill(HashTable& table, const std::vector<std::pair<typename HashTable::key_type, typename HashTable::value_type>>& pairs)
    {
        using Key = HashTable::key_type;
        using Value = HashTable::value_type;

        static constexpr size_t  npos = static_cast<size_t>(-1);

        for(size_t i = 0; i <  pairs.size(); i++)
        {
            if(table.insert(pairs[i].first, pairs[i].second) == npos)
            {
                std::ostringstream oss;
                oss << "Inserting the " << i << "th element (" << pairs[i].first << ", " << pairs[i].second << ") failed";
                throw std::runtime_error(oss.str());
            }
        }
    }

    template<typename HashTable>
    requires SetConcept<HashTable>
    void remove(HashTable& table, const std::vector<typename HashTable::key_type>& keys)
    {
        using Key = HashTable::key_type;
        using Value = HashTable::value_type;

        static constexpr size_t  npos = static_cast<size_t>(-1);

        for(size_t i = 0; i <  keys.size(); i++)
        {
            if(table.insert(keys[i].first, keys[i].second) == npos)
            {
                std::ostringstream oss;
                oss << "Removing the " << i << "th element (" << keys[i].first << ", " << keys[i].second << ") failed";
                throw std::runtime_error(oss.str());
            }
        }
    }

    template<typename HashTable>
    requires MapConcept<HashTable>
    void remove(HashTable& table, const std::vector<typename HashTable::key_type>& keys)
    {
        using Key = HashTable::key_type;
        using Value = HashTable::value_type;

        static constexpr size_t  npos = static_cast<size_t>(-1);

        for(size_t i = 0; i <  keys.size(); i++)
        {
            if(table.remove(keys[i]) == npos)
            {
                std::ostringstream oss;
                oss << "Removing the " << i << "th element (" << keys[i].first << ", " << keys[i].second << ") failed";
                throw std::runtime_error(oss.str());
            }
        }
    }
}