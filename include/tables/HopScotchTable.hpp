#pragma once

#include <cstddef>
#include <bitset>
#include <optional>
#include <stdexcept>

#include "concepts/HashFamilyConcept.hpp"
#include "concepts/RehashStrategyConcept.hpp"
#include "concepts/ResizePolicyConcept.hpp"


#include "entry/Entry.hpp"
#include "hashing/StdHashFamily.hpp"
#include "probingPolicies/ProbingPolicies.hpp"
#include "rehashStrategies/LinearScanRehashStrategy.hpp"
#include "resizePolicies/NoResize.hpp"

enum BucketState {EMPTY, OCCUPIED};

template<typename Key, typename Value, size_t NeighborhoodSize>
requires std::equality_comparable<Key>
struct Bucket
{
    Entry<Key, Value> entry;
    BucketState state = BucketState::EMPTY;
    std::bitset<NeighborhoodSize> neighborhood;
};

template<
    typename Key,
    typename Value = void,
    size_t NeighborhoodSize = 32,
    typename HashFamily = StdHashFamily<Key>,
    typename ResizePolicy = NoResize>
requires
    std::equality_comparable<Key> &&
    HashFamilyConcept<HashFamily, Key> &&
    ResizePolicyConcept<ResizePolicy>
class HopScotchTable
{
    private:

        using Entry = ::Entry<Key, Value>;
        using Bucket = ::Bucket<Key, Value, NeighborhoodSize>;
        using LinearProbe = LinearProbing<1>;
        using HashFunction = HashFamily::hash_type;
        using RehashStrategy = LinearScanRehashStrategy;

        static constexpr size_t npos = static_cast<size_t>(-1);

        Bucket* array;
        size_t capacity = 0;
        size_t size  = 0;
        HashFamily family;
        HashFunction hashFunction;
        LinearProbe linearProbe;

    public:
        class RehashAccess; /*forward declaration*/

    private:
        RehashAccess rehashAccess;

        void rehash_internal(size_t newCapacity) requires (! std::is_same_v<ResizePolicy, NoResize>)
        {
            RehashStrategy::rehash(rehashAccess, newCapacity);
        }

        size_t contains_internal(const Key& key) const
        {
            size_t home = hashFunction(key) % capacity;
            auto mask = array[home].neighborhood;

            for (size_t offset = 0; offset < NeighborhoodSize; offset++)
            {
                if (!mask.test(offset)) continue;
            
                size_t index = (home + offset) % capacity;

                if( array[index].state == BucketState::OCCUPIED && array[index].entry.key == key)
                {
                    return index;
                }
            }
            return npos;
        }

        size_t insert_internal(const Entry& entry)
        {
            size_t hash = hashFunction(entry.key);
            size_t home = hash % capacity;
            Bucket& homeBucket = array[home];

            //If entry is already contained in the table return its index.
            for (size_t offset = 0; offset < NeighborhoodSize; offset++)
            {
                if (! homeBucket.neighborhood.test(offset)) continue;

                size_t testIndex = (home + offset) % capacity;
                Bucket& testBucket = array[testIndex];
                if( testBucket.state == BucketState::OCCUPIED && testBucket.entry.key == entry.key)
                {
                    testBucket.entry = entry;
                    return testIndex;
                } 
            }
            
            //No insertion possible
            if(homeBucket.neighborhood.all()) return npos;

            size_t freePos = home;
            
            //compute first free spot and its distance after home bucket
            while(array[freePos].state != BucketState::EMPTY)
            {
                freePos = (freePos+1) % capacity;
            }

            size_t distance = (freePos + capacity - home) % capacity;

            //swaping seqeuence
            while(distance >= NeighborhoodSize)
            {
                //initialization of variables
                bool moved = false;
                size_t searchIndex = 0;
                size_t searchHome = 0;
                size_t searchHomeOffset = 0;
                size_t searchHomeFreeDist = 0;

                for (size_t i = NeighborhoodSize -1; i > 0; i--)
                {
                    searchIndex = (freePos + capacity - i) % capacity;
                    searchHome = hashFunction(array[searchIndex].entry.key) % capacity;
                    searchHomeOffset = (searchIndex + capacity - searchHome) % capacity;
                    searchHomeFreeDist = (freePos + capacity - searchHome) % capacity;
                    
                    Bucket& searchHomeBucket = array[searchHome];

                    if(searchHomeFreeDist < NeighborhoodSize)
                    {
                        searchHomeBucket.neighborhood.set(searchHomeOffset, false);
                        searchHomeBucket.neighborhood.set(searchHomeFreeDist, true);
                        std::swap(array[freePos].entry, array[searchIndex].entry);
                        std::swap(array[freePos].state, array[searchIndex].state);
                        //array[freePos].state = BucketState::OCCUPIED;
                        //array[searchIndex].state = BucketState::EMPTY;

                        freePos = searchIndex;
                        distance = (freePos - home) % capacity;
                        moved = true;
                        break;
                    }
                }

                //No such sequence of swaps exists.
                if(!moved) return npos;
            }

            array[freePos].entry = entry;
            array[freePos].state = BucketState::OCCUPIED;
            array[home].neighborhood.set(distance, true);
            return freePos;
        }

