#pragma once

#include <cstddef>
#include <optional>
#include <vector>
#include <memory>
#include <variant>
#include <cassert>

#include "oah/util/Partitioning.hpp"

#include "oah/core/Core.hpp"
#include "oah/hashing/TabulationHashFamily.hpp"
#include "oah/rehashStrategies/LinearScanRehashStrategy.hpp"
#include "oah/resizeStrategies/NoResize.hpp"

namespace oah
{
    //------------------------------------------------------------------------------------
    //insert algorithms
    //------------------------------------------------------------------------------------

    template<typename AccessType>
    concept CuckooAccessConcept = requires (
        AccessType& access,
        size_t i,
        size_t k,
        typename AccessType::entry_type& entry
    )
    {
        typename AccessType::key_type;
        typename AccessType::entry_type;
        {AccessType::arity} -> std::convertible_to<size_t>;

        {access.getTableSize(i)} -> std::convertible_to<size_t>;
        {access.getHashFunctions()} -> std::same_as<std::vector<std::unique_ptr<IHashFunction<typename AccessType::key_type>>>&>;
        {access.isEmpty(i, k)} -> std::same_as<bool>;
        {access.getEntry(i, k)} -> std::same_as<typename AccessType::entry_type*>;
        {access.placeEntry(i, k, entry)} -> std::convertible_to<size_t>;
    };

    template<typename Strategy, typename AccessType>
    concept CuckooInsertStrategyConcept = CuckooAccessConcept<AccessType> && requires (
        Strategy& strategy,
        AccessType& access,
        typename AccessType::entry_type& entry
    )
    {
        {strategy.insert(access, entry)} -> std::same_as<size_t>;
    };

    template<size_t Arity, unsigned int Seed = 0, size_t MaxTries = 500>
    struct CuckooRandomWalkInsert
    {
        private:
            std::mt19937 engine{Seed};
            std::uniform_int_distribution<size_t> distribution{0, Arity-1};

        public:

            template<typename AccessType>
            requires CuckooAccessConcept<AccessType> && (AccessType::arity == Arity)
            size_t insert(AccessType& access, typename AccessType::entry_type& entry)
            {
                std::vector<std::unique_ptr<IHashFunction<typename AccessType::key_type>>>& hashFunctions = access.getHashFunctions();

                size_t tries = 0;
                size_t randomIndex = Arity;
                size_t lastUsedIndex = Arity;

                while(tries < MaxTries)
                {
                    while(randomIndex == lastUsedIndex)
                    {
                        randomIndex = distribution(engine);
                    }

                    size_t hash = (*hashFunctions[randomIndex])(entry.key);
                    size_t index = hash % access.getTableSize(randomIndex);

                    if(access.isEmpty(randomIndex, index))
                    {
                        return access.placeEntry(randomIndex, index, entry);
                    }

                    std::swap(entry, *access.getEntry(randomIndex, index));
                    lastUsedIndex = randomIndex;
                    tries++;
                }
                return static_cast<size_t>(-1);
            }
    };

    //------------------------------------------------------------------------------------
    //table implementation
    //------------------------------------------------------------------------------------

    template<
        typename Key,
        typename Value = void,
        size_t   Arity = 2,
        typename InsertStrategy = CuckooRandomWalkInsert<Arity>,
        typename ResizeStrategy = NoResize,
        bool     AssumeUniqueKeys = false,
        bool     StoreHashFunctions = false>
    requires
        std::equality_comparable<Key> &&
        is_resize_strategy<ResizeStrategy>
    class CuckooTable
    {
        public:
            class RehashAccess; /*forward declared*/
            class InsertAccess; /*forward declared*/
            
        private:
            template<typename KeyType, typename ValueType>
            requires std::equality_comparable<KeyType>
            struct BucketType
            {
                EntryType<KeyType, ValueType> entry;
                BucketState state = BucketState::EMPTY;
            };

            using Entry  = EntryType<Key, Value>;
            using Bucket = BucketType<Key, Value>;
            using RehashStrategy = LinearScanRehashStrategy;

            Bucket* __array;
            size_t __size = 0;
            size_t __capacity = 0;
            std::unique_ptr<IHashFamily<Key>> __hashFamily;
            std::vector<std::unique_ptr<IHashFunction<Key>>> __hashFunctions;

            std::conditional_t<StoreHashFunctions,
                std::vector<std::unique_ptr<IHashFunction<Key>>>,
                std::monostate
            > __usedHashFunctions;

            std::vector<size_t> __partition_capacities;
            std::vector<size_t> __start_indices;
            std::vector<size_t> __end_indices;

            InsertStrategy __insertStrategy;
        
            RehashAccess __rehashAccess;
            InsertAccess __insertAccess;

            void rehash_internal(size_t newCapacity) requires (! std::is_same_v<ResizeStrategy, NoResize>)
            {
                RehashStrategy::rehash(__rehashAccess, newCapacity);
            }

