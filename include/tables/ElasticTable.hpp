#pragma once

#include <cstddef>
#include <optional>
#include <utility>
#include <bit>

#include <iostream>

#include "hashing/HashFamilyConcept.hpp"
#include "hashing/HashFunctionConcept.hpp"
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
    size_t DeltaPercent = 25,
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
        using Entry = ::Entry<Key, Value>;
        using Bucket = ::Bucket<Key, Value>;
        using HashFunction = HashFamily::hash_type;
        using RehashStrategy = LinearScanRehashStrategy;

        static constexpr size_t npos = static_cast<size_t>(-1);

        Bucket* array;

        size_t capacity = 0;
        size_t size = 0;
        size_t arrayCount = 0;

        std::array<size_t, 64> array_sizes;
        std::array<size_t, 64> start_indices;
        std::array<size_t, 64> end_indices;

        HashFamily family;
        std::vector<HashFunction> hashFunctions;
    public:
        class RehashAccess; /*forward declaration*/

    private:
        RehashAccess rehashAccess;

        void rehash_internal(size_t newCapacity) requires (std::is_same_v<ResizeStrategy, NoResize>)
        {
            RehashStrategy::rehash(rehashAccess, capacity);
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

        void computeIndices(std::array<size_t, 64> sizes, size_t arrayCount)
        {

            for(size_t i = 0; i < arrayCount; i++)
            {
                start_indices[i] = i == 0 ? 0 : end_indices[i-1];
                end_indices[i] = i == (arrayCount - 1) ? capacity : start_indices[i] + sizes[i];
            }
        }

        static size_t ceil_log2(size_t n)
        {
            if(n == 0) return 0;
            if(n == 1) return 1;

            size_t log2_n = sizeof(size_t) * 8 - 1 - std::countl_zero(n);
            if(! ((n & (n - 1)) == 0) )
            {
                log2_n++;
            }

            return log2_n;
        }

        static std::array<size_t, 64> getArraySizes(size_t capacity, size_t arrayCount)
        {
            std::array<size_t, 64> sizes{};
            
            size_t value = capacity;
            size_t sum = 0;
            
            for(int i = 0; i < arrayCount; i++)
            {
                value = value >> 1;
                sum += value;
                sizes[i] = value;
            }

            for(size_t i = 0 ; i < arrayCount; i++)
            {
                size_t index = arrayCount - i;
                if(sum == capacity) break;
                if(sum < capacity)
                {
                    sizes[index] = sizes[index] + 1;
                    sum++;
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

        //TODO: move computation of array sizes to its own header file so that it can be used when creating the table for computing the number of seeds
        ElasticTable(size_t capacity, std::vector<unsigned int> seeds) : 
            capacity(capacity),
            array(new Bucket[capacity]),
            arrayCount(ceil_log2(capacity)),
            array_sizes(getArraySizes(capacity, arrayCount)),
            size(0),
            family(HashFamily{}),
            hashFunctions(family.constructFunctions(seeds)),
            rehashAccess(*this)
        {
            computeIndices(array_sizes, arrayCount);

            for(size_t i = 0; i < arrayCount; i++)
            {
                std::cout << array_sizes[i] << " ";
            }
            std::cout << "\n";
        };

        ~ElasticTable()
        {
            delete[] array;
        }

        size_t getSize() const {return size;}

        size_t getCapacity() const {return capacity;}
};