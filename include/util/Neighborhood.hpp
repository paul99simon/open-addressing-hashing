#pragma once

#include <type_traits>
#include <cstddef>
#include <bitset>
#include <bit>

template<size_t N>
class Neighborhood
{
    private:
        static constexpr size_t no_lz = static_cast<size_t>(-1);
        static constexpr size_t msb = 1ULL << 63;
        using Bitmap = std::conditional_t<(N <= 64), uint64_t, std::bitset<N>>;

        Bitmap mask{};


    public:

        Neighborhood<N>& set(size_t i) requires (N <= 64)
        {
            mask |= (msb >> i);
            return *this;
        }

        Neighborhood<N>& reset(size_t i) requires (N <= 64)
        {
            mask &= (~(msb >> i));
            return *this;
        }
        
        bool test(size_t i) const requires (N <= 64)
        {
            return (mask & (msb >> i)) != 0;
        }

        size_t count_lz() const requires (N <= 64)
        {
            if(mask == 0) return no_lz;
            return std::countl_zero(mask);
        }
        
        bool all() const requires(N <= 64)
        {
            return mask == static_cast<uint64_t>(-1);  
        }

        bool any() const requires(N <= 64)
        {
            return mask != 0;  
        }
        
        bool none() const requires(N <= 64)
        {
            return mask == 0;  
        }

        Neighborhood<N>& set(size_t i) requires (N > 64)
        {
            mask.set(i);
            return *this;
        }

        Neighborhood<N>& reset(size_t i) requires (N > 64)
        {
            mask.reset(i);
            return *this;
        }

        bool test(size_t i) const requires(N > 64) {return mask.test(i);}
        bool all() const requires(N > 64) { return mask.all();}
        bool any() const requires(N > 64) { return mask.any();}
        bool none() const requires(N > 64) { return mask.none();}

        size_t count_lz() const requires(N > 64)
        {
            size_t count = 0;

            for (size_t offset = 0; offset < N; offset++)
            {
                if (! mask.test(offset))
                {
                    count++;
                    continue;
                }
                break;
            }

            return count;
        }

        Neighborhood<N>& operator=(const Neighborhood<N>& other)
        {
            mask = other.mask;
            return *this;
        }
};