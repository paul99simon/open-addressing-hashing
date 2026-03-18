#pragma once

#include <cstddef>
#include <optional>
#include <utility>
#include <bit>
#include <vector>
#include <span>

#include <boost/multiprecision/cpp_int.hpp>

#include "util/MathUtil.hpp"
#include "util/Partitioning.hpp"
#include "hashing/HashFamilyConcept.hpp"
#include "hashing/HashFunctionConcept.hpp"
#include "probingStrategies/ProbingStrategyConcept.hpp"
#include "rehashStrategies/RehashStrategyConcept.hpp"
#include "resizeStrategies/ResizeStrategyConcept.hpp"

#include "bucket/BucketState.hpp"
#include "entry/Entry.hpp"
#include "hashing/StdHashFamily.hpp"
#include "probingStrategies/ElasticProbingStrategy.hpp"
#include "rehashStrategies/LinearScanRehashStrategy.hpp"
#include "resizeStrategies/NoResize.hpp"
#include "util/Neighborhood.hpp"

template<typename Key, typename Value, bool Analyzable> struct Bucket;

template<typename Key, typename Value>
struct Bucket<Key, Value, false>
{
    Entry<Key, Value> entry;
    BucketState state = BucketState::EMPTY;
};

template<typename Key, typename Value>
struct Bucket<Key, Value, true>
{
    Entry<Key, Value> entry;
    BucketState state = BucketState::EMPTY;
    size_t insertionTries;
    boost::multiprecision::cpp_int probeComplexity = 0;

    size_t getInsertionTries() const {return insertionTries;}
};

template <
    typename Key,
    typename Value = void,
    size_t DeltaInverse = 4,
    size_t C = 4,
    typename HashFamily = StdHashFamily<Key>,
    typename ResizeStrategy = NoResize,
    bool Analyzable = false
>
requires
    std::equality_comparable<Key> &&
    HashFamilyConcept<HashFamily, Key> &&
    ResizeStrategyConcept<ResizeStrategy>
class ElasticTable
{
    private:
        using Bucket = ::Bucket<Key, Value, Analyzable>;
        using Entry = ::Entry<Key, Value>;
        using ProbingStrategy = ElasticProbing;
        using HashFunction = HashFamily::hash_type;
        using RehashStrategy = LinearScanRehashStrategy;

        static constexpr size_t npos = static_cast<size_t>(-1);

        Bucket* array;

        size_t capacity = 0;
        size_t size = 0;
        size_t partitionsCount = 0;
        size_t currentPartition = 0;

        std::vector<size_t> partition_capacities;
        std::vector<size_t> partition_sizes;
        std::vector<size_t> start_indices;
        std::vector<size_t> end_indices;

        HashFamily family;
        std::vector<HashFunction> hashFunctions;
        ProbingStrategy probingStrategy;
    public:
        class RehashAccess; /*forward declaration*/

    private:
        RehashAccess rehashAccess;

        void rehash_internal(size_t newCapacity) requires (! std::is_same_v<ResizeStrategy, NoResize>)
        {
            RehashStrategy::rehash(rehashAccess, capacity);
        }

        size_t contains_internal(const Key& key) const
        {
            size_t index = npos;
            size_t candidate = npos;
            size_t hash = npos;
            for(size_t i = 0; i < partitionsCount; i++)
            {
                hash = hashFunctions[i](key);

                for(size_t j = 0; j < partition_capacities[i]; j++)
                {
                    candidate = probingStrategy(hash, i, j, start_indices, partition_capacities);
                    
                    if(array[candidate].state == BucketState::EMPTY) break;
                    if(array[candidate].entry.key == key && array[candidate].state == BucketState::OCCUPIED)
                    {
                        return candidate;
                    }
                }
            }

            return npos;
        }

