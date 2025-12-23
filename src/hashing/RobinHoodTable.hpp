#pragma once

#include <cstddef>
#include <optional>

#include "ResizePolicies/ResizePolicyConcept.hpp"
#include "ResizePolicies/NoResize.hpp"
#include "ProbingPolicies/ProbingPolicies.hpp"

template<typename Key, typename Value, typename Hash = std::hash<Key>, typename ProbingPolicy = LinearProbing<1>, typename ResizePolicy = NoResize>
requires ResizePolicyConcept<ResizePolicy>
class RobinHoodTable
{
    private:

        enum EntryState {EMPTY, OCCUPIED, DELETED};

        struct Entry
        {
            Key key;
            Value value;
            size_t probeCount = 0;
            EntryState state = EntryState::EMPTY;
        };

        Hash hash;
        ProbingPolicy probe;

        Entry* array;
        size_t capacity = 0;
        size_t size = 0;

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
                    insert(temp[i].key, temp[i].value);
                }
            }

            delete[] temp;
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
        }

        size_t getSize() const  {return size;}

        size_t getCapacity() const {return capacity;}

        size_t insert(const Key& key, const Value& value) 
        {
            if constexpr (std::is_same_v<ResizePolicy, NoResize>)
            {
                if(size == capacity) throw std::runtime_error("Hash table is full");
            }
            else
            {
                if(ResizePolicy::needsResize(size, capacity))
                {
                    reHash(ResizePolicy::newCapacity(size, capacity));
                }
            }
            
            size_t location = 0;
            Entry entry {key, value, 0, EntryState::OCCUPIED};
            
            int i = 0;
            while(i < capacity)
            {
                location = probe(hash(entry.key), i, capacity);
                Entry current = array[location];
                
                if(current.state == OCCUPIED)
                {
                    if(current.key == key) return location;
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

        bool contains(const Key& key) const
        {
            size_t location = 0;
            
            for(int i = 0 ; i < capacity ; i++)
            {
                location = probe(hash(key), i, capacity);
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
                location = probe(hash(key), i, capacity);
                
                EntryState state = array[location].state;

                if(state == EntryState::DELETED) continue;
                if(state == EntryState::EMPTY) break;
                
                if(array[location].key == key)
                {
                    array[location].state = EntryState::DELETED;
                    size--;

                    if constexpr(!std::is_same_v<ResizePolicy, NoResize>)
                    {
                        if(ResizePolicy::needsResize(size, capacity))
                        {
                            reHash(ResizePolicy::newCapacity(capacity));
                        }
                    }
                    return location;
                }                
            }

            return static_cast<size_t>(-1);
        }

        std::optional<Value> find(const Key& key) const
        {
            size_t location = 0;
            for(int i = 0 ; i < capacity ; i++)
            {
                location = probe(hash(key), i, capacity);
                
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