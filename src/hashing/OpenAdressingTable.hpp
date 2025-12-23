#pragma once

#include <absl/hash/hash.h>
#include <functional>
#include <stdexcept>
#include <optional>

#include "ProbingPolicies/ProbingPolicies.hpp"
#include "ResizePolicies/ResizePolicyConcept.hpp"
#include "ResizePolicies/NoResize.hpp"
#include "AnalysisResult.hpp"


template<   typename Key,
            typename Value,
            typename Hash = absl::Hash<Key>,
            typename ProbingPolicy = LinearProbing<1>,
            typename ResizePolicy = NoResize,
            bool Analyzable = false
            >
requires ProbingPolicyConcept<ProbingPolicy> 
class OpenAdressingTable
{
    private:
        enum EntryState {EMPTY, OCCUPIED, DELETED};
        
        struct EntryBase
        {
            Key key;
            Value value;
            EntryState state = EntryState::EMPTY;
        };

        struct EntryAnalyzable : EntryBase 
        {
            size_t probes = 0;
        };

        using Entry = typename std::conditional<Analyzable, EntryAnalyzable, EntryBase>::type;

        Entry* array;
        std::size_t size = 0;
        std::size_t capacity = 0;
        Hash hash;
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
                    insert(temp[i].key, temp[i].value);
                }
            }

            delete[] temp;
        }

    public:

        using key_type = Key;
        using value_type = Value;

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
                    if(array[location].key == key) return location;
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
            }
            
            return std::nullopt;
        }

        AnalysisResult getResult() const requires (Analyzable)
        {
            size_t totalKeys = 0;
            size_t totalProbes = 0;
            size_t totalCollissions = 0;
            size_t maxProbes = 0;

            return AnalysisResult
            {
            .totalKeys = size,
            .totalProbes = 0,
            .totalCollissions = 0,
            .maxProbes = 0
            };
        }
};