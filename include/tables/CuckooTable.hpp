#pragma once

#include <cstddef>
#include <optional>
#include <algorithm>
#include <random>

#include <iostream>

#include "concepts/HashFamilyConcept.hpp"
#include "concepts/HashFunctionConcept.hpp"
#include "concepts/CuckooInsertStrategyConcept.hpp"
#include "concepts/ResizePolicyConcept.hpp"

#include "entry/Entry.hpp"
#include "hashing/TabulationHashFamily.hpp"
#include "insertStrategies/CuckooRandomWalkInsert.hpp"
#include "resizePolicies/NoResize.hpp"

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
    size_t   d = 2,
    typename HashFamily = TabulationHashFamily<Key, d>,
    typename InsertStrategy = CuckooRandomWalkInsert<d>,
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

        Bucket* array;
        
        HashFamily family;
        std::array<HashFunction, d> hashFunctions;
        std::array<size_t, d> start_indices;
        std::array<size_t, d> end_indices;

        InsertStrategy insertStrategy;

        size_t capacity = 0;
        size_t size = 0;

        void reHash(size_t newCapacity) requires (! std::is_same_v<ResizePolicy, NoResize>)
        {
            Bucket* temp = array;
            size_t oldCapacity = capacity;
            Access access(*this);
            bool done = false;
            
            while(!done)
            {
                done = true;
                capacity = newCapacity;
                array = new Bucket[capacity];
                computeIndices();
                hashFunctions = family.constructFunctions(std::array<unsigned int, d>{});

                for(size_t i = 0 ; i < oldCapacity; i++)
                {
                    if(temp[i].state == BucketState::OCCUPIED)
                    {
                        size_t location = InsertStrategy::insert(access, temp[i].entry);
                        if(location == static_cast<size_t>(-1))
                        {
                            newCapacity = ResizePolicy::increase(capacity);
                            delete[] array;
                            done = false;
                            break;
                        }
                    }
                }
            }

            delete[] temp;
        }

        size_t insert(Entry& entry)
        {
            if constexpr(! std::is_same_v<ResizePolicy, NoResize>)
            {
                ResizeNeeds resizeNeed = ResizePolicy::needsResize(size, capacity);

                if(resizeNeed == ResizeNeeds::INCREASE)
                {
                    reHash(ResizePolicy::increase(capacity));   
                }
            }

            //check for duplicates and update
            for(int i = 0; i < d; i++)
            {
                size_t hash = hashFunctions[i](entry.key);
                size_t tableSize = end_indices[i] - start_indices[i];
                size_t location = start_indices[i] + (hash % tableSize);

                if(array[location].entry.key == entry.key)
                {
                    array[location].entry = entry;
                    return location;
                }
            }

            Access access(*this);
            
            while (true)
            {
                size_t location = InsertStrategy::insert(access, entry);

                if (location != static_cast<size_t>(-1))
                {
                    size++;
                    return location;
                }

                if constexpr (std::is_same_v<ResizePolicy, NoResize>)
                {
                    return static_cast<size_t>(-1);
                }
                else
                {
                    reHash(ResizePolicy::increase(capacity));
                }
            }
        }

        void computeIndices()
        {
            size_t baseSize = capacity / d;
            size_t rest = capacity % d;

            for(size_t i = 0; i < d; i++)
            {
                size_t currentSize = baseSize;
                if(rest > 0)
                {
                    currentSize++;
                    rest--;
                }

                start_indices[i] = i == 0 ? 0 : end_indices[i-1];
                end_indices[i] = i == (d - 1) ? capacity : start_indices[i] + currentSize;
            }
        }

    public:

        using key_type = Key;
        using value_type = Value;    
        using entry_type = Entry;
        
        class Access
        {
            private:

            friend class CuckooTable;
            CuckooTable& table;
                
            explicit Access(CuckooTable& table) : table(table) {}

            public:
                static constexpr size_t arity = d;
                using entry_type = CuckooTable::entry_type;
                using hashFunction_type = CuckooTable::HashFunction;

                std::array<HashFunction, d> getHashFunctions()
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
                    size_t location = table.start_indices[i] + k;
                    table.array[location].state = BucketState::OCCUPIED;
                    table.array[location].entry = entry;
                    return location;
                }

                size_t getTableSize(size_t i)
                {
                    return table.end_indices[i] - table.start_indices[i];
                }
        };

        static_assert(CuckooInsertStrategyConcept<InsertStrategy, Access>);

        
        ~CuckooTable()
        {
            delete[] array;
        }

        /*
        CuckooTable(size_t capacity = 120) 
        {
            this->capacity = capacity;
            this->size = 0;
            this->array = new Bucket[capacity];
            this->family = HashFamily{};
            std::array<unsigned int, d> seeds{};
            this->hashFunctions = family.constructFunctions(seeds);
            computeIndices();
        }*/

        CuckooTable(size_t capacity = 120, std::array<unsigned int, d> seeds = std::array<unsigned int, d>{})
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
            Entry entry{key};
            return insert(entry);
        }

        template<typename V = Value>
        size_t insert(const Key& key, const V& value) requires (! std::is_same_v<Value, void>)
        {
            Entry entry{key, value};
            return insert(entry);
        }

        bool contains(const Key& key) const
        {
            size_t location = 0;

            for(size_t i = 0; i < d; i++)
            {
                size_t tableSize = end_indices[i] - start_indices[i];
                location = start_indices[i] + (hashFunctions[i](key) % tableSize);
                Bucket& currentBucket = array[location];
                if(currentBucket.state == BucketState::OCCUPIED)
                {
                    if(currentBucket.entry.key == key) return true;
                }
            }
            return false;
        }

        std::optional<Value> find(const Key& key) const requires (! std::is_same_v<Value, void>)
        {
            size_t location = 0;

            for(size_t i = 0; i < d; i++)
            {
                size_t tableSize = end_indices[i] - start_indices[i];
                location = start_indices[i] + (hashFunctions[i](key) % tableSize);
                Bucket& currentBucket = array[location];
                if(currentBucket.state == BucketState::OCCUPIED)
                {
                    if(currentBucket.entry.key == key) return currentBucket.entry.value;
                }
            }
            return std::nullopt;
        }

        size_t remove(const Key& key)
        {
            if constexpr(! std::is_same_v<ResizePolicy, NoResize>)
            {
                ResizeNeeds resizeNeed = ResizePolicy::needsResize(size, capacity);

                if(resizeNeed == ResizeNeeds::DECREASE)
                {
                    reHash(ResizePolicy::decrease(capacity));   
                }
            }

            size_t location = 0;

            for(size_t i = 0; i < d; i++)
            {
                size_t tableSize = end_indices[i] - start_indices[i];
                location = start_indices[i] + (hashFunctions[i](key) % tableSize);
                Bucket& currentBucket = array[location];
                if(currentBucket.state == BucketState::OCCUPIED)
                {
                    if(currentBucket.entry.key == key)
                    {
                        currentBucket.state = BucketState::EMPTY;
                        size--;
                        return location;
                    }
                }
            }
            return static_cast<size_t>(-1);
        }
};