#pragma once

#include <functional>
#include <stdexcept>

#include "ProbingPolicies.hpp"
#include "../ResizePolicies/ResizePolicyConcept.hpp"
#include "../ResizePolicies/NoResize.hpp"


template<   typename Key,
            typename Value,
            typename Hash = std::hash<Key>,
            typename ProbingPolicy = LinearProbing<1>,
            typename ResizePolicy = NoResize
            >
requires ProbingPolicyConcept<ProbingPolicy> 
class OpenAdressingTable
{
    private:
        enum EntryState {EMPTY, OCCUPIED, DELETED};
        
        struct Entry{Key key; Value value; EntryState state = EntryState::EMPTY;};

        Entry* array;
        std::size_t size = 0;
        std::size_t capacity = 0;
        Hash hash;
        ProbingPolicy probe;


        void reHash(size_t newCapacity)
        {
            Entry* newArray = new Entry[newCapacity];
            
            for(size_t j = 0; j < capacity ; j++)
            {
                EntryState state = array[j].state;

                if(state != EntryState::OCCUPIED) continue;
                
                Key key = array[j].key;
                Value value = array[j].value;
                
                size_t location = 0;

                for(size_t i = 0 ; i < newCapacity; i++)
                {
                    location = probe(hash(key), i, capacity);
                    EntryState state = newArray[location].state;
                    if(state == OCCUPIED) continue;
                    newArray[location] = Entry{key, value, EntryState::OCCUPIED};
                    break;
                }
            }

            capacity = newCapacity;
            delete[] array;
            array = newArray;
        }

    public:

        OpenAdressingTable(std::size_t capacity)
        {
            this->capacity = capacity;
            this->size = 0;
            this->array = new Entry[capacity];
        }

        ~OpenAdressingTable()
        {
            delete[] array;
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
            Entry entry {key, value, EntryState::OCCUPIED};
            
            int i = 0;
            while(i < capacity)
            {
                location = probe(hash(key), i, capacity);
                EntryState state = array[location].state;
                
                if(state == OCCUPIED)
                {
                    i++;
                    continue;
                }
                else
                {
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

        Value* find(const Key& key) const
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
                    return &array[location].value;
                }
            }
            
            return nullptr;
        }
};