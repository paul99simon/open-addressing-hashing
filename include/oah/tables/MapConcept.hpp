#pragma once

#include <concepts>
#include <cstddef>
#include <optional>

namespace oah::tables
{
    template <typename T>
    concept MapConcept = requires(T t, T::key_type k, T::value_type v)
    {
        typename T::key_type;
        typename T::value_type;
        typename T::entry_type;
        { t.insert(k, v) } -> std::same_as<std::size_t>;
        { t.contains(k) } -> std::same_as<bool>;
        { t.remove(k) } -> std::same_as<std::size_t>;
        { t.find(k) } -> std::same_as<std::optional<typename T::value_type>>;
        { t.getSize() } -> std::same_as<std::size_t>;
        { t.getCapacity() } -> std::same_as<std::size_t>;
    };
}