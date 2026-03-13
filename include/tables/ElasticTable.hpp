#pragma once

#include <cstddef>
#include <optional>
#include <utility>
#include <bit>
#include <vector>

#include <iostream>

#include "util/MathUtil.hpp"
#include "util/Partitioning.hpp"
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
        size_t partitionsCount = 0;

        std::vector<size_t> partition_sizes;
        std::vector<size_t> start_indices;
        std::vector<size_t> end_indices;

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
                    table.partitionsCount = MathUtil::ceil_log2(table.capacity);
                    
                    table.hashFunctions = table.family.constructFunctions(std::vector<unsigned int>(partitionsCount, 0));
                    Partitioning::compute_halfing_partition_sizes(capacity, partitionsCount, partition_sizes);
                    Partitioning::computePartitionBoundaries(partition_sizes, start_indices, end_indices);
                    table.array = array;
                }
        };

        static_assert(RehashStrategyConcept<RehashStrategy, RehashAccess>);

        ElasticTable(size_t capacity, std::vector<unsigned int> seeds) : 
            capacity(capacity),
            array(new Bucket[capacity]),
            partitionsCount(MathUtil::ceil_log2(capacity)),
            size(0),
            family(HashFamily{}),
            hashFunctions(family.constructFunctions(seeds)),
            rehashAccess(*this)
        {
            partition_sizes.reserve(64);
            start_indices.reserve(64);
            end_indices.reserve(64);

            Partitioning::compute_halfing_partition_sizes(capacity, partitionsCount, partition_sizes);
            Partitioning::computePartitionBoundaries(partition_sizes, start_indices, end_indices);
        }

        ElasticTable() : ElasticTable(101, std::vector<unsigned int>(7,0)) {}

        ~ElasticTable() {delete[] array;}

        size_t getSize() const {return size;}

        size_t getCapacity() const {return capacity;}

        size_t insert(const Key& key) requires (std::is_same_v<Value, void>)
        {
            Entry entry {key};
            return insert_common(entry);
        }

        template<typename V = Value>
        size_t insert(const Key& key, const V& value)  requires (!std::is_same_v<Value, void>)
        {
            Entry entry {key, value};
            return insert_common(entry);
        }

        bool contains(const Key& key) const
        {
            return contains_internal(key) != npos;
        }

        std::optional<Value> find(const Key& key) const requires (! std::is_same_v<Value, void>)
        {
            size_t index = contains_internal(key);
            return index == npos ? std::nullopt : std::optional<Value>{array[index].entry.value};
        }

        size_t remove(const Key& key) requires ( std::is_same_v<ResizeStrategy, NoResize>)
        {
            return npos;            
        }       

        size_t remove(const Key& key) requires (! std::is_same_v<ResizeStrategy, NoResize>)
        {
            return npos;
        } 
};