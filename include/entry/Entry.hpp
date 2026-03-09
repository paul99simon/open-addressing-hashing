#pragma once

#include <type_traits>
#include <concepts>

template<typename Key>
requires std::equality_comparable<Key>
struct EntryBase
{
    Key key;
};

template<typename Value>
struct EntryValueLayer
{
    Value value;
};

template<> struct EntryValueLayer<void> {};

template<typename Key, typename Value>
requires std::equality_comparable<Key>
struct Entry : EntryBase<Key>, EntryValueLayer<Value> {};