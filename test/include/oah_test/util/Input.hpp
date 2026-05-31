#pragma once

#include <vector>
#include <string>
#include <stdexcept>
#include <optional>
#include <string_view>

#include "oah/core/Core.hpp"
#include "oah_test/util/Registry.hpp"

namespace oah_test
{
    using namespace oah;
    using namespace oah_test;

    namespace
    {
        template<typename T>
        T unwrapInputOption(const std::optional<T>& opt, std::string_view msg)
        {
            if(!opt.has_value()) throw std::invalid_argument(std::string(msg));
            return opt.value();
        }

        template<typename T>
        T unwrapInputOption(const std::optional<T>& opt, const T& defaultValue)
        {
            return opt.value_or(defaultValue);
        }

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

        inline std::optional<size_t> extract_capacity(int argc, char** argv)
        {
            std::vector<std::string> string_vec = extract_arguments(argc, argv, "-c" , "--capacity");
            if(string_vec.size() != 1) return std::nullopt;
            return std::stol(string_vec[0]);
        }

        inline std::optional<double> extract_load_factor(int argc, char** argv)
        {
            std::vector<std::string> string_vec = extract_arguments(argc, argv, "-l" , "--load_factor");
            if(string_vec.size() != 1) return std::nullopt;
            return std::stod(string_vec[0]);
        }

        inline std::optional<size_t> extract_size(int argc, char** argv)
        {
            std::vector<std::string> string_vec = extract_arguments(argc, argv, "-n" , "--size");
            if(string_vec.size() != 1) return std::nullopt;
            return std::stol(string_vec[0]);
        }

        inline std::optional<unsigned int> extract_seed(int argc, char** argv)
        {
            std::vector<std::string> string_vec = extract_arguments(argc, argv, "-s" , "--seed");
            if(string_vec.size() != 1) return std::nullopt;
            return std::stol(string_vec[0]);
        }

        inline std::optional<double> extract_percentage(int argc, char** argv)
        {
            std::vector<std::string> string_vec = extract_arguments(argc, argv, "-p" , "--percentage");
            if(string_vec.size() != 1) return std::nullopt;
            return std::stod(string_vec[0]);
        }


        inline std::optional<HashFamilyType> extract_hash_family_type(int argc, char** argv)
        {
            std::vector<std::string> string_vec = extract_arguments(argc, argv, "-f", "--hashfamily");
            if(string_vec.size() != 1) return std::nullopt;

            const std::string& input = string_vec[0]; 

            for (const auto& entry : hash_families<int>) // Key type irrelevant for lookup
            {
                if (entry.name == input)
                return entry.hash_family_type;
            }

            return std::nullopt;
        }
    }
    
    struct UnitTestInput
    {
        size_t capacity = npos;
        double load_factor;
        size_t size = npos;              
        HashFamilyType hash_family_type;
        unsigned int seed = 0;
        std::optional<double> percentage;

        UnitTestInput(int argc, char** argv)
        {
            capacity            = unwrapInputOption(extract_capacity(argc, argv), "argument --capacity, -l is missing");
            load_factor         = unwrapInputOption(extract_load_factor(argc, argv), "argument --load_factor, -l is missing");
            seed                = unwrapInputOption<unsigned int>(extract_seed(argc, argv), 0);
            hash_family_type    = unwrapInputOption(extract_hash_family_type(argc, argv), HashFamilyType::TABULATION_HASH);
            percentage          = extract_percentage(argc, argv);

            if (load_factor < 0.0 || load_factor > 1.0)     throw std::invalid_argument("argument --load_factor, -l must be in [0, 1]");
            if(percentage.has_value())
            {
                if (percentage < 0.0 || percentage > 1.0)   throw std::invalid_argument("argument --percentage,  -p must be in [0, 1]");
            }
            size = static_cast<size_t>(std::round(static_cast<double>(capacity) * load_factor));
        }
    };

    struct FuzzyTestInput 
    {
        size_t size = npos;
        unsigned int seed = 0;
        HashFamilyType hash_family_type;
        std::optional<double> percentage;

        FuzzyTestInput(int argc, char** argv)
        {
            size                = unwrapInputOption(extract_size(argc, argv), "argument --size, -n is missing");
            hash_family_type    = unwrapInputOption(extract_hash_family_type(argc, argv), HashFamilyType::TABULATION_HASH);
            seed                = unwrapInputOption<unsigned int>(extract_seed(argc, argv), 0);
            percentage          = extract_percentage(argc, argv);

            if(percentage.has_value())
            {
                if (percentage < 0.0 || percentage > 1.0)   throw std::invalid_argument("argument --percentage,  -p must be in [0, 1]");
            }
        }
    };
    
}