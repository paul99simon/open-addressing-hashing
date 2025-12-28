#pragma once

#include <cstddef>
#include <bitset>
#include <optional>

#include "Concepts/HashFunctionConcept.hpp"
#include "Concepts/ResizePolicyConcept.hpp"

#include "ProbingPolicies/ProbingPolicies.hpp"
#include "ResizePolicies/NoResize.hpp"

template<typename Key, size_t NeighborhoodSize = 32>
requires std::equality_comparable<Key>
struct EntryBase
{
    Key key;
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
struct Entry : EntryBase<Key>, EntryValueLayer<Value> {};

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
        using Probe = LinearProbing<1>;

        Entry* array;
        size_t capacity = 0;
        size_t size  = 0;
        Hash hash;
        Probe probe;

        size_t insert(const Entry& entry)
        {
            return 0;
        }

    public:

        using key_type = Key;
        using value_type = Value;

        HopScotchTable(size_t capacity)
        {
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
            return std::nullopt;
        }

        bool contains(const Key& key) const
        {
            return false;
        }

        size_t remove(const Key& key)
        {
            return static_cast<size_t>(-1);
        }       
};