        size_t insert_common(const Entry& entry) requires ( std::is_same_v<ResizePolicy, NoResize>)
        {
            size_t index = insert_internal(entry);
            if(index != npos) size++;
            return index;
        }
        
        size_t insert_common(const Entry& entry) requires (! std::is_same_v<ResizePolicy, NoResize>)
        {
            size_t index = insert_internal(entry);
            while(index == npos)
            {
                rehash_internal(ResizePolicy::increase(capacity));
                index = insert_internal(entry);
            }
            size++;

            if(ResizePolicy::needsResize(size, capacity) == ResizeNeeds::INCREASE)
            {
                rehash_internal(ResizePolicy::increase(capacity));
                index = contains_internal(entry.key);
            }
            return index;
        }

    public:
        using key_type = Key;
        using value_type = Value;
        using entry_type = Entry;

        class RehashAccess
        {
            private:
                friend class HopScotchTable;
                HopScotchTable& table;
                explicit RehashAccess(HopScotchTable& table) : table(table) {}
        
            public:
                using bucket_type = HopScotchTable::Bucket;
                using bucketState = BucketState;
                using entry_type = HopScotchTable::entry_type;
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
                    table.hashFunction = table.family.constructFunction();
                }
        };

        static_assert(RehashStrategyConcept<RehashStrategy, RehashAccess>);

        HopScotchTable(size_t capacity = 100) :
            family(HashFamily{}),
            hashFunction(family.constructFunction()),
            rehashAccess(*this)
        {
            if(NeighborhoodSize > capacity) throw std::runtime_error("capacity must be at least as big as neighborhood size");
            this->capacity = capacity;
            this->array = new Bucket[capacity];
        }

        ~HopScotchTable()
        {
            delete[] array;
        }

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

        size_t remove(const Key& key) requires ( std::is_same_v<ResizePolicy, NoResize>)
        {
            size_t home = hashFunction(key) % capacity;
            auto mask = array[home].neighborhood;

            for (size_t offset = 0; offset < NeighborhoodSize; offset++)
            {
                if (!mask.test(offset)) continue;

                size_t candidate = (home + offset) % capacity;

                if( array[candidate].state == BucketState::OCCUPIED && array[candidate].entry.key == key)
                {
                    array[candidate].state = BucketState::EMPTY;
                    array[home].neighborhood.reset(offset);
                    size--;
                    return candidate;
                }
            }
            return npos;
        }       

        size_t remove(const Key& key) requires (! std::is_same_v<ResizePolicy, NoResize>)
        {
            size_t home = hashFunction(key) % capacity;
            auto mask = array[home].neighborhood;

            for (size_t offset = 0; offset < NeighborhoodSize; offset++)
            {
                if (!mask.test(offset)) continue;

                size_t candidate = (home + offset) % capacity;

                if( array[candidate].state == BucketState::OCCUPIED && array[candidate].entry.key == key)
                {
                    array[candidate].state = BucketState::EMPTY;
                    array[home].neighborhood.reset(offset);
                    size--;

                    if(ResizePolicy::needsResize(size, capacity) == ResizeNeeds::DECREASE)
                    {
                        rehash_internal(ResizePolicy::decrease(capacity));
                    }
                    return candidate;
                }
            }
            return npos;
        } 
};
