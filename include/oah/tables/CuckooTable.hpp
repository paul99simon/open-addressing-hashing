#pragma once

#include <cstddef>
#include <optional>
#include <vector>
#include <memory>
#include <variant>

#include "oah/util/Partitioning.hpp"
#include "oah/hashing/IHashFamily.hpp"
#include "oah/hashing/IHashFunction.hpp"
#include "oah/rehashStrategies/RehashStrategyConcept.hpp"
#include "oah/resizeStrategies/ResizeStrategyConcept.hpp"

#include "oah/core/Core.hpp"
#include "oah/hashing/TabulationHashFamily.hpp"
#include "oah/rehashStrategies/LinearScanRehashStrategy.hpp"
#include "oah/resizeStrategies/NoResize.hpp"

namespace oah::tables
{
    using namespace oah::core;
    using namespace oah::hashing;
    using namespace oah::partitioning;
    using namespace oah::rehash_strategies;
    using namespace oah::resize_strategies;
    using namespace oah::tables;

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
        {Strategy:: template insert(access, entry)} -> std::same_as<size_t>;
    };

    template<size_t Arity, unsigned int Seed = 0, size_t MaxTries = 500>
    struct CuckooRandomWalkInsert
    {
        private:

            inline static thread_local std::mt19937 engine = []
            {
                if constexpr (Seed == 0)
                {
                    return std::mt19937{std::random_device{}()};
                } 
                else
                {
                    return std::mt19937{Seed};
                }
            }();

            inline static std::uniform_int_distribution<size_t> distribution{0, Arity-1};

        public:

            template<typename AccessType>
            requires CuckooAccessConcept<AccessType> && (AccessType::arity == Arity)
            static size_t insert(AccessType& access, typename AccessType::entry_type& entry)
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
        ResizeStrategyConcept<ResizeStrategy>
    class CuckooTable
    {
        private:
            template<typename KeyType, typename ValueType>
            requires std::equality_comparable<Key>
            struct BucketType
            {
                EntryType<KeyType, ValueType> entry;
                BucketState state = BucketState::EMPTY;
            };

            using Entry  = EntryType<Key, Value>;
            using Bucket = BucketType<Key, Value>;
            using RehashStrategy = LinearScanRehashStrategy;

            static constexpr size_t npos = static_cast<size_t>(-1);

            Bucket* array;
            
            std::unique_ptr<IHashFamily<Key>> hashFamily;
            std::vector<std::unique_ptr<IHashFunction<Key>>> hashFunctions;

            std::conditional_t<StoreHashFunctions,
                std::vector<std::unique_ptr<IHashFunction<Key>>>,
                std::monostate
            > usedHashFunctions;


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
                    size_t hash = (*hashFunctions[i])(key);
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
                if constexpr(!AssumeUniqueKeys)
                {
                    size_t index = contains_internal(entry.key);
                    if(index != npos)
                    {
                        array[index].entry = entry;
                        return index;
                    }
                }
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
                        table.hashFunctions = table.hashFamily->constructFunctions(Arity);
                        if constexpr (StoreHashFunctions)
                        {
                            for(auto& func : table.hashFunctions)
                            {
                                table.usedHashFunctions.push_back(func->clone());
                            }
                        }

                        compute_equal_split_partitions(table.capacity, table.arity, table.partition_capacities);
                        computePartitionBoundaries(table.partition_capacities, table.start_indices, table.end_indices);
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
                    using key_type = CuckooTable::key_type;

                    std::vector<std::unique_ptr<IHashFunction<Key>>>& getHashFunctions() const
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


            CuckooTable(size_t capacity = 120, const IHashFamily<Key>& hashFamily = TabulationHashFamily<Key>{}) :
                capacity(capacity),
                size(0),
                array(new Bucket[capacity]),
                hashFamily(hashFamily.clone()),
                hashFunctions(hashFamily.constructFunctions(Arity)),
                rehashAccess(*this),
                insertAccess(*this)
            {          
                if constexpr (StoreHashFunctions)
                {
                    for(auto& func : hashFunctions)
                    {
                        usedHashFunctions.push_back(func->clone());
                    }
                } 
                partition_capacities.reserve(Arity);
                start_indices.reserve(Arity);
                end_indices.reserve(Arity);
                compute_equal_split_partitions(capacity, Arity, partition_capacities);
                computePartitionBoundaries(partition_capacities, start_indices, end_indices);
            }

            size_t getCapacity() {return capacity;}

            size_t getSize() {return size;}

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

            const std::vector<std::unique_ptr<IHashFunction<Key>>>& hashFunctionHistory() const requires StoreHashFunctions
            {
                return usedHashFunctions;
            }
    };
}