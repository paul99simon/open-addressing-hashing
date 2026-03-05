#pragma once

#include <cstddef>
#include <optional>
#include <algorithm>
#include <random>

#include <iostream>

#include "concepts/HashFamilyConcept.hpp"
#include "concepts/HashFunctionConcept.hpp"
#include "concepts/CuckooInsertStrategyConcept.hpp"
#include "concepts/RehashStrategyConcept.hpp"
#include "concepts/ResizePolicyConcept.hpp"

#include "entry/Entry.hpp"
#include "hashing/TabulationHashFamily.hpp"
#include "insertStrategies/CuckooRandomWalkInsert.hpp"
#include "resizePolicies/NoResize.hpp"
#include "rehashStrategies/LinearScanRehashStrategy.hpp"

enum BucketState {EMPTY, OCCUPIED};

template<typename Key, typename Value>
requires std::equality_comparable<Key>
struct Bucket
{
    Entry<Key, Value> entry;
    BucketState state = BucketState::EMPTY;
};

template<
    typename Key,
    typename Value = void,
    size_t   Arity = 2,
    typename HashFamily = TabulationHashFamily<Key, Arity>,
    typename InsertStrategy = CuckooRandomWalkInsert<Arity>,
    typename ResizePolicy = NoResize>
requires
    std::equality_comparable<Key> &&
    HashFamilyConcept<HashFamily, Key> &&
    HashFunctionConcept<typename HashFamily::hash_type, Key> &&
    ResizePolicyConcept<ResizePolicy>
class CuckooTable
{
    private:
        
        using Entry  = ::Entry<Key, Value>;
        using Bucket = ::Bucket<Key, Value>;
        using HashFunction = HashFamily::hash_type;
        using RehashStrategy = LinearScanRehashStrategy;

        Bucket* array;
        
        HashFamily family;
        std::array<HashFunction, Arity> hashFunctions;
        std::array<size_t, Arity> start_indices;
        std::array<size_t, Arity> end_indices;

        InsertStrategy insertStrategy;

        size_t capacity = 0;
        size_t size = 0;

        void reHash_internal(size_t newCapacity) requires (! std::is_same_v<ResizePolicy, NoResize>)
        {
            RehashAccess access(*this);
            RehashStrategy::rehash(access, newCapacity);
        }

        size_t contains_internal(const Key& key) const
        {
            for(size_t i = 0; i < Arity; i++)
            {
                size_t hash = hashFunctions[i](key);
                size_t tableSize = end_indices[i] - start_indices[i];
                if(tableSize == 0) continue;

                size_t candidate = start_indices[i] + (hash % tableSize);

                if(array[candidate].state != BucketState::OCCUPIED) continue;
                if(array[candidate].entry.key == key) return candidate;
            }
            return static_cast<size_t>(-1);
        }

        size_t insert_internal(Entry& entry)
        {
            InsertAccess access(*this);
            return InsertStrategy::insert(access, entry);
        }

        size_t insert_common(Entry& entry)
        {
            size_t index = insert_internal(entry);

            if(index != static_cast<size_t>(-1))
            {
                size++;
            }

            if constexpr(! std::is_same_v<ResizePolicy, NoResize>)
            {
                while(index == static_cast<size_t>(-1))
                {
                    reHash_internal(ResizePolicy::increase(capacity));   
                    index = insert_internal(entry);
                }
                size++;
            }

            if constexpr(! std::is_same_v<ResizePolicy, NoResize>)
            {
                ResizeNeeds resizeNeed = ResizePolicy::needsResize(size, capacity);

                if(resizeNeed == ResizeNeeds::INCREASE)
                {
                    reHash_internal(ResizePolicy::increase(capacity));  
                    index = contains_internal(entry.key); 
                }
            }

            return index;
        }

        void computeIndices()
        {
            size_t baseSize = capacity / Arity;
            size_t rest = capacity % Arity;

            for(size_t i = 0; i < Arity; i++)
            {
                size_t currentSize = baseSize;
                if(rest > 0)
                {
                    currentSize++;
                    rest--;
                }

                start_indices[i] = i == 0 ? 0 : end_indices[i-1];
                end_indices[i] = i == (Arity - 1) ? capacity : start_indices[i] + currentSize;
            }
        }

