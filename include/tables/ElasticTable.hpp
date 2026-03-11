#pragma once

#include <cstddef>
#include <optional>
#include <bit>

#include "hashing/HashFamilyConcept.hpp"
#include "probingStrategies/ProbingStrategyConcept.hpp"
#include "rehashStrategies/RehashStrategyConcept.hpp"
#include "resizeStrategies/ResizeStrategyConcept.hpp"

#include "entry/Entry.hpp"
#include "hashing/StdHashFamily.hpp"
#include "probingStrategies/LinearProbingStrategy.hpp"
#include "rehashStrategies/LinearScanRehashStrategy.hpp"
#include "resizeStrategies/NoResize.hpp"
#include "util/Neighborhood.hpp"

enum BucketState {EMPTY, OCCUPIED, DELETED};

template<typename Key, typename Value>
struct Bucket
{
    Entry<Key, Value> entry;
    BucketState state = BucketState::EMPTY;
};

template <
    typename Key,
    typename Value = void,
    double Delta = 0.25,
    typename HashFamily = StdHashFamily<Key>,
    typename ProbingStrategy = LinearProbing<1>,
    typename ResizeStrategy = NoResize,
    bool Analyzable = false
>
requires
    std::equality_comparable<Key> &&
    HashFamilyConcept<HashFamily, Key> &&
    ProbingStrategyConcept<ProbingStrategy> &&
    ResizeStrategyConcept<ResizeStrategy>
class ElasticTable
{
    private:
        using Entry = Entry<Key, Value>;
        using Bucket = Bucket<Key, Value>;
        using RehashStrategy = LinearScanRehashStrategy;

        static constexpr size_t npos = static_cast<size_t>(-1);

        Bucket* array;

        size_t capacity = 0;
        size_t size = 0;
        size_t arrayCount = 0;

        std::array<size_t, 64> start_indices;
        std::array<size_t, 64> end_indices;

        HashFamily family;
        std::array<HashFunction, 64> hashFunctions;
    public:
        class RehashAccess; /*forward declaration*/

    private:
        RehashAccess rehashAccess;

        void rehash_internal(size_t newCapacity) requires (std::is_same_v<ResizeStrategy, NoResize>)
        {
            RehashStrategy::rehash(capacity);
        }

        size_t contains_internal(const Key& key) const
        {
            return npos;
        }

        size_t insert_internal(const Entry& entry)
        {
            return npos;
        };

        size_t insert_common(const Entry& entry) requires (!std::is_same_v<ResizeStrategy, NoResize>)
        {
            return npos;
        }

        size_t insert_common(const Entry& entry) requires (std::is_same_v<ResizeStrategy, NoResize>)
        {
            return npos;
        }

        std::array<size_t, 64> getArraySizes(size_t n)
        {
            std::array<size_t, 64> sizes{};
            
            if(n == 0) return sizes;

            size_t log2_n = sizeof(size_t) * 8 - 1 - std::countl_zero(n);
            size_t value = n;
            size_t sum = 0;
            
            for(int i = 0; i < log2_n; i++)
            {
                value = value >> 1;
                sum += value;
                sizes[i] = value;
            }

            size_t i = log2_n - 1;

            while(sum != n)
            {
                if(sum < n)
                {
                    sizes[i] = sizes[i] + 1;
                    i--;
                }
                else
                {
                    sizes[i] = sizes[i] - 1;
                    i--;
                }
            }
            return sizes;
        }

    public:
        using key_type = Key;
        using value_type = Value;
        using entry_type = Entry;

        class RehashAccess
        {
            private:
                friend class ElasticTable;
                ElasticTable& table;
                explicit RehashAccess(ElasticTable& table) : table(table) {}
        
            public:
                using bucket_type = ElasticTable::Bucket;
                using bucketState = BucketState;
                using entry_type = ElasticTable::entry_type;
                using resize_strategy = ResizeStrategy;
                
                size_t insert(Entry& entry)
                {
                    return table.insert_internal(entry);
                }

                size_t getCapacity()
                {
                    return table.capacity;
                }

                Bucket* getArray() const
                {
                    return table.array;
                }

                void replaceArray(Bucket* array, size_t capacity)
                {
                    table.capacity = capacity;
                    table.array = array;
                    table.hashFunctions = table.family.constructFunctions();
                }
        };

        static_assert(RehashStrategyConcept<RehashStrategy, RehashAccess>);

        ElasticTable(size_t capacity)
        {

        };

        size_t getSize() const {return size;}

        size_t getCapacity() const {return capacity;}
};
