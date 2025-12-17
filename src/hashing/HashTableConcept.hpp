#pragma once

#include <concepts>
#include <cstddef>

template <typename T, typename Key, typename Value>
concept HashTableConcept = requires(T t, Key k, Value v)
{
    { t.insert(k, v) } -> std::same_as<std::size_t>;
    { t.contains(k) } -> std::same_as<bool>;
    { t.remove(k) } -> std::same_as<std::size_t>;
    { t.find(k) } -> std::same_as<Value*>;
    { t.getSize() } -> std::same_as<std::size_t>;
    { t.getCapacity() } -> std::same_as<std::size_t>;
};