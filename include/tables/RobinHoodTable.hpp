#pragma once

#include <cstddef>
#include <optional>

#include "concepts/HashFamilyConcept.hpp"
#include "concepts/ProbingPolicyConcept.hpp"
#include "concepts/ResizePolicyConcept.hpp"

#include "hashing/StdHashFamily.hpp"
#include "probingPolicies/ProbingPolicies.hpp"
#include "resizePolicies/NoResize.hpp"

enum EntryState {EMPTY, OCCUPIED, DELETED};

template<typename Key>
struct EntryBase
{
    Key key;
    EntryState state = EntryState::EMPTY;
    size_t probeCount = 0;
};

template<typename Value>
struct EntryValueLayer
{
    Value value;
};

template<> struct EntryValueLayer<void>{};

template<typename Key, typename Value>
struct Entry : EntryBase<Key>, EntryValueLayer<Value> {};

template<
    typename Key,
    typename Value,
    typename HashFamily = StdHashFamily<Key>,
    typename ProbingPolicy = LinearProbing<1>,
    typename ResizePolicy = NoResize>
requires
    std::equality_comparable<Key> &&
    HashFamilyConcept<HashFamily, Key> &&
    ProbingPolicyConcept<ProbingPolicy> &&
    ResizePolicyConcept<ResizePolicy>
class RobinHoodTable
{
    private:

        using Entry = ::Entry<Key, Value>;
        using HashFunction = HashFamily::hash_type;

        Entry* array;
        size_t capacity = 0;
        size_t size = 0;

        HashFamily family;
        HashFunction hashFunction;
        ProbingPolicy probe;

        void reHash(size_t newCapacity)
        {
            Entry* temp = array;
            size_t oldCapacity = capacity;
            capacity = newCapacity;
            array = new Entry[capacity];

            for(size_t i = 0 ; i < oldCapacity;i ++)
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

        size_t insert(Entry entry)
        {
            if constexpr (std::is_same_v<ResizePolicy, NoResize>)
            {
                if(size == capacity) throw std::runtime_error("HashFamily table is full");
            }
            else
            {
                if(ResizePolicy::needsResize(size, capacity) == ResizeNeeds::INCREASE)
                {
                    reHash(ResizePolicy::increase(capacity));
                }
            }
            
            size_t location = 0;
            
            int i = 0;
            while(i < capacity)
            {
                location = probe(hashFunction(entry.key), i, capacity);
                Entry current = array[location];
                
                if(current.state == OCCUPIED)
                {
                    if(current.key == entry.key) return location;
                    if(current.probeCount < i)
                    {   
                        entry.probeCount = i;
                        array[location] = entry;
                        entry = current;
                        i = entry.probeCount + 1;
                    }
                    else
                    {
                        i++;
                        continue;
                    }
                }
                else
                {
                    entry.probeCount = i;
                    array[location] = entry;
                    break;
                }
            }
            if(i == capacity) throw std::runtime_error("Probing failed to find empty slot");
            size++;
            return location;
        }

    public:

        using key_type = Key;
        using value_type = Value;

        ~RobinHoodTable()
        {
            delete[] array;
        }
    
        RobinHoodTable(size_t capacity)
        {
            this->capacity = capacity;
            this->array = new Entry[capacity];
            this->family = HashFamily{};
            this->hashFunction = family.constructFunction();
        }

        size_t getSize() const  {return size;}

        size_t getCapacity() const {return capacity;}

        size_t insert(const Key& key) requires (std::is_same_v<Value, void>)
        {
            Entry entry {key, EntryState::OCCUPIED};
            return insert(entry);
        }

        template<typename V = Value>
        size_t insert(const Key& key, const V& value) requires (!std::is_same_v<Value, void>)
        {
           Entry entry {key, EntryState::OCCUPIED, 0, value};
           return insert(entry); 
        }

        bool contains(const Key& key) const
        {
            size_t location = 0;
            
            for(int i = 0 ; i < capacity ; i++)
            {
                location = probe(hashFunction(key), i, capacity);
                EntryState state = array[location].state;
                if(state == EntryState::DELETED) continue; 
                if(state == EntryState::EMPTY) break;
                if(array[location].key == key) return true;
                if(array[location].probeCount < i) break;
            }
            
            return false;
        }

        size_t remove(const Key& key)
        {
            size_t location;
            
            for(int i = 0 ; i < capacity ; i++)
            {
                location = probe(hashFunction(key), i, capacity);
                
                EntryState state = array[location].state;

                if(state == EntryState::DELETED) continue;
                if(state == EntryState::EMPTY) break;
                
                if(array[location].key == key)
                {
                    array[location].state = EntryState::DELETED;
                    size--;

                    if constexpr(!std::is_same_v<ResizePolicy, NoResize>)
                    {
                        if(ResizePolicy::needsResize(size, capacity) == ResizeNeeds::DECREASE)
                        {
                            reHash(ResizePolicy::decrease(capacity));
                        }
                    }
                    return location;
                }                
            }

            return static_cast<size_t>(-1);
        }

        std::optional<Value> find(const Key& key) const requires (!std::is_same_v<Value, void>)
        {
            size_t location = 0;
            for(int i = 0 ; i < capacity ; i++)
            {
                location = probe(hashFunction(key), i, capacity);
                
                EntryState state = array[location].state;
                if(state == EntryState::DELETED) continue;
                if(state == EntryState::EMPTY) break;
                
                if(array[location].key == key)
                {
                    return array[location].value;
                }
                if(array[location].probeCount  < i)
                {
                    return std::nullopt;
                }
            }
            
            return std::nullopt;
        }
};