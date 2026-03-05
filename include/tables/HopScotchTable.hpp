#pragma once

#include <cstddef>
#include <bitset>
#include <optional>
#include <algorithm>

#include "concepts/HashFamilyConcept.hpp"
#include "concepts/ResizePolicyConcept.hpp"

#include "entry/Entry.hpp"
#include "hashing/StdHashFamily.hpp"
#include "probingPolicies/ProbingPolicies.hpp"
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

        Bucket* array;
        size_t capacity = 0;
        size_t size  = 0;
        HashFamily family;
        HashFunction hashFunction;
        LinearProbe linearProbe;

        //TODO: Move Rehash to a central file because of identical implementation
        void reHash_intern(size_t newCapacity) requires (! std::is_same_v<ResizePolicy, NoResize>)
        {
            Bucket* temp = array;
            size_t oldCapacity = capacity;
            bool done = false;

            while(!done)/*replace with Predicate style condition*/
            {
                done = true;
                capacity = newCapacity;
                array = new Bucket[capacity];

                for(size_t i = 0 ; i < oldCapacity; i++)
                {
                    if(temp[i].state == BucketState::OCCUPIED)
                    {
                        size_t location = insert_internal(temp[i].entry);
                        if(location == static_cast<size_t>(-1))
                        {
                            newCapacity = ResizePolicy::increase(capacity);
                            done = false;
                            delete[] array;
                            break;
                        }
                    }
                }
            }

            delete[] temp;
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
            if(homeBucket.neighborhood.all()) return static_cast<size_t>(-1);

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
                if(!moved) return static_cast<size_t>(-1);
            }

            array[freePos].entry = entry;
            array[freePos].state = BucketState::OCCUPIED;
            array[home].neighborhood.set(distance, true);
            size++;
            return freePos;
        }


        size_t insert(const Entry& entry)
        {
            if constexpr (! std::is_same_v<ResizePolicy, NoResize>)
            {
                if(ResizePolicy::needsResize(size, capacity) == ResizeNeeds::INCREASE)
                {
                    reHash_intern(ResizePolicy::increase(capacity));
                }
            }

            size_t location = insert_internal(entry);

            if constexpr (! std::is_same_v<ResizePolicy, NoResize>)
            {
                while(location == static_cast<size_t>(-1))
                {
                    reHash_intern(ResizePolicy::increase(capacity));
                    location = insert_internal(entry);
                }
            }

            return location;
        }

    public:

        using key_type = Key;
        using value_type = Value;
        using entry_type = Entry;

        HopScotchTable(size_t capacity = 100)
        {
            if(NeighborhoodSize > capacity) throw std::runtime_error("capacity must be at least as big as neighborhood size");
            this->capacity = capacity;
            this->array = new Bucket[capacity];
            this->family = HashFamily{};
            this->hashFunction = family.constructFunction();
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
            return insert(entry);
        }

        template<typename V = Value>
        size_t insert(const Key& key, const V& value)  requires (!std::is_same_v<Value, void>)
        {
            Entry entry {key, value};
            return insert(entry);
        }

        std::optional<Value> find(const Key& key) const requires (!std::is_same_v<Value, void>)
        {
            size_t home = hashFunction(key) % capacity;
            auto mask = array[home].neighborhood;

            for (size_t offset = 0; offset < NeighborhoodSize; offset++)
            {
                if (!mask.test(offset)) continue;
            
                size_t current = (home + offset) % capacity;

                if( array[current].state == BucketState::OCCUPIED && array[current].entry.key == key)
                {
                    return array[current].entry.value;
                }
            }

            return std::nullopt;
        }

        bool contains(const Key& key) const
        {
            size_t home = hashFunction(key) % capacity;
            auto mask = array[home].neighborhood;

            for (size_t offset = 0; offset < NeighborhoodSize; offset++)
            {
                if (!mask.test(offset)) continue;
            
                size_t current = (home + offset) % capacity;

                if( array[current].state == BucketState::OCCUPIED && array[current].entry.key == key)
                {
                    return true;
                }
            }

            return false;
        }

        size_t remove(const Key& key)
        {
            if constexpr(! std::is_same_v<ResizePolicy, NoResize>)
            {
                if(ResizePolicy::needsResize(size, capacity) == ResizeNeeds::DECREASE)
                {
                    reHash_intern(ResizePolicy::decrease(capacity));
                }
            }

            size_t home = hashFunction(key) % capacity;
            auto mask = array[home].neighborhood;

            for (size_t offset = 0; offset < NeighborhoodSize; offset++)
            {
                if (!mask.test(offset)) continue;

                size_t current = (home + offset) % capacity;

                if( array[current].state == BucketState::OCCUPIED && array[current].entry.key == key)
                {
                    array[current].state = BucketState::EMPTY;
                    array[home].neighborhood.reset(offset);
                    size--;
                    return current;
                }
            }
            return static_cast<size_t>(-1);
        }       
};
