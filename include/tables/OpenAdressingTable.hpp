#pragma once

#include <functional>
#include <stdexcept>
#include <optional>


#include "concepts/HashFamilyConcept.hpp"
#include "concepts/ProbingPolicyConcept.hpp"
#include "concepts/ResizePolicyConcept.hpp"

#include "tables/hashing/StdHashFamily.hpp"
#include "probingPolicies/ProbingPolicies.hpp"
#include "resizePolicies/NoResize.hpp"
#include "benchmark/analyzer/AnalysisResult.hpp"

enum EntryState {EMPTY, OCCUPIED, DELETED};
    
template<typename Key>
requires std::equality_comparable<Key>
struct EntryBase
{
    Key key;
    EntryState state = EntryState::EMPTY;
};

template<typename Value>
struct EntryValueLayer
{
    Value value;
};

template<> struct EntryValueLayer<void> {};

template<bool Analyzable>
struct EntryAnalyzableLayer 
{
    size_t probes = 0;
};

template<> struct EntryAnalyzableLayer<false> {};

template<typename Key, typename Value, bool Analyzable>
requires std::equality_comparable<Key>
struct Entry : EntryBase<Key>, EntryValueLayer<Value>, EntryAnalyzableLayer<Analyzable>{};

template<
    typename Key,
    typename Value = void,
    typename HashFamily = StdHashFamily<Key>,
    typename ProbingPolicy = LinearProbing<1>,
    typename ResizePolicy = NoResize,
    bool Analyzable = false>
requires
    std::equality_comparable<Key> && 
    HashFamilyConcept<HashFamily, Key> &&        
    ProbingPolicyConcept<ProbingPolicy> &&
    ResizePolicyConcept<ResizePolicy>
class OpenAdressingTable
{
    private:

        using Entry = ::Entry<Key, Value, Analyzable>;
        using HashFunction = HashFamily::hash_type;

        Entry* array;
        std::size_t size = 0;
        std::size_t capacity = 0;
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
                EntryState state = array[location].state;
                
                if(state == OCCUPIED)
                {
                    if(array[location].key == entry.key) return location;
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

    public:

        using key_type = Key;
        using value_type = Value;

        OpenAdressingTable(std::size_t capacity)
        {
            this->capacity = capacity;
            this->size = 0;
            this->array = new Entry[capacity];
            this->family = HashFamily{};
            this->hashFunction = family.constructFunction();
        }

        ~OpenAdressingTable()
        {
            delete[] array;
        }

        size_t getSize() const  {return size;}

        size_t getCapacity() const {return capacity;}

        template<typename V = Value>
        size_t insert(const Key& key, const V& value)  requires (!std::is_same_v<Value, void>)
        {
            Entry entry {key, EntryState::OCCUPIED, value};
            return insert(entry);
        }

        size_t insert(const Key& key) requires std::is_same_v<Value, void>
        {
            Entry entry {key, EntryState::OCCUPIED};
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