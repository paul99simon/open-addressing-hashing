#pragma once

#include <cstddef>
#include <iostream>

struct InsertUserInput
{
    size_t capacity = 0;
    double loadFactor = 0.0;
    unsigned int seed = 0;

    InsertUserInput(int argc, char** argv)
    {
        for (int i = 1; i < argc; ++i)
        {
            std::string arg = argv[i];

            if ((arg == "--number" || arg == "-n") && i + 1 < argc)
            {
                capacity = std::stoul(argv[++i]);
            }
            else if ((arg == "--loadfactor" || arg == "-l") && i + 1 < argc)
            {
                loadFactor = std::stod(argv[++i]);
            }
            else if ((arg == "--seed" || arg == "-s") && i + 1 < argc)
            {
                seed = std::stoul(argv[++i]);
            }
            else
            {
                throw std::invalid_argument("Unknown or incomplete flag: " + arg);
            }
        }

        if (capacity == 0)
        {
            throw std::invalid_argument("Table size must be greater than 0");
        }

        if (loadFactor <= 0.0 || loadFactor >= 1.0)
        {
            throw std::invalid_argument("Load factor must be in (0, 1)");
        }

        if(seed == 0)
        {
            seed = std::random_device{}();
        }
    }
};