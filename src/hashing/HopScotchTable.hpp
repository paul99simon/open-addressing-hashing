#pragma once

#include <cstddef>
#include <bitset>
#include <optional>
#include <algorithm>

#include "Concepts/HashFunctionConcept.hpp"
#include "Concepts/ResizePolicyConcept.hpp"

#include "ProbingPolicies/ProbingPolicies.hpp"
#include "ResizePolicies/NoResize.hpp"

enum EntryState {EMPTY, OCCUPIED};

template<typename Key, size_t NeighborhoodSize>
requires std::equality_comparable<Key>
struct EntryBase
{
    Key key;
    EntryState state = EntryState::EMPTY;
    std::bitset<NeighborhoodSize> neighborhood;
};

template<typename Value>
struct EntryValueLayer
{
    Value value;
};

template<> struct EntryValueLayer<void> {};

template<typename Key, typename Value, size_t NeighborhoodSize>
requires std::equality_comparable<Key>
struct Entry : EntryBase<Key, NeighborhoodSize>, EntryValueLayer<Value> {};

template<
    typename Key,
    typename Value = void,
    size_t NeighborhoodSize = 32,
    typename Hash = std::hash<Key>,
    typename ResizePolicy = NoResize>
requires
    std::equality_comparable<Key> &&
    HashFunctionConcept<Hash, Key> &&
    ResizePolicyConcept<ResizePolicy>
class HopScotchTable
{
    private:

        using Entry = ::Entry<Key, Value, NeighborhoodSize>;
        using LinearProbe = LinearProbing<1>;

        Entry* array;
        size_t capacity = 0;
        size_t size  = 0;
        Hash hash;
        LinearProbe linearProbe;

        void rehash(size_t newCapacity)
        {
            Entry* temp = array;
            size_t oldCapacity = capacity;
            capacity = newCapacity;
            array = new Entry[capacity];

            for(size_t i = 0 ; i < oldCapacity; i++)
            {
                if(temp[i].state == EntryState::OCCUPIED)
                {
                    if constexpr (std::is_void_v<Value>)
                    {
                        insert(temp[i].key);
                    }
                    else
                    {
                        insert(temp[i].key, temp[i].value);
                    }
                }
            }

            delete[] temp;
        }

        size_t insert(const Entry& entry)
        {
            if constexpr (std::is_same_v<ResizePolicy, NoResize>)
            {
                if(size == capacity) throw std::runtime_error("Hash table is full");
            }
            else
            {
                if(ResizePolicy::needsResize(size, capacity) == ResizeNeeds::INCREASE)
                {
                    reHash(ResizePolicy::increase(size, capacity));
                }
            }

            size_t hashValue = hash(entry.key);
            size_t home = hash(entry.key) % capacity;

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
            
            while(array[freePos].state != EntryState::EMPTY)
            {
                freePos = linearProbe(hashValue, i, capacity);
                i = i + 1;
            }

            size_t distance = (freePos + capacity - home) % capacity;

            while(distance >= NeighborhoodSize)
            {
                bool moved = false;
                size_t searchHome = 0;
                size_t searchHomeDist = 0;
                size_t searchHomeFreeDist = 0;

                for (size_t i = NeighborhoodSize -1; i > 0; i--)
                {
                    size_t search = (freePos + capacity - i) % capacity;
                    
                    searchHome = hash(array[search].key) % capacity;
                    searchHomeDist = (search + capacity - searchHome) % capacity;
                    searchHomeFreeDist = (freePos + capacity - searchHome) % capacity;

                    if(searchHomeFreeDist < NeighborhoodSize)
                    {
                        array[searchHome].neighborhood.set(searchHomeDist, false);
                        array[searchHome].neighborhood.set(searchHomeFreeDist, true);
                        std::swap(array[freePos].key, array[search].key);
                        std::swap(array[freePos].state, array[search].state);
                        if constexpr (!std::is_same_v<Value, void>)
                        {
                            std::swap(array[freePos].value, array[search].value);
                        }
                        freePos = search;
                        distance = (freePos - home) % capacity;
                        moved = true;
                        break;
                    }
                }
                //Search was unsucessfull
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

            array[freePos].key = entry.key;
            array[freePos].state = EntryState::OCCUPIED;
            if constexpr (!std::is_same_v<Value, void>)
            {
                array[freePos].value = entry.value;
            }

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
            this->array = new Entry[capacity];
        }

        ~HopScotchTable()
        {
            delete[] array;
        }

        size_t getSize() const {return size;}
        size_t getCapacity() const {return capacity;}

        size_t insert(const Key& key) requires (std::is_same_v<Value, void>)
        {
            Entry entry {key, EntryState::OCCUPIED};
            return insert(entry);
        }

        template<typename V = Value>
        size_t insert(const Key& key, const V& value)  requires (!std::is_same_v<Value, void>)
        {
            Entry entry;
            entry.key = key;
            entry.state = EntryState::OCCUPIED;
            entry.value = value;
            return insert(entry);
        }

        std::optional<Value> find(const Key& key) const requires (!std::is_same_v<Value, void>)
        {
            return std::nullopt;
        }

        bool contains(const Key& key) const
        {
            size_t home = hash(key) % capacity;
            auto mask = array[home].neighborhood;
            size_t offset = 0;

            for (size_t offset = 0; offset < NeighborhoodSize; offset++)
            {
                if (!mask.test(offset)) continue;
            
                mask.reset(offset);

                size_t current = (home + offset) % capacity;

                if( array[current].state == EntryState::OCCUPIED && array[current].key == key)
                {
                    return true;
                }
            }

            return false;
        }

        size_t remove(const Key& key)
        {
            return static_cast<size_t>(-1);
        }       
};
