#pragma once

#include <functional>
#include <stdexcept>

#include "ResizePolicies/ResizePolicyConcept.hpp"
#include "ResizePolicies/NoResize.hpp"

template<typename Key, typename Value, typename Policy = NoResize>
requires ResizePolicyConcept<Policy>
class LinearProbingHashTable
{
    private:
        enum EntryState {EMPTY, OCCUPIED, DELETED};
        struct Entry{Key key; Value value; EntryState state = EntryState::EMPTY;};

        Entry* array;
        std::size_t m = 0;
        std::size_t n = 0;
        std::function<std::size_t(const Key&)> HashFn;

        size_t H_i(const Key& key, int i) const
        {
            return (HashFn(key) + i) % n;
        }

        void reHash(size_t newCapacity)
        {
            Entry* newArray = new Entry[newCapacity];
            
            for(size_t j = 0; j < n ; j++)
            {
                EntryState state = array[j].state;

                if(state != EntryState::OCCUPIED) continue;
                
                Key key = array[j].key;
                Value value = array[j].value;
                
                size_t location = 0;

                for(size_t i = 0 ; i < newCapacity; i++)
                {
                    location = (HashFn(key) + i) % newCapacity;
                    EntryState state = newArray[location].state;
                    if(state == OCCUPIED) continue;
                    newArray[location] = Entry{key, value, EntryState::OCCUPIED};
                    break;
                }
            }

            n = newCapacity;
            delete[] array;
            array = newArray;
        }

    public:

        LinearProbingHashTable(std::size_t capacity)
        {
            n = capacity;
            m = 0;
            array = new Entry[n];
            HashFn = std::hash<Key>();
        }

        ~LinearProbingHashTable()
        {
            delete[] array;
        }

        size_t size() const  {return m;}

        size_t capacity() const {return n;}

        size_t insert(const Key& key, const Value& value) 
        {
            if constexpr (std::is_same_v<Policy, NoResize>)
            {
                if(m == n) throw std::runtime_error("Hash table is full");
            }
            else
            {
                if(Policy::needsResize(m, n))
                {
                    reHash(Policy::newCapacity(m, n));
                }
            }
            
            size_t location = 0;
            Entry entry {key, value, EntryState::OCCUPIED};
            
            for(int i = 0 ; i < n; i++)
            {
                location = H_i(key, i);
                EntryState state = array[location].state;
                if(state == OCCUPIED) continue;
                array[location] = entry;
                break;
            }
            m++;
            return location;
        }

        bool contains(const Key& key) const
        {
            size_t location = 0;
            
            for(int i = 0 ; i < n ; i++)
            {
                location = H_i(key, i);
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
            
            for(int i = 0 ; i < n ; i++)
            {
                location = H_i(key, i);
                
                EntryState state = array[location].state;

                if(state == EntryState::DELETED) continue;
                if(state == EntryState::EMPTY) break;
                
                if(array[location].key == key)
                {
                    array[location].state = EntryState::DELETED;
                    m--;

                    if constexpr(!std::is_same_v<Policy, NoResize>)
                    {
                        if(Policy::needsResize(n, m))
                        {
                            reHash(Policy::newCapacity(n));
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
            for(int i = 0 ; i < n ; i++)
            {
                location = H_i(key, i);
                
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