            size_t contains_internal(const Key& key) const
            {
                for(size_t i = 0; i < Arity; i++)
                {
                    size_t hash = (*__hashFunctions[i])(key);
                    size_t tableSize = __end_indices[i] - __start_indices[i];
                    if(tableSize == 0) continue;

                    size_t candidate = __start_indices[i] + (hash % tableSize);

                    if(__array[candidate].state != BucketState::OCCUPIED) continue;
                    if(__array[candidate].entry.key == key) return candidate;
                }
                return npos;
            }

            size_t insert_internal(Entry& entry)
            {
                if constexpr(!AssumeUniqueKeys)
                {
                    size_t index = contains_internal(entry.key);
                    if(index != npos)
                    {
                        __array[index].entry = entry;
                        return index;
                    }
                }
                return __insertStrategy.insert(__insertAccess, entry);
            }

            size_t insert_common(Entry& entry) requires ( std::is_same_v<ResizeStrategy, NoResize>)
            {
                size_t index = insert_internal(entry);
                if(index != npos) __size++;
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
                __size++;

                if(ResizeStrategy::needsResize(__size, __capacity) == ResizeNeeds::INCREASE)
                {
                    rehash_internal(ResizeStrategy::increase(__capacity));  
                    index = contains_internal(entry.key); 
                }
                return index;
            }

            void swap(CuckooTable& other) noexcept
            {
                std::swap(__array, other.__array);
                std::swap(__size, other.__size);
                std::swap(__capacity, other.__capacity);
                std::swap(__hashFamily, other.__hashFamily);
                std::swap(__hashFunctions, other.__hashFunctions);
                std::swap(__partition_capacities, other.__partition_capacities);
                std::swap(__start_indices, other.__start_indices);
                std::swap(__end_indices, other.__end_indices);
                if constexpr(StoreHashFunctions)
                {
                    std::swap(__usedHashFunctions, other.__usedHashFunctions);
                }
            }

            friend void swap(CuckooTable& a, CuckooTable& b) noexcept
            {
                a.swap(b);
            }

        public:

            using key_type = Key;
            using value_type = Value;    
            using entry_type = Entry;
            static constexpr size_t arity = Arity;
            
            class RehashAccess
            {
                private:
                    friend class CuckooTable;
                    CuckooTable& table;
                    explicit RehashAccess(CuckooTable& table) : table(table) {}
            
                public:

                    using bucket_type = CuckooTable::Bucket;
                    using bucketState = BucketState;
                    using entry_type = CuckooTable::entry_type;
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
                        table.__array = array;
                        table.__hashFunctions = table.__hashFamily->constructFunctions(Arity);
                        if constexpr (StoreHashFunctions)
                        {
                            for(auto& func : table.__hashFunctions)
                            {
                                table.__usedHashFunctions.push_back(func->clone());
                            }
                        }

                        compute_equal_split_partitions(table.__capacity, table.arity, table.__partition_capacities);
                        computePartitionBoundaries(table.__partition_capacities, table.__start_indices, table.__end_indices);
                    }
            };

            static_assert(is_rehash_strategy<RehashStrategy, RehashAccess>);

            class InsertAccess
            {
                private:

                    friend class CuckooTable;
                    CuckooTable& table;
                    explicit InsertAccess(CuckooTable& table) : table(table) {}

                public:
                    static constexpr size_t arity = Arity;
                    using entry_type = CuckooTable::entry_type;
                    using key_type = CuckooTable::key_type;

                    std::vector<std::unique_ptr<IHashFunction<Key>>>& getHashFunctions() const
                    {
                        return table.__hashFunctions;
                    }

                    bool isEmpty(size_t i, size_t k) const
                    {
                        size_t index = table.__start_indices[i] + k;
                        return table.__array[index].state == BucketState::EMPTY;
                    }

                    Entry* getEntry(size_t i, size_t k)
                    {
                        size_t index = table.__start_indices[i] + k;
                        return table.__array[index].state == BucketState::EMPTY ? nullptr : &table.__array[index].entry;
                    }

                    size_t placeEntry(size_t i, size_t k, Entry& entry)
                    {
                        size_t index = table.__start_indices[i] + k;
                        table.__array[index].state = BucketState::OCCUPIED;
                        table.__array[index].entry = entry;
                        return index;
                    }

                    size_t getTableSize(size_t i) const
                    {
                        return table.__end_indices[i] - table.__start_indices[i];
                    }
            };

            static_assert(CuckooInsertStrategyConcept<InsertStrategy, InsertAccess>);
            
