#pragma once

#include <functional>
#include <stdexcept>
#include <optional>


#include "concepts/HashFamilyConcept.hpp"
#include "concepts/ProbingPolicyConcept.hpp"
#include "concepts/ResizePolicyConcept.hpp"

#include "entry/Entry.hpp"
#include "tables/hashing/StdHashFamily.hpp"
#include "probingPolicies/ProbingPolicies.hpp"
#include "resizePolicies/NoResize.hpp"
#include "benchmark/analyzer/AnalysisResult.hpp"

enum BucketState {EMPTY, OCCUPIED, DELETED};
    
template<typename Key, typename Value>
struct Bucket
{
    Entry<Key, Value> entry;
    BucketState state = BucketState::EMPTY;
};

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

        using Entry = ::Entry<Key, Value>;
        using Bucket = ::Bucket<Key, Value>;
        using HashFunction = HashFamily::hash_type;

        Bucket* array;
        std::size_t size = 0;
        std::size_t capacity = 0;
        HashFamily family;
        HashFunction hashFunction;
        ProbingPolicy probe;

        void reHash_intern(size_t newCapacity) requires (! std::is_same_v<ResizePolicy, NoResize>)
        {
            Bucket* temp = array;
            size_t oldCapacity = capacity;
            bool done = false;

            while(!done)
            {
                done = true;
                capacity = newCapacity;
                array = new Bucket[capacity];

                for(size_t i = 0 ; i < oldCapacity;i ++)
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
            size_t location = 0;
            size_t i = 0;

            while(i < capacity)
            {
                location = probe(hash, i, capacity);
                Bucket& currentBucket = array[location];
                
                if(currentBucket.state == OCCUPIED)
                {
                    if(currentBucket.entry.key == entry.key)
                    {
                        currentBucket.entry = entry;
                        return location;
                    }
                }
                else
                {
                    currentBucket.entry = entry;
                    currentBucket.state = BucketState::OCCUPIED;
                    size++;
                    return location;
                }
                i++;
            }
            return static_cast<size_t>(-1);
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
            return insert_internal(entry);
        }

    public:

        using key_type = Key;
        using value_type = Value;
        using entry_type = Entry;

        OpenAdressingTable(std::size_t capacity = 101)
        {
            this->capacity = capacity;
            this->size = 0;
            this->array = new Bucket[capacity];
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
            Entry entry {key, value};
            return insert(entry);
        }

        size_t insert(const Key& key) requires std::is_same_v<Value, void>
        {
            Entry entry {key};
            return insert(entry);   
        }
        
        bool contains(const Key& key) const
        {
            size_t location = 0;
            
            for(int i = 0 ; i < capacity ; i++)
            {
                location = probe(hashFunction(key), i, capacity);
                BucketState state = array[location].state;
                if(state == BucketState::DELETED) continue; 
                if(state == BucketState::EMPTY) break;
                if(array[location].entry.key == key) return true;
            }
            return false;
        }

        size_t remove(const Key& key)
        {
            if constexpr(!std::is_same_v<ResizePolicy, NoResize>)
            {
                if(ResizePolicy::needsResize(size, capacity) == ResizeNeeds::DECREASE)
                {
                    reHash_intern(ResizePolicy::decrease(capacity));
                }
            }

            size_t location;
            
            for(int i = 0 ; i < capacity ; i++)
            {
                location = probe(hashFunction(key), i, capacity);
                
                BucketState state = array[location].state;

                if(state == BucketState::DELETED) continue;
                if(state == BucketState::EMPTY) break;
                
                if(array[location].entry.key == key)
                {
                    array[location].state = BucketState::DELETED;
                    size--;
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
                
                BucketState state = array[location].state;
                if(state == BucketState::DELETED) continue;
                if(state == BucketState::EMPTY) break;
                
                if(array[location].entry.key == key)
                {
                    return array[location].entry.value;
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