#pragma once

#include <cstddef>
#include <optional>
#include <utility>
#include <bit>
#include <vector>
#include <span>
#include <memory>
#include <variant>
#include <cassert>

#include <boost/multiprecision/cpp_int.hpp>

#include "oah/util/Math.hpp"
#include "oah/util/Partitioning.hpp"

#include "oah/core/Core.hpp"
#include "oah/probingStrategies/LinearProbingStrategy.hpp"
#include "oah/hashing/TabulationHashFamily.hpp"
#include "oah/rehashStrategies/LinearScanRehashStrategy.hpp"
#include "oah/resizeStrategies/NoResize.hpp"

namespace oah
{
    template <
        typename Key,
        typename Value = void,
        typename ProbingStrategy = LinearProbing,
        size_t DeltaInverse = 4,
        size_t C = 4,
        typename ResizeStrategy = NoResize,
        bool AssumeUniqueKeys = false,
        bool Analyzable = false,
        bool StoreHashFunctions = false
    >
    requires
        std::equality_comparable<Key> &&
        is_resize_strategy<ResizeStrategy> &&
        is_probing_strategy<ProbingStrategy>
    class ElasticTable
    {
        public:
            class RehashAccess; /*forward declaration*/

        private:

            template<typename KeyType, typename ValueType, bool AnalyzableFlag> struct BucketType;

            template<typename KeyType, typename ValueType>
            struct BucketType<KeyType, ValueType, false>
            {
                EntryType<KeyType, ValueType> entry;
                BucketState state = BucketState::EMPTY;
            };

            template<typename KeyType, typename ValueType>
            struct BucketType<KeyType, ValueType, true>
            {
                EntryType<KeyType, ValueType> entry;
                BucketState state = BucketState::EMPTY;
                size_t insertionTries;
                boost::multiprecision::cpp_int probeComplexity = 0;

                size_t getInsertionTries() const {return insertionTries;}
            };

            using Entry = EntryType<Key, Value>;
            using Bucket = BucketType<Key, Value, Analyzable>;
            using RehashStrategy = LinearScanRehashStrategy;

            Bucket* __array;
            size_t __size = 0;
            size_t __capacity = 0;
            size_t __partitionsCount = 0;
            size_t __currentPartition = 0;

            std::vector<size_t> __partition_capacities;
            std::vector<size_t> __partition_sizes;
            std::vector<size_t> __start_indices;
            std::vector<size_t> __end_indices;

            std::unique_ptr<IHashFamily<Key>> __hashFamily;
            std::vector<std::unique_ptr<IHashFunction<Key>>> __hashFunctions;

            std::conditional_t<StoreHashFunctions,
                std::vector<std::unique_ptr<IHashFunction<Key>>>,
                std::monostate
            > __usedHashFunctions;

            ProbingStrategy __probe;

            RehashAccess __rehashAccess;

            void rehash_internal(size_t newCapacity) requires (! std::is_same_v<ResizeStrategy, NoResize>)
            {
                RehashStrategy::rehash(__rehashAccess, newCapacity);
            }

            size_t contains_internal(const Key& key) const
            {
                size_t index = npos;
                size_t candidate = npos;
                size_t hash = npos;
                size_t limit = __currentPartition  < __partitionsCount - 1 ? __currentPartition + 1 : __currentPartition;
                for(size_t i = 0; i <= limit; i++)
                {
                    hash = (*__hashFunctions[i])(key);

                    for(size_t j = 0; j < __partition_capacities[i]; j++)
                    {
                        candidate = __start_indices[i] + __probe(hash, j, __partition_capacities[i]);
                        
                        if(__array[candidate].state == BucketState::EMPTY) break;
                        if(__array[candidate].entry.key == key && __array[candidate].state == BucketState::OCCUPIED)
                        {
                            return candidate;
                        }
                    }
                }

                return npos;
            }

            void update_currentPartition(size_t epsilon_1, size_t threshold_1, size_t epsilon_2, size_t threshold_2)
            {
                if(epsilon_1 <=threshold_1  && epsilon_2 <= threshold_2)
                {
                    __currentPartition++;
                }
            }

            size_t probeBound(size_t c, size_t freeSlots, size_t capacity, size_t delta_inv)
            {
                if(freeSlots == 0) return 0;
                size_t epsilon_inv = capacity / freeSlots;
                size_t log_epsilon_inv = floor_log2(epsilon_inv);
                return c * std::min(log_epsilon_inv * log_epsilon_inv, floor_log2(delta_inv));
            }

