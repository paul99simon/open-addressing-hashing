#pragma once

#include <concepts>
#include <cstddef>
#include <optional>

template <typename T>
concept HashTableConcept = requires(T t, typename T::key_type k)
{
    { t.insert(k) } -> std::same_as<std::size_t>;
    { t.contains(k) } -> std::same_as<bool>;
    { t.remove(k) } -> std::same_as<std::size_t>;
    { t.getSize() } -> std::same_as<std::size_t>;
    { t.getCapacity() } -> std::same_as<std::size_t>;
};