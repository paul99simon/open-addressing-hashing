#pragma once 
#include <functional>
#include <cstddef>

template <typename T>
concept ProbingPolicyConcept = requires(T a, size_t h, size_t i, size_t n)
{
    { a(h, i, n) } -> std::convertible_to<size_t>;
};

template <int c1 = 1>
struct LinearProbing
{
    size_t operator()(size_t h, size_t i, size_t size) const
    {
        return (h + c1 * i) % size;
    }
};
    
template <int c1 = 0, int c2 = 1>
struct QuadraticProbing
{
    size_t operator()(size_t h, size_t i, size_t size) const
    {
        return (h + c1 * i + c2 * i * i) % size;
    }
};

template<size_t H>
struct DoubleHashing
{
    size_t operator()(size_t hash1, size_t i, size_t size) const
    {
        size_t hash2 = H - (hash1 % H);
        return (hash1 + i * hash2) % size;
    }
}; 