            CuckooTable(size_t capacity = 120, const IHashFamily<Key>& hashFamily = TabulationHashFamily<Key>{}) :
                __capacity(capacity),
                __size(0),
                __array(new Bucket[capacity]),
                __hashFamily(hashFamily.clone()),
                __hashFunctions(hashFamily.constructFunctions(Arity)),
                __rehashAccess(*this),
                __insertAccess(*this)
            {          
                if constexpr (StoreHashFunctions)
                {
                    for(auto& func : __hashFunctions)
                    {
                        __usedHashFunctions.push_back(func->clone());
                    }
                } 
                __partition_capacities.reserve(Arity);
                __start_indices.reserve(Arity);
                __end_indices.reserve(Arity);
                compute_equal_split_partitions(capacity, Arity, __partition_capacities);
                computePartitionBoundaries(__partition_capacities, __start_indices, __end_indices);
            }
            
            CuckooTable(const IHashFamily<Key>& hashFamily) : CuckooTable(120, hashFamily){}

            CuckooTable(const CuckooTable& other) :
                __capacity(other.__capacity),
                __size(other.__size),
                __hashFamily(other.__hashFamily->clone()),
                __rehashAccess(*this),
                __insertAccess(*this),
                __insertStrategy(other.__insertStrategy),
                __partition_capacities(other.__partition_capacities),
                __start_indices(other.__start_indices),
                __end_indices(other.__end_indices)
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

            CuckooTable(CuckooTable&& other) noexcept :
                __array(other.__array),
                __size(other.__size),
                __capacity(other.__capacity),
                __hashFamily(std::move(other.__hashFamily)),
                __hashFunctions(std::move(other.__hashFunctions)),
                __partition_capacities(std::move(other.__partition_capacities)),
                __start_indices(std::move(other.__start_indices)),
                __end_indices(std::move(other.__end_indices)),
                __rehashAccess(*this),
                __insertAccess(*this)
            {
                other.__size = 0;
                other.__hashFamily = this->__hashFamily->clone();
                other.__hashFamily->reset();
                other.__hashFunctions = other.__hashFamily->constructFunctions(1);
                
                if constexpr (std::is_same_v<NoResize, ResizeStrategy>) other.__capacity = this->__capacity;
                else                                                    other.__capacity = 120;

                other.__array = new Bucket[other.__capacity];
                other.__partition_capacities.clear();
                other.__start_indices.clear();
                other.__end_indices.clear();
                
                compute_equal_split_partitions(other.__capacity, Arity, other.__partition_capacities);
                computePartitionBoundaries(other.__partition_capacities, other.__start_indices, other.__end_indices);
                
                if constexpr(StoreHashFunctions)
                {
                    __usedHashFunctions = std::move(other.__usedHashFunctions);
                }
            }

            ~CuckooTable()
            {
                delete[] __array;
            }

            CuckooTable& operator=(const CuckooTable& other)
            {
                if(this != &other)
                {
                    CuckooTable temp(other);
                    swap(temp);
                }
                return *this;
            }

            CuckooTable& operator=(CuckooTable&& other) noexcept
            {
                swap(other);
                return *this;
            }

            // Reuses the memory of the current table to copy the content of the other table, without deallocating and reallocating memory.
            // This is used for benchmarking purposes, to avoid the overhead of memory allocation and deallocation when copying the table.
            void copy_assign_inplace(const CuckooTable& other)
            {
                    assert(this->__capacity == other.__capacity);
                    std::memcpy(this->__array, other.__array, other.__capacity * sizeof(Bucket));
                    this->__size = other.__size;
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

            size_t capacity() const {return __capacity;}

            size_t size() const {return __size;}

            size_t insert(const Key& key) requires (std::is_same_v<Value, void>)
            {
                Entry entry{key};
                return insert_common(entry);
            }

            template<typename V = Value>
            size_t insert(const Key& key, const V& value) requires (! std::is_same_v<Value, void>)
            {
                Entry entry{key, value};
                return insert_common(entry);
            }

            bool contains(const Key& key) const
            {
                return contains_internal(key) != npos;
            }

            std::optional<Value> find(const Key& key) const requires (! std::is_same_v<Value, void>)
            {
                size_t index = contains_internal(key);
                return index == npos
                    ? std::nullopt
                    : std::optional<Value>{__array[index].entry.value};
            }

            size_t remove(const Key& key) requires ( std::is_same_v<ResizeStrategy, NoResize>)
            {
                size_t index = contains_internal(key);
                if(index != npos)
                {
                    __array[index].state = BucketState::EMPTY;
                    __size--;
                }
                return index;
            }

            size_t remove(const Key& key) requires (! std::is_same_v<ResizeStrategy, NoResize>)
            {
                size_t index = contains_internal(key);
                if(index != npos)
                {
                    __array[index].state = BucketState::EMPTY;
                    __size--;
                    if(ResizeStrategy::needsResize(__size, __capacity) == ResizeNeeds::DECREASE)
                    {
                        rehash_internal(ResizeStrategy::decrease(__capacity));   
                    }
                }
                return index;
            }

            const std::vector<std::unique_ptr<IHashFunction<Key>>>& hashFunctionHistory() const requires StoreHashFunctions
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