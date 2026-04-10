#include <vector>
#include <chrono>
#include <iostream>

#include "oah/util/Math.hpp"
#include "oah/util/Partitioning.hpp"

#include "oah/hashing/XXH3HashFamily.hpp"
#include "oah/hashing/TabulationHashFamily.hpp"

using namespace oah;

using Clock = std::chrono::high_resolution_clock;

template<typename Func>
void test_hash(const std::string& name, Func& func)
{
    std::vector<int> data;
    for (int i = 0; i < 100000; i++)
        data.push_back(i * 2654435761u);

    volatile std::size_t sink = 0;

    auto start = Clock::now();

    for (const auto& v : data)
        sink ^= func(v);

    auto end = Clock::now();

    auto ns = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();

    std::cout << "----------------------\n";
    std::cout << name << "\n";
    std::cout << "Time: " << ns / 1e6 << " ms\n";
    std::cout << "Avg: " << ns / (double)data.size() << " ns/hash\n";
}

int main()
{
    XXH3HashFunction<int> xxh(1234);
    TabulationHashFunction<int> tab(1234);

    std::cout << xxh.to_string() << "\n";
    std::cout << tab.to_string() << "\n";

    test_hash("XXH3", xxh);
    test_hash("Tabulation", tab);

    return 0;
}