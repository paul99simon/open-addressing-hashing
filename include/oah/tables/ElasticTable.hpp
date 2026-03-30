#pragma once

#include <cstddef>
#include <optional>
#include <utility>
#include <bit>
#include <vector>
#include <span>
#include <memory>
#include <variant>

#include <boost/multiprecision/cpp_int.hpp>

#include "oah/util/Math.hpp"
#include "oah/util/Partitioning.hpp"
#include "oah/hashing/IHashFamily.hpp"
#include "oah/hashing/IHashFunction.hpp"
#include "oah/probingStrategies/ProbingStrategyConcept.hpp"
#include "oah/rehashStrategies/RehashStrategyConcept.hpp"
#include "oah/resizeStrategies/ResizeStrategyConcept.hpp"

#include "oah/core/Core.hpp"
#include "oah/hashing/TabulationHashFamily.hpp"
#include "oah/probingStrategies/ElasticProbingStrategy.hpp"
#include "oah/rehashStrategies/LinearScanRehashStrategy.hpp"
#include "oah/resizeStrategies/NoResize.hpp"

namespace oah::tables
{
    using namespace oah::core;
    using namespace oah::hashing;
    using namespace oah::probing_strategies;
    using namespace oah::rehash_strategies;
    using namespace oah::resize_strategies;
    using namespace oah::partitioning;

    template <
        typename Key,
        typename Value = void,
        size_t DeltaInverse = 4,
        size_t C = 4,
        typename ResizeStrategy = NoResize,
        bool AssumeUniqueKeys = false,
        bool Analyzable = false,
        bool StoreHashFunctions = false
    >
    requires
        std::equality_comparable<Key> &&
        is_resize_strategy<ResizeStrategy>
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
            using ProbingStrategy = ElasticProbing;
            using RehashStrategy = LinearScanRehashStrategy;

            Bucket* __array;

            size_t __capacity = 0;
            size_t __size = 0;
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

            ProbingStrategy __probingStrategy;

            RehashAccess __rehashAccess;

            void rehash_internal(size_t newCapacity) requires (! std::is_same_v<ResizeStrategy, NoResize>)
            {
                RehashStrategy::rehash(__rehashAccess, __capacity);
            }

            size_t contains_internal(const Key& key) const
            {
                size_t index = npos;
                size_t candidate = npos;
                size_t hash = npos;
                for(size_t i = 0; i < __partitionsCount; i++)
                {
                    hash = (*__hashFunctions[i])(key);

                    for(size_t j = 0; j < __partition_capacities[i]; j++)
                    {
                        candidate = __probingStrategy(hash, i, j, __start_indices, __partition_capacities);
                        
                        if(__array[candidate].state == BucketState::EMPTY) break;
                        if(__array[candidate].entry.key == key && __array[candidate].state == BucketState::OCCUPIED)
                        {
                            return candidate;
                        }
                    }
                }

                return npos;
            }

            void update_currentPartition()
            {
                size_t targetFill = (__currentPartition == 0)
                    ? (__partition_capacities[0] * 3 / 4)
                    : __partition_capacities[__currentPartition] - (__partition_capacities[__currentPartition] >> (DeltaInverse + 1));

                if(__partition_sizes[__currentPartition] >= targetFill)
                {
                    __currentPartition++;
                }
            }