            size_t place_entry(size_t hash_i, size_t i, size_t probeBound, const Entry& entry, size_t& insertionTries) requires Analyzable
            {
                for(size_t j = 0; j < probeBound ; j++)
                {
                    
                    size_t index = __start_indices[i] + __probe(hash_i, j, __partition_capacities[i]);
                    
                    if(__array[index].state != BucketState::OCCUPIED)
                    {
                        __array[index].entry = entry;
                        __array[index].probeComplexity = elastic_hashing_probe_complexity(i, j);
                        __array[index].insertionTries = insertionTries;
                        __array[index].state = BucketState::OCCUPIED;
                        __partition_sizes[i]++;
                        __size++;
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
                    size_t index = __start_indices[i] + __probe(hash_i, j, __partition_capacities[i]);
                    
                    if(__array[index].state != BucketState::OCCUPIED)
                    {
                        __array[index].entry = entry;
                        __array[index].state = BucketState::OCCUPIED;
                        __partition_sizes[i]++;
                        __size++;
                        return index;
                    }
                }
                return npos;
            }

            size_t insert_internal(const Entry& entry)
            {
                size_t insertionTries = 0;
                
                if(__currentPartition == __partitionsCount -1) return npos;
                size_t index = npos;

                if constexpr (!AssumeUniqueKeys)
                {
                    index = contains_internal(entry.key);
                    if(index != npos)
                    {
                        __array[index].entry = entry;
                        return index;
                    }
                }
            
                size_t hash_1 = (*__hashFunctions[__currentPartition])(entry.key);
                
                if(__partition_sizes[0] < ((__partition_capacities[0] * 3) / 4))
                {
                    if constexpr(Analyzable)    return place_entry(hash_1, 0, __partition_capacities[0], entry, insertionTries);
                    else                        return place_entry(hash_1, 0, __partition_capacities[0], entry);
                }

                size_t hash_2 = (*__hashFunctions[__currentPartition + 1])(entry.key);

                size_t epsilon_1 = __partition_capacities[__currentPartition] - __partition_sizes[__currentPartition]; 
                size_t epsilon_2 = __partition_capacities[__currentPartition + 1] - __partition_sizes[__currentPartition + 1];

                size_t threshold_1 = __partition_capacities[__currentPartition]
                                    - (ceil_div(__partition_capacities[__currentPartition] * 3, 4)
                                    + ( __partition_capacities[__currentPartition] >> (DeltaInverse + 1)));
                
                size_t threshold_2 = __partition_capacities[__currentPartition + 1]
                                    - ceil_div(__partition_capacities[__currentPartition + 1] * 3 , 4);

                if( epsilon_1 > threshold_1 && epsilon_2 > threshold_2)
                {
                    size_t probeBound = this->probeBound(C, epsilon_1, __partition_capacities[__currentPartition], DeltaInverse);
                    
                    if constexpr(Analyzable)    index = place_entry(hash_1, __currentPartition, probeBound, entry, insertionTries);
                    else                        index = place_entry(hash_1, __currentPartition, probeBound, entry);

                    if(index == npos)
                    {
                        if constexpr(Analyzable)    index = place_entry(hash_2, __currentPartition+1, __partition_capacities[__currentPartition+1], entry, insertionTries);
                        else                        index = place_entry(hash_2, __currentPartition+1, __partition_capacities[__currentPartition+1], entry);
                        epsilon_2--;
                    }
                    else
                    {
                        epsilon_1--;
                    }
                }
                else if (epsilon_1 <= threshold_1)
                {
                    if constexpr(Analyzable)    index = place_entry(hash_2, __currentPartition+1, __partition_capacities[__currentPartition+1], entry, insertionTries);
                    else                        index = place_entry(hash_2, __currentPartition+1, __partition_capacities[__currentPartition+1], entry);
                    epsilon_2--;
                }
                else if(epsilon_2 <= threshold_2)
                {
                    if constexpr(Analyzable)    index = place_entry(hash_1, __currentPartition, __partition_capacities[__currentPartition], entry, insertionTries);
                    else                        index = place_entry(hash_1, __currentPartition, __partition_capacities[__currentPartition], entry);
                    epsilon_1--;
                }

                update_currentPartition(epsilon_1, threshold_1, epsilon_2, threshold_2);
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
                    rehash_internal(ResizeStrategy::increase(__capacity));   
                    index = insert_internal(entry);
                }

                return index;
            }