        void update_currentPartition()
        {
            size_t targetFill = (currentPartition == 0)
                ? (partition_capacities[0] * 3 / 4)
                : partition_capacities[currentPartition] - (partition_capacities[currentPartition] >> (DeltaInverse + 1));

            if(partition_sizes[currentPartition] >= targetFill)
            {
                currentPartition++;
            }
        }

        size_t place_entry(size_t hash_i, size_t i, size_t probeBound, const Entry& entry, size_t& insertionTries) requires Analyzable
        {
            for(size_t j = 0; j < probeBound ; j++)
            {
                size_t index = probingStrategy(hash_i, i, j,start_indices, partition_capacities);
                
                if(array[index].state != BucketState::OCCUPIED)
                {
                    array[index].entry = entry;
                    array[index].probeComplexity = MathUtil::elastic_hashing_probe_complexity(i, j);
                    array[index].insertionTries = insertionTries;
                    array[index].state = BucketState::OCCUPIED;
                    partition_sizes[i]++;
                    size++;
                    return index;
                }

                insertionTries++;
            }
            return npos;
        }

        size_t place_entry(size_t hash_i, size_t i, size_t probeBound, const Entry& entry) requires (! Analyzable)
        {
            for(size_t j = 0; j < probeBound ; j++)
            {
                size_t index = probingStrategy(hash_i, i, j,start_indices, partition_capacities);
                
                if(array[index].state != BucketState::OCCUPIED)
                {
                    array[index].entry = entry;
                    array[index].state = BucketState::OCCUPIED;
                    partition_sizes[i]++;
                    size++;
                    return index;
                }
            }
            return npos;
        }

        size_t insert_internal(const Entry& entry) requires Analyzable
        {
            if(currentPartition == partitionsCount -1) return npos;

            size_t index = contains_internal(entry.key);

            if(index != npos)
            {
                array[index].entry = entry;
                return index;
            }
           
            size_t insertionTries = 0;
            size_t hash_1 = hashFunctions[currentPartition](entry.key);
            
            if(partition_sizes[0] < ((partition_capacities[0] * 3) / 4))
            {
                return place_entry(hash_1, 0, partition_capacities[0], entry, insertionTries);
            }

            size_t hash_2 = hashFunctions[currentPartition+1](entry.key);
            
            size_t epsilon_1 = partition_capacities[currentPartition] - partition_sizes[currentPartition]; 
            size_t epsilon_2 = partition_capacities[currentPartition + 1] - partition_sizes[currentPartition + 1];

            size_t threshold1 = partition_capacities[currentPartition] >> (DeltaInverse + 1);
            size_t threshold2 = partition_capacities[currentPartition + 1] >> 2;

            if( epsilon_1 > threshold1 && epsilon_2 > threshold2)
            {
                size_t probeBound = ElasticProbing::probeBound(C, epsilon_1, partition_capacities[currentPartition], DeltaInverse);
                index = place_entry(hash_1, currentPartition, probeBound, entry, insertionTries);

                if(index == npos)
                {
                    index = place_entry(hash_2, currentPartition + 1, partition_capacities[currentPartition + 1], entry, insertionTries);
                }
            }
            else if (epsilon_1 <= threshold1)
            {
                index = place_entry(hash_2, currentPartition + 1, partition_capacities[currentPartition + 1], entry, insertionTries);
            }
            else if(epsilon_2 <= threshold2)
            {
                index = place_entry(hash_1, currentPartition, partition_capacities[currentPartition], entry, insertionTries);
            }

            update_currentPartition();
            return index;
        };

