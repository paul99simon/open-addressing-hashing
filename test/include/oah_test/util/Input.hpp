#pragma once

#include <vector>
#include <string>
#include <stdexcept>

#include "oah/core/Core.hpp"

namespace oah_test
{
    using namespace oah;
using namespace oah_test;
    namespace
    {
        inline std::vector<std::string> extract_arguments(int argc, char** argv, std::string short_form, std::string long_form)
        {
            std::vector<std::string> results;
            bool found = false;

            for (int i = 1; i < argc; i++)
            {
                std::string arg = argv[i];

                if (arg == short_form || arg == long_form)
                {
                    if (found) throw std::invalid_argument("argument " + long_form + ", " + short_form + " specified multiple times");
                    found = true;

                    while (i + 1 < argc && argv[i + 1][0] != '-')
                    {
                        results.push_back(argv[++i]);
                    }
                }
            }
            return results;
        }

        inline size_t extract_capacity(int argc, char** argv)
        {
            std::vector<std::string> string_vec = extract_arguments(argc, argv, "-c" , "--capacity");
            if(string_vec.size() != 1) return npos;
            return std::stol(string_vec[0]);
        }

        inline double extract_load_factor(int argc, char** argv)
        {
            std::vector<std::string> string_vec = extract_arguments(argc, argv, "-l" , "--load_factor");
            if(string_vec.size() != 1) return NaN;
            return std::stod(string_vec[0]);
        }

        inline size_t extract_size(int argc, char** argv)
        {
            std::vector<std::string> string_vec = extract_arguments(argc, argv, "-n" , "--size");
            if(string_vec.size() != 1) return npos;
            return std::stol(string_vec[0]);
        }

        inline unsigned int extract_seed(int argc, char** argv)
        {
            std::vector<std::string> string_vec = extract_arguments(argc, argv, "-s" , "--seed");
            if(string_vec.size() != 1) return 0;
            return std::stol(string_vec[0]);
        }

        inline double extract_percentage(int argc, char** argv)
        {
            std::vector<std::string> string_vec = extract_arguments(argc, argv, "-p" , "--percentage");
            if(string_vec.size() != 1) return NaN;
            return std::stod(string_vec[0]);
        }
    }
    
    struct InsertUnitTestInput
    {
        size_t capacity = npos;
        double load_factor;
        size_t size = npos;              
        unsigned int seed = 0;;

        InsertUnitTestInput(int argc, char** argv)
        {
            capacity            = extract_capacity(argc, argv);
            load_factor         = extract_load_factor(argc, argv);
            seed                = extract_seed(argc, argv);

            if (capacity == npos)                           throw std::invalid_argument("argument --capacity, -l is missing");

            if(std::isnan(load_factor))                     throw std::invalid_argument("argument --load_factor, -l is missing");
            if (load_factor < 0.0 || load_factor > 1.0)     throw std::invalid_argument("argument --load_factor, -l must be in [0, 1]");

            size = static_cast<size_t>(std::round(static_cast<double>(capacity) * load_factor));
        }
    };

    using CopyConstructUnitTestInput        = InsertUnitTestInput;
    using CopyAssignUnitTestInput           = InsertUnitTestInput;
    using CopyAssignInplaceUnitTestInput    = InsertUnitTestInput;
    using MoveConstructUnitTestInput        = InsertUnitTestInput;
    using MoveAssignUnitTestInput           = InsertUnitTestInput;
    using SwapUnitTestInput                 = InsertUnitTestInput;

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
    
    using CopyConstructFuzzyTestInput       = InsertFuzzyTestInput;
    using CopyAssignFuzzyTestInput          = InsertFuzzyTestInput;
    using CopyAssignInplaceFuzzyTestInput   = InsertFuzzyTestInput;
    using MoveConstructFuzzyTestInput       = InsertFuzzyTestInput;
    using MoveAssignFuzzyTestInput          = InsertFuzzyTestInput;
    using SwapFuzzyTestInput                = InsertFuzzyTestInput;

    namespace
    {
        struct NotInsertUnitTestInput
        {
            size_t capacity = 0;
            size_t size = 0;
            double load_factor = NaN;
            double percentage = NaN;
            unsigned int seed = 0;
        
            NotInsertUnitTestInput(int argc, char** argv)
            {
                capacity    = extract_capacity(argc, argv);
                load_factor = extract_load_factor(argc, argv);
                percentage  = extract_percentage(argc, argv);
                seed        = extract_seed(argc, argv);

                if (capacity == npos)       throw std::invalid_argument("argument --capacity, -l is missing");

                if(std::isnan(load_factor)) throw std::invalid_argument("argument --load_factor, -l is missing");
                if (load_factor < 0.0 || load_factor > 1.0)   throw std::invalid_argument("argument --load_factor, -l must be in [0, 1]");
                
                if(std::isnan(percentage))  throw std::invalid_argument("argument --percentage, -p is missing");
                if (percentage < 0.0 || percentage > 1.0)   throw std::invalid_argument("argument --percentage, -p must be in [0, 1]");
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

                if (size == npos)                           throw std::invalid_argument("argument --size, -n is missing");
                if(std::isnan(percentage))                  throw std::invalid_argument("argument --percentage, -p is missing");
                if (percentage < 0.0 || percentage > 1.0)   throw std::invalid_argument("argument --percentage, -p must be in [0, 1]");
            }
        };
    }

    using ContainsUnitTestInput = NotInsertUnitTestInput;
    using FindUnitTestInput     = NotInsertUnitTestInput;
    using RemoveUnitTestInput   = NotInsertUnitTestInput;

    using ContainsFuzzyTestInput = NotInsertFuzzyTestInput;
    using FindFuzzyTestInput     = NotInsertFuzzyTestInput;
    using RemoveFuzzyTestInput   = NotInsertFuzzyTestInput;
}