            void swap(ElasticTable& other) noexcept
            {
                std::swap(__array, other.__array);
                std::swap(__size, other.__size);
                std::swap(__capacity, other.__capacity);
                std::swap(__partitionsCount, other.__partitionsCount);
                std::swap(__currentPartition, other.__currentPartition);
                std::swap(__hashFamily, other.__hashFamily);
                std::swap(__hashFunctions, other.__hashFunctions);
                std::swap(__partition_capacities, other.__partition_capacities);
                std::swap(__partition_sizes, other.__partition_sizes);
                std::swap(__start_indices, other.__start_indices);
                std::swap(__end_indices, other.__end_indices);
                if constexpr(StoreHashFunctions)
                {
                    std::swap(__usedHashFunctions, other.__usedHashFunctions);
                }
            }

            friend void swap(ElasticTable& a, ElasticTable& b) noexcept
            {
                a.swap(b);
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

                    size_t capacity()
                    {
                        return table.__capacity;
                    }

                    Bucket* getArray() const
                    {
                        return table.__array;
                    }

                    void replaceArray(Bucket* array, size_t capacity)
                    {
                        table.__capacity = capacity;
                        table.__partitionsCount = ceil_log2(table.__capacity);
                        table.__partition_sizes.clear();
                        table.__partition_sizes.resize(table.__partitionsCount);
                        
                        table.__size = 0;
                        table.__currentPartition = 0;
                        table.__hashFunctions = table.__hashFamily->constructFunctions(table.__partitionsCount);
                        
                        table.__start_indices.resize(table.__partitionsCount);
                        table.__end_indices.resize(table.__partitionsCount);

                        compute_halfing_partition_sizes(table.__capacity, table.__partitionsCount, table.__partition_capacities);
                        computePartitionBoundaries(table.__partition_capacities, table.__start_indices, table.__end_indices);
                        table.__array = array;

                        if constexpr(StoreHashFunctions)
                        {
                            for( auto& func : table.__hashFunctions)
                            {
                                table.__usedHashFunctions.push_back(func->clone());
                            }
                        }
                    }
            };

            static_assert(is_rehash_strategy<RehashStrategy, RehashAccess>);

            ElasticTable(size_t capacity = 128, const IHashFamily<Key>& hashFamily = TabulationHashFamily<Key>{}) : 
                __capacity(capacity),
                __array(new Bucket[capacity]),
                __partitionsCount(ceil_log2(capacity)),
                __size(0),
                __hashFamily(hashFamily.clone()),
                __hashFunctions(hashFamily.constructFunctions(__partitionsCount)),
                __rehashAccess(*this)
            {
                __partition_capacities.reserve(64);
                __partition_sizes.reserve(64);
                __partition_sizes.resize(__partitionsCount);
                __start_indices.reserve(64);
                __end_indices.reserve(64);

                compute_halfing_partition_sizes(capacity, __partitionsCount, __partition_capacities);
                computePartitionBoundaries(__partition_capacities, __start_indices, __end_indices);

                if constexpr (StoreHashFunctions)
                {
                    for(auto& func : __hashFunctions)
                    {
                        __usedHashFunctions.push_back(func->clone());
                    }
                }
            }

            ElasticTable(const IHashFamily<Key>& hashFamily) : ElasticTable(128, hashFamily){}

            ElasticTable(const ElasticTable& other) :
                __capacity(other.__capacity),
                __size(other.__size),
                __partitionsCount(other.__partitionsCount),
                __currentPartition(other.__currentPartition),
                __hashFamily(other.__hashFamily->clone()),
                __partition_capacities(other.__partition_capacities),
                __partition_sizes(other.__partition_sizes),
                __start_indices(other.__start_indices),
                __end_indices(other.__end_indices),
                __rehashAccess(*this)
            {
                this->__hashFunctions.reserve(other.__hashFunctions.size());
                for(size_t i = 0; i < other.__hashFunctions.size();i++)
                {
                    this->__hashFunctions.push_back(other.__hashFunctions[i]->clone());
                }

                Bucket* array = new Bucket[this->__capacity];
                try
                {
                    copy_buckets(other.__array, array, this->__capacity);
                }
                catch(...)
                {
                    delete[] array;
                    throw;
                }
                this->__array = array;

                if constexpr(StoreHashFunctions)
                {
                    this->__usedHashFunctions.reserve(other.__usedHashFunctions.size());
                    for(size_t i = 0; i < other.__usedHashFunctions.size();i++)
                    {
                        this->__usedHashFunctions.push_back(other.__usedHashFunctions[i]->clone());
                    }
                }
            }