    public:

        using key_type = Key;
        using value_type = Value;    
        using entry_type = Entry;
        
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
                using resize_policy = ResizePolicy;
                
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
                    table.hashFunctions = table.family.constructFunctions(std::array<uint, Arity>{});
                    table.computeIndices();
                }
        };

        static_assert(RehashStrategyConcept<RehashStrategy, RehashAccess>);

        class InsertAccess
        {
            private:

                friend class CuckooTable;
                CuckooTable& table;
                explicit InsertAccess(CuckooTable& table) : table(table) {}

            public:
                static constexpr size_t arity = Arity;
                using entry_type = CuckooTable::entry_type;
                using hashFunction_type = CuckooTable::HashFunction;

                std::array<HashFunction, Arity> getHashFunctions()
                {
                    return table.hashFunctions;
                }

                bool isEmpty(size_t i, size_t k)
                {
                    size_t location = table.start_indices[i] + k;
                    return table.array[location].state == BucketState::EMPTY;
                }

                Entry* getEntry(size_t i, size_t k)
                {
                    size_t location = table.start_indices[i] + k;
                    return table.array[location].state == BucketState::EMPTY ? nullptr : &table.array[location].entry;
                }

                size_t placeEntry(size_t i, size_t k, Entry& entry)
                {
                    size_t index = table.start_indices[i] + k;
                    table.array[index].state = BucketState::OCCUPIED;
                    table.array[index].entry = entry;
                    return index;
                }

                size_t getTableSize(size_t i)
                {
                    return table.end_indices[i] - table.start_indices[i];
                }
        };

        static_assert(CuckooInsertStrategyConcept<InsertStrategy, InsertAccess>);
        
        ~CuckooTable()
        {
            delete[] array;
        }

        CuckooTable(size_t capacity = 120, std::array<unsigned int, Arity> seeds = std::array<unsigned int, Arity>{})
        {
            this->capacity = capacity;
            this->size = 0;
            this->array = new Bucket[capacity];
            this->family = HashFamily{};
            this->hashFunctions = family.constructFunctions(seeds);
            computeIndices();
        }

        size_t getCapacity()
        {
            return capacity;
        }

        size_t getSize()
        {
            return size;
        }

        size_t insert(const Key& key) requires (std::is_same_v<Value, void>)
        {
            size_t existing = contains_internal(key);
            if(existing != static_cast<size_t>(-1))
            {
                return existing;
            }
            
            Entry entry{key};
            return insert_common(entry);
        }

        template<typename V = Value>
        size_t insert(const Key& key, const V& value) requires (! std::is_same_v<Value, void>)
        {
            size_t existing = contains_internal(key);
            if(existing != static_cast<size_t>(-1))
            {
                array[existing].entry.value = value;
                return existing;
            }

            Entry entry{key, value};
            return insert_common(entry);
        }

        bool contains(const Key& key) const
        {
            return contains_internal(key) != static_cast<size_t>(-1);
        }

        std::optional<Value> find(const Key& key) const requires (! std::is_same_v<Value, void>)
        {
            size_t index = contains_internal(key);
            return index == static_cast<size_t>(-1)
                ? std::nullopt
                : std::optional<Value>{array[index].entry.value};
        }

        size_t remove(const Key& key)
        {
            size_t index = contains_internal(key);

            if(index != static_cast<size_t>(-1))
            {
                array[index].state = BucketState::EMPTY;
                size--;

                if constexpr(! std::is_same_v<ResizePolicy, NoResize>)
                {
                    ResizeNeeds resizeNeed = ResizePolicy::needsResize(size, capacity);

                    if(resizeNeed == ResizeNeeds::DECREASE)
                    {
                        reHash_internal(ResizePolicy::decrease(capacity));   
                    }
                }
            }

            return index;
        }
};