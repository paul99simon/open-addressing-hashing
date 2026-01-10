#pragma once

#include <cstddef>
#include <bitset>
#include <optional>
#include <algorithm>

#include "concepts/HashFamilyConcept.hpp"
#include "concepts/ResizePolicyConcept.hpp"

#include "hashing/StdHashFamily.hpp"
#include "probingPolicies/ProbingPolicies.hpp"
#include "resizePolicies/NoResize.hpp"

enum EntryState {EMPTY, OCCUPIED};

template<typename Key>
requires std::equality_comparable<Key>
struct EntryBase
{
    Key key;
};

template<typename Value>
struct EntryValueLayer
{
    Value value;
};

template<> struct EntryValueLayer<void> {};

template<typename Key, typename Value>
requires std::equality_comparable<Key>
struct Entry : EntryBase<Key>, EntryValueLayer<Value> {};

template<typename Key, typename Value, size_t NeighborhoodSize>
requires std::equality_comparable<Key>
struct Bucket
{
    Entry<Key, Value> entry;
    EntryState state = EntryState::EMPTY;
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

        void rehash(size_t newCapacity)
        {
            Bucket* temp = array;
            size_t oldCapacity = capacity;
            capacity = newCapacity;
            array = new Bucket[capacity];

            for(size_t i = 0 ; i < oldCapacity; i++)
            {
                if(temp[i].state == EntryState::OCCUPIED)
                {
                    if constexpr (std::is_void_v<Value>)
                    {
                        insert(temp[i].entry);
                    }
                    else
                    {
                        insert(temp[i].entry);
                    }
                }
            }

            delete[] temp;
        }

        size_t insert(const Entry& entry)
        {
            //If table is full resize or throw
            if constexpr (std::is_same_v<ResizePolicy, NoResize>)
            {
                if(size == capacity) throw std::runtime_error("HashFamily table is full");
            }
            else
            {
                if(ResizePolicy::needsResize(size, capacity) == ResizeNeeds::INCREASE)
                {
                    reHash(ResizePolicy::increase(size, capacity));
                }
            }

            size_t hashValue = hashFunction(entry.key);
            size_t home = hashFunction(entry.key) % capacity;

            //If entry is already contained in the table return its index.
            for (size_t offset = 0; offset < NeighborhoodSize; offset++)
            {
                if (!array[home].neighborhood.test(offset)) continue;
                size_t current = (home + offset) % capacity;
                if( array[current].state == EntryState::OCCUPIED && array[current].entry.key == entry.key) return current;
            }


            //if neighborhood of bucket is full resize or throw
            while(array[home].neighborhood.all())
            {
                if constexpr(std::is_same_v<ResizePolicy,  NoResize>)
                {
                    throw std::runtime_error("Bucket at index " + std::to_string(home) + " is full");
                }
                else
                {
                    rehash(ResizePolicy::increase(capacity));
                    home = linearProbe(hashValue, 0, capacity);
                }
            }

            size_t freePos = home;
            size_t i = 0;
            
            //compute first free spot and its distance after home bucket
            while(array[freePos].state != EntryState::EMPTY)
            {
                freePos = linearProbe(hashValue, i, capacity);
                i = i + 1;
            }

            size_t distance = (freePos + capacity - home) % capacity;

            //swap entries so that the empty spot moves closer to the original home bucket
            while(distance >= NeighborhoodSize)
            {
                bool moved = false;
                size_t searchHome = 0;
                size_t searchHomeDist = 0;
                size_t searchHomeFreeDist = 0;

                for (size_t i = NeighborhoodSize -1; i > 0; i--)
                {
                    size_t search = (freePos + capacity - i) % capacity;
                    
                    searchHome = hashFunction(array[search].entry.key) % capacity;
                    searchHomeDist = (search + capacity - searchHome) % capacity;
                    searchHomeFreeDist = (freePos + capacity - searchHome) % capacity;

                    if(searchHomeFreeDist < NeighborhoodSize)
                    {
                        array[searchHome].neighborhood.set(searchHomeDist, false);
                        array[searchHome].neighborhood.set(searchHomeFreeDist, true);
                        std::swap(array[freePos].entry, array[search].entry);

                        array[freePos].state = EntryState::OCCUPIED;
                        array[search].state = EntryState::EMPTY;

                        freePos = search;
                        distance = (freePos - home) % capacity;
                        moved = true;
                        break;
                    }
                }

                //No such sequence of swaps exists. Resize or throw.
                if(!moved)
                {
                    if constexpr (std::is_same_v<ResizePolicy, NoResize>)
                    {
                        throw std::runtime_error("search for correct sequence of swaps failed");
                    }
                    else
                    {
                        rehash(ResizePolicy::increase(capacity));
                        return insert(entry);
                    }
                }
            }

            array[freePos].entry = entry;
            array[freePos].state = EntryState::OCCUPIED;
            size = size + 1;
            array[home].neighborhood.set(distance, true);
            return freePos;
        }

    public:

        using key_type = Key;
        using value_type = Value;

        HopScotchTable(size_t capacity)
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

                if( array[current].state == EntryState::OCCUPIED && array[current].entry.key == key)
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

                if( array[current].state == EntryState::OCCUPIED && array[current].entry.key == key)
                {
                    return true;
                }
            }

            return false;
        }

        size_t remove(const Key& key)
        {
            size_t home = hashFunction(key) % capacity;
            auto mask = array[home].neighborhood;

            for (size_t offset = 0; offset < NeighborhoodSize; offset++)
            {
                if (!mask.test(offset)) continue;

                size_t current = (home + offset) % capacity;

                if( array[current].state == EntryState::OCCUPIED && array[current].entry.key == key)
                {
                    array[current].state = EntryState::EMPTY;
                    array[home].neighborhood.reset(offset);
                    size--;

                    if constexpr(std::is_same_v<ResizePolicy, NoResize>)
                    {
                        if(ResizePolicy::needsResize(size, capacity) == ResizeNeeds::DECREASE)
                        {
                            rehash(ResizePolicy::decrease(capacity));
                        }
                    }

                    return current;
                }
            }

            return static_cast<size_t>(-1);
        }       
};
