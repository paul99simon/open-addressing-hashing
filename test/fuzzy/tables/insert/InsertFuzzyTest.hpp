#pragma once

#include <iostream>
#include <random>
#include <optional>

#include "concepts/SetConcept.hpp"

#include "util/RandomGenerator.hpp"
#include "util/Progress.hpp"

struct UserInput
{
    size_t n = 0;
};

inline std::optional<UserInput> handleUserInput(int argc, char** argv)
{
    UserInput input;

    for (int i = 1; i < argc; ++i)
    {
        std::string arg = argv[i];

        if ((arg == "--number" || arg == "-n") && i + 1 < argc)
        {
            input.n = std::stoul(argv[++i]);
        }
        else
        {
            std::cerr << "Unknown or incomplete flag: " << arg << "\n";
            return std::nullopt;
        }
    }

    if (input.n == 0)
    {
        std::cerr << "number of elements to be inserted must be greater then 0\n";
        return std::nullopt;
    }
    return input;
}

template<typename HashTable>
requires HashSetConcept<HashTable>
int insertTest(HashTable& table, UserInput input)
{
    using Key = HashTable::key_type;

    RandomGenerator<Key> generator;
    
    std::cout << "Inserting " << input.n << "Elements..." << "\n";
    Progress progress(input.n);

    for(size_t i = 0 ; i < input.n ; i++)
    {
        Key key = static_cast<Key>(generator.nextKey());

        size_t location = table.insert(key);
        if(location == static_cast<size_t>(-1))
        {
            std::cout << "Insertion failed at element " << i << "\n";
            return -1;
        }
        progress.update(i + 1);
    }
    progress.finish();
    return 0;
}