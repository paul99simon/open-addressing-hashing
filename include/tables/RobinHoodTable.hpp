#pragma once

#include <cstddef>
#include <optional>

#include "concepts/HashFamilyConcept.hpp"
#include "concepts/ProbingPolicyConcept.hpp"
#include "concepts/ResizePolicyConcept.hpp"

#include "entry/Entry.hpp"
#include "hashing/StdHashFamily.hpp"
#include "probingPolicies/ProbingPolicies.hpp"
#include "resizePolicies/NoResize.hpp"

enum BucketState {EMPTY, OCCUPIED, DELETED};

template<typename Key, typename Value>
struct Bucket
{
    Entry<Key, Value> entry;
    size_t probeCount = 0;
    BucketState state = BucketState::EMPTY;
};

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
        using Bucket = ::Bucket<Key, Value>;
        using HashFunction = HashFamily::hash_type;

        Bucket* array;
        HashFamily family;
        HashFunction hashFunction;
        ProbingPolicy probe;

        size_t capacity = 0;
        size_t size = 0;

        void reHash(size_t newCapacity)
        {
            Bucket* temp = array;
            size_t oldCapacity = capacity;
            capacity = newCapacity;
            array = new Bucket[capacity];

            for(size_t i = 0 ; i < oldCapacity;i ++)
            {
                if(temp[i].state == BucketState::OCCUPIED)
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
                if(size == capacity) throw std::runtime_error("HashFamily table is full");
            }
            else
            {
                if(ResizePolicy::needsResize(size, capacity) == ResizeNeeds::INCREASE)
                {
                    reHash(ResizePolicy::increase(capacity));
                }
            }
            
            Entry movingEntry = entry;
            size_t hash = hashFunction(movingEntry.key);

            size_t location = 0;
            size_t i = 0;


            while(i < capacity)
            {
                location = probe(hash, i, capacity);
                Bucket& currentBucket = array[location];
                
                if(currentBucket.state == OCCUPIED)
                {
                    if(currentBucket.entry.key == movingEntry.key) return location;
                    if(currentBucket.probeCount < i)
                    {   
                        std::swap(currentBucket.probeCount, i);
                        std::swap(currentBucket.entry, movingEntry);
                        hash = hashFunction(movingEntry.key);
                    }
                    i++;
                }
                else
                {
                    currentBucket.entry = movingEntry;
                    currentBucket.state = BucketState::OCCUPIED;
                    currentBucket.probeCount = i;
                    size++;
                    return location;
                }
            }
            throw std::runtime_error("Probing failed to find empty slot");
        }

    public:

        using key_type = Key;
        using value_type = Value;
        using entry_type = Entry;

        ~RobinHoodTable()
        {
            delete[] array;
        }
    
        RobinHoodTable(size_t capacity)
        {
            this->capacity = capacity;
            this->array = new Bucket[capacity];
            this->family = HashFamily{};
            this->hashFunction = family.constructFunction();
        }

        size_t getSize() const  {return size;}

        size_t getCapacity() const {return capacity;}

        size_t insert(const Key& key) requires (std::is_same_v<Value, void>)
        {
            Entry entry {key};
            return insert(entry);
        }

        template<typename V = Value>
        size_t insert(const Key& key, const V& value) requires (!std::is_same_v<Value, void>)
        {
           Entry entry {key, value};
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
                
                BucketState state = array[location].state;

                if(state == BucketState::DELETED) continue;
                if(state == BucketState::EMPTY) break;
                
                if(array[location].entry.key == key)
                {
                    array[location].state = BucketState::DELETED;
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
                
                BucketState state = array[location].state;
                if(state == BucketState::DELETED) continue;
                if(state == BucketState::EMPTY) break;
                
                if(array[location].entry.key == key)
                {
                    return array[location].entry.value;
                }
                if(array[location].probeCount  < i)
                {
                    return std::nullopt;
                }
            }
            
            return std::nullopt;
        }
};