        size_t insert_internal(const Entry& entry) requires (! Analyzable)
        {
            if(currentPartition == partitionsCount -1) return npos;

            size_t index = contains_internal(entry.key);

            if(index != npos)
            {
                array[index].entry = entry;
                return index;
            }
           
            size_t hash_1 = hashFunctions[currentPartition](entry.key);
            
            if(partition_sizes[0] < ((partition_capacities[0] * 3) / 4))
            {
                return place_entry(hash_1, 0, partition_capacities[0], entry);
            }

            size_t hash_2 = hashFunctions[currentPartition+1](entry.key);
            
            size_t epsilon_1 = partition_capacities[currentPartition] - partition_sizes[currentPartition]; 
            size_t epsilon_2 = partition_capacities[currentPartition + 1] - partition_sizes[currentPartition + 1];

            size_t threshold1 = partition_capacities[currentPartition] >> (DeltaInverse + 1);
            size_t threshold2 = partition_capacities[currentPartition + 1] >> 2;

            if( epsilon_1 > threshold1 && epsilon_2 > threshold2)
            {
                size_t probeBound = ElasticProbing::probeBound(C, epsilon_1, partition_capacities[currentPartition], DeltaInverse);
                index = place_entry(hash_1, currentPartition, probeBound, entry);

                if(index == npos)
                {
                    index = place_entry(hash_2, currentPartition + 1, partition_capacities[currentPartition + 1], entry);
                }
            }
            else if (epsilon_1 <= threshold1)
            {
                index = place_entry(hash_2, currentPartition + 1, partition_capacities[currentPartition + 1], entry);
            }
            else if(epsilon_2 <= threshold2)
            {
                index = place_entry(hash_1, currentPartition, partition_capacities[currentPartition], entry);
            }

            update_currentPartition();
            return index;
        };

        size_t insert_common(Entry& entry) requires ( std::is_same_v<ResizeStrategy, NoResize>)
        {
            size_t index = insert_internal(entry);
            return index;
        }

        size_t insert_common(Entry& entry) requires (! std::is_same_v<ResizeStrategy, NoResize>)
        {
            size_t index = insert_internal(entry);
            
            while(index == npos)
            {
                rehash_internal(ResizeStrategy::increase(capacity));   
                index = insert_internal(entry);
            }

            return index;
        }

    public:
        using bucket_type = Bucket;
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
                    table.partition_sizes.resize(table.partitionsCount);
                    table.size = 0;
                    table.currentPartition = 0;
                    table.hashFunctions = table.family.constructFunctions(std::vector<unsigned int>(table.partitionsCount, 0));
                    Partitioning::compute_halfing_partition_sizes(table.capacity, table.partitionsCount, table.partition_capacities);
                    Partitioning::computePartitionBoundaries(table.partition_capacities, table.start_indices, table.end_indices);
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
            partition_capacities.reserve(64);
            partition_sizes.reserve(64);
            start_indices.reserve(64);
            end_indices.reserve(64);

            Partitioning::compute_halfing_partition_sizes(capacity, partitionsCount, partition_capacities);
            Partitioning::computePartitionBoundaries(partition_capacities, start_indices, end_indices);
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
            size_t index = contains_internal(key);
            if(index != npos)
            {
                array[index].state = BucketState::DELETED;
                size_t subarray = 0;
                for(size_t i = 0; i < partitionsCount ; i++)
                {
                    if(start_indices[i] <= index && index < end_indices[i])
                    {
                        partition_sizes[i]--;
                        break;
                    }
                }
            }
            return index;            
        }       

        size_t remove(const Key& key) requires (! std::is_same_v<ResizeStrategy, NoResize>)
        {
            size_t index = contains_internal(key);
            if(index != npos)
            {
                array[index].state = BucketState::DELETED;
                size_t subarray = 0;
                for(size_t i = 0; i < partitionsCount ; i++)
                {
                    if(start_indices[i] <= index && index < end_indices[i])
                    {
                        partition_sizes[i]--;
                        break;
                    }
                }

                if(ResizeStrategy::needsResize(size, capacity) == ResizeNeeds::DECREASE)
                {
                    rehash_internal(ResizeStrategy::decrease(capacity));   
                }

            }

            return index; 
        } 

        std::span<const Bucket> getArray() const requires Analyzable
        {
            return std::span<const Bucket>(array, capacity);
        }
};