#pragma once

#include <cstddef>
#include <optional>
#include <span>
#include <memory>
#include <variant>
#include <cassert>

#include "oah/core/Core.hpp"
#include "oah/hashing/TabulationHashFamily.hpp"
#include "oah/probingStrategies/LinearProbingStrategy.hpp"
#include "oah/rehashStrategies/LinearScanRehashStrategy.hpp"
#include "oah/resizeStrategies/NoResize.hpp"

namespace oah
{
    template<
        typename Key,
        typename Value,
        typename ProbingStrategy = LinearProbing,
        typename ResizeStrategy = NoResize,
        bool AssumeUniqueKeys = false,
        bool Analyzable = false,
        bool StoreHashFunctions = false
    >
    requires
        std::equality_comparable<Key> &&
        is_probing_strategy<ProbingStrategy> &&
        is_resize_strategy<ResizeStrategy>
    class RobinHoodTable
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
                size_t probeComplexity = 0;
            };

            template<typename KeyType, typename ValueType>
            struct BucketType<KeyType, ValueType, true>
            {
                EntryType<KeyType, ValueType> entry;
                BucketState state = BucketState::EMPTY;
                size_t probeComplexity = 0;
                size_t getInsertionTries() const {return probeComplexity;}
            };

            using Entry = oah::EntryType<Key, Value>;
            using Bucket = BucketType<Key, Value, Analyzable>;
            using RehashStrategy = LinearScanRehashStrategy;

            Bucket* __array;
            size_t __capacity = 0;
            size_t __size = 0;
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
                size_t index = 0;
                size_t hash = (*__hashFunctions[0])(key);
                
                for(int i = 0 ; i < __capacity ; i++)
                {
                    index = __probe(hash, i, __capacity);
                    Bucket& bucket = __array[index];
                    if(bucket.state == BucketState::DELETED) continue; 
                    if(bucket.state == BucketState::EMPTY) break;
                    if(bucket.entry.key == key) return index;
                    if(bucket.probeComplexity < i) return npos;
                }
                return npos;
            }

            size_t insert_internal(Entry& entry)
            {
                size_t hash = (*__hashFunctions[0])(entry.key);
                size_t index = 0;
                size_t i = 0;

                while(i < __capacity)
                {
                    index = __probe(hash, i, __capacity);
                    Bucket& currentBucket = __array[index];
                    
                    if(currentBucket.state == OCCUPIED)
                    {   
                        if constexpr (!AssumeUniqueKeys)
                        {
                            if(currentBucket.entry.key == entry.key)
                            {
                                currentBucket.entry = entry;
                                return index;
                            }
                        }

                        if(currentBucket.probeComplexity < i)
                        {   
                            std::swap(currentBucket.probeComplexity, i);
                            std::swap(currentBucket.entry, entry);
                            hash = (*__hashFunctions[0])(entry.key);
                        }
                    }
                    else
                    {
                        currentBucket.entry = entry;
                        currentBucket.state = BucketState::OCCUPIED;
                        currentBucket.probeComplexity = i;
                        return index;
                    }
                    i++;
                }
                return npos;
            }

            size_t insert_common(Entry& entry) requires (std::is_same_v<ResizeStrategy, NoResize>)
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

            void swap(RobinHoodTable& other) noexcept
            {
                std::swap(__array, other.__array);
                std::swap(__size, other.__size);
                std::swap(__capacity, other.__capacity);
                std::swap(__hashFamily, other.__hashFamily);
                std::swap(__hashFunctions, other.__hashFunctions);
                if constexpr(StoreHashFunctions)
                {
                    std::swap(__usedHashFunctions, other.__usedHashFunctions);
                }
            }

            friend void swap(RobinHoodTable& a, RobinHoodTable& b) noexcept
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
                    friend class RobinHoodTable;
                    RobinHoodTable& table;
                    explicit RehashAccess(RobinHoodTable& table) : table(table) {}
            
                public:
                    using bucket_type = RobinHoodTable::Bucket;
                    using bucketState = BucketState;
                    using entry_type = RobinHoodTable::entry_type;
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
                        table.__hashFunctions = table.__hashFamily->constructFunctions(1);
                        if constexpr (StoreHashFunctions)
                        {
                            for(auto& func : table.__hashFunctions)
                            {
                                table.__usedHashFunctions.push_back(func->clone());
                            }
                        }
                    }
            };

            static_assert(is_rehash_strategy<RehashStrategy, RehashAccess>);

            RobinHoodTable(size_t capacity = 128, const IHashFamily<Key>& hashFamily = TabulationHashFamily<Key>{}) : 
                __capacity(capacity),
                __array(new Bucket[capacity]),
                __hashFamily(hashFamily.clone()),
                __hashFunctions(hashFamily.constructFunctions(1)),
                __rehashAccess(*this)
            {
                if constexpr (StoreHashFunctions)
                {
                    for(auto& func : __hashFunctions)
                    {
                        __usedHashFunctions.push_back(func->clone());
                    }
                }
            }

            RobinHoodTable(const IHashFamily<Key>& hashFamily) : RobinHoodTable(128, hashFamily){}

            RobinHoodTable(const RobinHoodTable& other) :
                __capacity(other.__capacity),
                __size(other.__size),
                __hashFamily(other.__hashFamily->clone()),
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

            RobinHoodTable(RobinHoodTable&& other) noexcept :
                __array(other.__array),
                __size(other.__size),
                __capacity(other.__capacity),
                __hashFamily(std::move(other.__hashFamily)),
                __hashFunctions(std::move(other.__hashFunctions)),
                __rehashAccess(*this)
            {
                other.__size = 0;
                other.__hashFamily = this->__hashFamily->clone();
                other.__hashFamily->reset();
                other.__hashFunctions = other.__hashFamily->constructFunctions(1);
                
                if constexpr (std::is_same_v<NoResize, ResizeStrategy>) other.__capacity = this->__capacity;
                else                                                    other.__capacity = 128;

                other.__array = new Bucket[other.__capacity];

                if constexpr(StoreHashFunctions)
                {
                    __usedHashFunctions = std::move(other.__usedHashFunctions);
                }
            }

            ~RobinHoodTable()
            {
                delete[] __array;
            }

            RobinHoodTable& operator=(const RobinHoodTable& other)
            {
                if(this != &other)
                {
                    RobinHoodTable temp(other);
                    swap(temp);
                }
                return *this;
            }

            RobinHoodTable& operator=(RobinHoodTable&& other) noexcept
            {
                swap(other);
                return *this;
            }

            // Reuses the memory of the current table to copy the content of the other table, without deallocating and reallocating memory.
            // This is used for benchmarking purposes, to avoid the overhead of memory allocation and deallocation when copying the table.
            void copy_assign_inplace(const RobinHoodTable& other)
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

            size_t size() const  {return __size;}

            size_t capacity() const {return __capacity;}

            size_t insert(const Key& key) requires (std::is_same_v<Value, void>)
            {
                Entry entry {key};
                return insert_common(entry);
            }

            template<typename V = Value>
            size_t insert(const Key& key, const V& value) requires (!std::is_same_v<Value, void>)
            {
            Entry entry {key, value};
            return insert_common(entry); 
            }

            bool contains(const Key& key) const
            {
                return contains_internal(key) != npos;
            }

            size_t remove(const Key& key) requires (std::is_same_v<ResizeStrategy, NoResize>)
            {
                size_t index = contains_internal(key);
                if(index != npos)
                {
                    __array[index].state = BucketState::DELETED;
                    __size--;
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
                    if(ResizeStrategy::needsResize(__size, __capacity) == DECREASE)
                    {
                        rehash_internal(ResizeStrategy::decrease(__capacity));
                    }
                }
                return index;
            }

            std::optional<Value> find(const Key& key) const requires (! std::is_same_v<Value, void>)
            {
                size_t index = contains_internal(key);
                return index == npos ? std::nullopt : std::optional<Value>{__array[index].entry.value};
            }

            std::span<const Bucket> getArray() const requires Analyzable
            {   
                return {__array, __capacity};
            }

            const std::vector<std::unique_ptr<IHashFunction<Key>>>& hashFunctionHistory() const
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