            ElasticTable(ElasticTable&& other) noexcept :
                __array(other.__array),
                __size(other.__size),
                __capacity(other.__capacity),
                __partitionsCount(other.__partitionsCount),
                __currentPartition(other.__currentPartition),
                __hashFamily(std::move(other.__hashFamily)),
                __hashFunctions(std::move(other.__hashFunctions)),
                __partition_capacities(std::move(other.__partition_capacities)),
                __partition_sizes(std::move(other.__partition_sizes)),
                __start_indices(std::move(other.__start_indices)),
                __end_indices(std::move(other.__end_indices)),
                __rehashAccess(*this)
            {
                other.__size = 0;
                other.__currentPartition = 0;
                other.__hashFamily = this->__hashFamily->clone();
                other.__hashFamily->reset();
                other.__hashFunctions = other.__hashFamily->constructFunctions(1);
                
                if constexpr (std::is_same_v<NoResize, ResizeStrategy>) other.__capacity = this->__capacity;
                else                                                    other.__capacity = 128;
                other.__array = new Bucket[other.__capacity];
                other.__partitionsCount = ceil_log2(other.__capacity);

                other.__partition_capacities.clear();
                other.__partition_sizes.clear();
                other.__start_indices.clear();
                other.__end_indices.clear();
                
                compute_halfing_partition_sizes(other.__capacity, other.__partitionsCount, other.__partition_capacities);
                computePartitionBoundaries(other.__partition_capacities, other.__start_indices, other.__end_indices);

                if constexpr(StoreHashFunctions)
                {
                    __usedHashFunctions = std::move(other.__usedHashFunctions);
                }
            }

            ~ElasticTable()
            {
                delete[] __array;
            }

            ElasticTable& operator=(const ElasticTable& other)
            {
                if(this != &other)
                {
                    ElasticTable temp(other);
                    swap(temp);
                }
                return *this;
            }

            ElasticTable& operator=(ElasticTable&& other) noexcept
            {
                swap(other);
                return *this;
            }


            // Reuses the memory of the current table to copy the content of the other table, without deallocating and reallocating memory.
            // This is used for benchmarking purposes, to avoid the overhead of memory allocation and deallocation when copying the table.
            void copy_assign_inplace(const ElasticTable& other)
            {
                    assert(this->__capacity == other.__capacity);
                    std::memcpy(this->__array, other.__array, other.__capacity * sizeof(Bucket));
                    this->__size = other.__size;
                    this-> __partition_sizes = other.__partition_sizes;
                    this-> __currentPartition = other.__currentPartition;

                    this->__hashFamily = other.__hashFamily->clone();
                    this->__hashFunctions.clear();
                    for(size_t i = 0; i < other.__hashFunctions.size();i++)
                    {
                        this->__hashFunctions.push_back(other.__hashFunctions[i]->clone());
                    }

                    if constexpr (StoreHashFunctions)
                    {
                        this->__usedHashFunctions.clear();
                        for(size_t i = 0; i < other.__usedHashFunctions.size();i++)
                        {
                            this->__usedHashFunctions.push_back(other.__usedHashFunctions[i]->clone());
                        }
                    }
            }

            size_t size() const {return __size;}

            size_t capacity() const {return __capacity;}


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
                return index == npos ? std::nullopt : std::optional<Value>{__array[index].entry.value};
            }

            size_t remove(const Key& key) requires ( std::is_same_v<ResizeStrategy, NoResize>)
            {
                size_t index = contains_internal(key);
                if(index != npos)
                {
                    __array[index].state = BucketState::DELETED;
                    __size--;
                    for(size_t i = 0; i < __partitionsCount ; i++)
                    {
                        if(__start_indices[i] <= index && index < __end_indices[i])
                        {
                            __partition_sizes[i]--;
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
                    __array[index].state = BucketState::DELETED;
                    __size--;
                    for(size_t i = 0; i < __partitionsCount ; i++)
                    {
                        if(__start_indices[i] <= index && index < __end_indices[i])
                        {
                            __partition_sizes[i]--;
                            break;
                        }
                    }

                    if(ResizeStrategy::needsResize(__size, __capacity) == ResizeNeeds::DECREASE)
                    {
                        rehash_internal(ResizeStrategy::decrease(__capacity));   
                    }
                }

                return index; 
            } 

            std::span<const Bucket> getArray() const requires Analyzable
            {
                return std::span<const Bucket>(__array, __capacity);
            }
    
            const std::vector<std::unique_ptr<IHashFunction<Key>>>& hashFunctionHistory() const requires (StoreHashFunctions)
            {
                return __usedHashFunctions;
            }

            //Shallow memory footprint of the table, excluding the memory used by the:
            // - hash family
            // - hash functions
            // - insert strategy
            // - resize strategy
            // - partitioning strategy
            // - rehash strategy
            // - function history (if stored)
            size_t shallow_memory_footprint() const
            {
                size_t total_memory = 0;
                size_t bucketMemory = sizeof(Bucket) * __capacity;
                total_memory += bucketMemory;
                total_memory += sizeof(*this);
                return total_memory;
            }
    };
}