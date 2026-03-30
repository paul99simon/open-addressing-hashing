#pragma once

#include <concepts>
#include <cstddef>
#include <optional>

namespace oah::tables
{
    template <typename T>
    concept is_set = requires(T t, T::key_type k)
    {
        typename T::key_type;
        typename T::entry_type;
        { t.insert(k) } -> std::same_as<std::size_t>;
        { t.contains(k) } -> std::same_as<bool>;
        { t.remove(k) } -> std::same_as<std::size_t>;
        { t.size() } -> std::same_as<std::size_t>;
        { t.capacity() } -> std::same_as<std::size_t>;
    };
}