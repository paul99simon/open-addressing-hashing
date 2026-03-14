#pragma once

#include <cstddef>
#include <optional>
#include <vector>

#include "util/Partitioning.hpp"
#include "hashing/HashFamilyConcept.hpp"
#include "hashing/HashFunctionConcept.hpp"
#include "insertStrategies/CuckooInsertStrategyConcept.hpp"
#include "rehashStrategies/RehashStrategyConcept.hpp"
#include "resizeStrategies/ResizeStrategyConcept.hpp"

#include "entry/Entry.hpp"
#include "hashing/TabulationHashFamily.hpp"
#include "insertStrategies/CuckooRandomWalkInsert.hpp"
#include "rehashStrategies/LinearScanRehashStrategy.hpp"
#include "resizeStrategies/NoResize.hpp"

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
    typename HashFamily = TabulationHashFamily<Key>,
    typename InsertStrategy = CuckooRandomWalkInsert<Arity>,
    typename ResizeStrategy = NoResize>
requires
    std::equality_comparable<Key> &&
    HashFamilyConcept<HashFamily, Key> &&
    HashFunctionConcept<typename HashFamily::hash_type, Key> &&
    ResizeStrategyConcept<ResizeStrategy>
class CuckooTable
{
    private:
        
        using Entry  = ::Entry<Key, Value>;
        using Bucket = ::Bucket<Key, Value>;
        using HashFunction = HashFamily::hash_type;
        using RehashStrategy = LinearScanRehashStrategy;

        static constexpr size_t npos = static_cast<size_t>(-1);

        Bucket* array;
        
        HashFamily family;
        std::vector<HashFunction> hashFunctions;
        std::vector<size_t> partition_capacities;
        std::vector<size_t> start_indices;
        std::vector<size_t> end_indices;

        InsertStrategy insertStrategy;

        size_t capacity = 0;
        size_t size = 0;
    
    public:
        class RehashAccess; /*forward declared*/
        class InsertAccess; /*forward declared*/
    
    private:
        RehashAccess rehashAccess;
        InsertAccess insertAccess;

        void rehash_internal(size_t newCapacity) requires (! std::is_same_v<ResizeStrategy, NoResize>)
        {
            RehashStrategy::rehash(rehashAccess, newCapacity);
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
            return npos;
        }

        size_t insert_internal(Entry& entry)
        {
            return InsertStrategy::insert(insertAccess, entry);
        }

        size_t insert_common(Entry& entry) requires ( std::is_same_v<ResizeStrategy, NoResize>)
        {
            size_t index = insert_internal(entry);
            if(index != npos) size++;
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
            size++;

            if(ResizeStrategy::needsResize(size, capacity) == ResizeNeeds::INCREASE)
            {
                rehash_internal(ResizeStrategy::increase(capacity));  
                index = contains_internal(entry.key); 
            }
            return index;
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
                    table.hashFunctions = table.family.constructFunctions(std::vector<uint>(Arity,0));
                    Partitioning::compute_equal_split_partitions(table.capacity, table.arity, table.partition_capacities);
                    Partitioning::computePartitionBoundaries(table.partition_capacities, table.start_indices, table.end_indices);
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

                std::vector<HashFunction>& getHashFunctions() const
                {
                    return table.hashFunctions;
                }

                bool isEmpty(size_t i, size_t k) const
                {
                    size_t index = table.start_indices[i] + k;
                    return table.array[index].state == BucketState::EMPTY;
                }

                Entry* getEntry(size_t i, size_t k)
                {
                    size_t index = table.start_indices[i] + k;
                    return table.array[index].state == BucketState::EMPTY ? nullptr : &table.array[index].entry;
                }

                size_t placeEntry(size_t i, size_t k, Entry& entry)
                {
                    size_t index = table.start_indices[i] + k;
                    table.array[index].state = BucketState::OCCUPIED;
                    table.array[index].entry = entry;
                    return index;
                }

                size_t getTableSize(size_t i) const
                {
                    return table.end_indices[i] - table.start_indices[i];
                }
        };

        static_assert(CuckooInsertStrategyConcept<InsertStrategy, InsertAccess>);
        
        ~CuckooTable()
        {
            delete[] array;
        }

        CuckooTable(size_t capacity = 120, std::vector<unsigned int> seeds = std::vector<unsigned int>(Arity, 0)) :
            capacity(capacity),
            size(0),
            array(new Bucket[capacity]),
            family(HashFamily{}),
            hashFunctions(family.constructFunctions(seeds)),
            rehashAccess(*this),
            insertAccess(*this)
        {           
            hashFunctions.reserve(Arity);
            partition_capacities.reserve(Arity);
            start_indices.reserve(Arity);
            end_indices.reserve(Arity);
            Partitioning::compute_equal_split_partitions(capacity, Arity, partition_capacities);
            Partitioning::computePartitionBoundaries(partition_capacities, start_indices, end_indices);
        }

        size_t getCapacity() {return capacity;}

        size_t getSize() {return size;}

        size_t insert(const Key& key) requires (std::is_same_v<Value, void>)
        {
            size_t index = contains_internal(key);
            if(index != npos) return index;
            Entry entry{key};
            return insert_common(entry);
        }

        template<typename V = Value>
        size_t insert(const Key& key, const V& value) requires (! std::is_same_v<Value, void>)
        {
            size_t index = contains_internal(key);
            if(index != npos)
            {
                array[index].entry.value = value;
                return index;
            }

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
                : std::optional<Value>{array[index].entry.value};
        }

        size_t remove(const Key& key) requires ( std::is_same_v<ResizeStrategy, NoResize>)
        {
            size_t index = contains_internal(key);
            if(index != npos)
            {
                array[index].state = BucketState::EMPTY;
                size--;
            }
            return index;
        }

        size_t remove(const Key& key) requires (! std::is_same_v<ResizeStrategy, NoResize>)
        {
            size_t index = contains_internal(key);
            if(index != npos)
            {
                array[index].state = BucketState::EMPTY;
                size--;
                if(ResizeStrategy::needsResize(size, capacity) == ResizeNeeds::DECREASE)
                {
                    rehash_internal(ResizeStrategy::decrease(capacity));   
                }
            }
            return index;
        }
};