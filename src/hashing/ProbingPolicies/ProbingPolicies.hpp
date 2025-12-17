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

template<size_t H = 7>
struct PrimeDoubleHashing
{
    size_t operator()(size_t hash1, size_t i, size_t size) const
    {
        size_t hash2 = H - (hash1 % H);
        return (hash1 + i * hash2) % size;
    }
}; 

// The template constants are used to guarantee the odd step size property.
// MULTIPLIER_B and SHIFT_S help generate an independent second hash value.
template<uint32_t MULTIPLIER_B = 1664525U, int SHIFT_S = 12>
struct PowerOfTwoDoubleHashing
{
    size_t operator()(size_t hash1_raw, size_t i, size_t size) const
    {
        uint32_t scrambled = (uint32_t)hash1_raw * MULTIPLIER_B;
        uint32_t step_size = scrambled >> SHIFT_S; 
        uint32_t hash2 = step_size | 1;
        uint64_t step_product = (uint64_t)i * hash2;
        
        return ((size_t)hash1_raw + step_product) & (size - 1);
    }
};