            size_t place_entry(size_t hash_i, size_t i, size_t probeBound, const Entry& entry, size_t& insertionTries) requires Analyzable
            {
                for(size_t j = 0; j < probeBound ; j++)
                {
                    size_t index = __probingStrategy(hash_i, i, j,__start_indices, __partition_capacities);
                    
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
                    size_t index = __probingStrategy(hash_i, i, j,__start_indices, __partition_capacities);
                    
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

            size_t insert_internal(const Entry& entry) requires Analyzable
            {
                if(__currentPartition == __partitionsCount -1) return npos;
                size_t index = 0;

                if constexpr (!AssumeUniqueKeys)
                {
                    index = contains_internal(entry.key);
                    if(index != npos)
                    {
                        __array[index].entry = entry;
                        return index;
                    }
                }
            
                size_t insertionTries = 0;
                size_t hash_1 = (*__hashFunctions[__currentPartition])(entry.key);
                
                if(__partition_sizes[0] < ((__partition_capacities[0] * 3) / 4))
                {
                    return place_entry(hash_1, 0, __partition_capacities[0], entry, insertionTries);
                }

                size_t hash_2 = (*__hashFunctions[__currentPartition+1])(entry.key);
                
                size_t epsilon_1 = __partition_capacities[__currentPartition] - __partition_sizes[__currentPartition]; 
                size_t epsilon_2 = __partition_capacities[__currentPartition + 1] - __partition_sizes[__currentPartition + 1];

                size_t threshold1 = __partition_capacities[__currentPartition] >> (DeltaInverse + 1);
                size_t threshold2 = __partition_capacities[__currentPartition + 1] >> 2;

                if( epsilon_1 > threshold1 && epsilon_2 > threshold2)
                {
                    size_t probeBound = ElasticProbing::probeBound(C, epsilon_1, __partition_capacities[__currentPartition], DeltaInverse);
                    index = place_entry(hash_1, __currentPartition, probeBound, entry, insertionTries);

                    if(index == npos)
                    {
                        index = place_entry(hash_2, __currentPartition + 1, __partition_capacities[__currentPartition + 1], entry, insertionTries);
                    }
                }
                else if (epsilon_1 <= threshold1)
                {
                    index = place_entry(hash_2, __currentPartition + 1, __partition_capacities[__currentPartition + 1], entry, insertionTries);
                }
                else if(epsilon_2 <= threshold2)
                {
                    index = place_entry(hash_1, __currentPartition, __partition_capacities[__currentPartition], entry, insertionTries);
                }

                update_currentPartition();
                return index;
            };

            size_t insert_internal(const Entry& entry) requires (! Analyzable)
            {
                if(__currentPartition == __partitionsCount -1) return npos;

                
                size_t index = contains_internal(entry.key);
                if(index != npos)
                {
                    __array[index].entry = entry;
                    return index;
                }
            
                size_t hash_1 = (*__hashFunctions[__currentPartition])(entry.key);
                
                if(__partition_sizes[0] < ((__partition_capacities[0] * 3) / 4))
                {
                    return place_entry(hash_1, 0, __partition_capacities[0], entry);
                }

                size_t hash_2 = (*__hashFunctions[__currentPartition+1])(entry.key);
                
                size_t epsilon_1 = __partition_capacities[__currentPartition] - __partition_sizes[__currentPartition]; 
                size_t epsilon_2 = __partition_capacities[__currentPartition + 1] - __partition_sizes[__currentPartition + 1];

                size_t threshold1 = __partition_capacities[__currentPartition] >> (DeltaInverse + 1);
                size_t threshold2 = __partition_capacities[__currentPartition + 1] >> 2;

                if( epsilon_1 > threshold1 && epsilon_2 > threshold2)
                {
                    size_t probeBound = ElasticProbing::probeBound(C, epsilon_1, __partition_capacities[__currentPartition], DeltaInverse);
                    index = place_entry(hash_1, __currentPartition, probeBound, entry);

                    if(index == npos)
                    {
                        index = place_entry(hash_2, __currentPartition + 1, __partition_capacities[__currentPartition + 1], entry);
                    }
                }
                else if (epsilon_1 <= threshold1)
                {
                    index = place_entry(hash_2, __currentPartition + 1, __partition_capacities[__currentPartition + 1], entry);
                }
                else if(epsilon_2 <= threshold2)
                {
                    index = place_entry(hash_1, __currentPartition, __partition_capacities[__currentPartition], entry);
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
                    rehash_internal(ResizeStrategy::increase(__capacity));   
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
                            for( auto func : table.__hashFunctions)
                            {
                                table.__usedHashFunctions.push_back(func->clone());
                            }
                        }
                    }
            };

            static_assert(is_rehash_strategy<RehashStrategy, RehashAccess>);

            ElasticTable(size_t capacity = 101, const IHashFamily<Key>& hashFamily = TabulationHashFamily<Key>{}) : 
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

            ~ElasticTable() {delete[] __array;}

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
                    size_t subarray = 0;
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
                    size_t subarray = 0;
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
    };
}