#pragma once

#include <cstddef>
#include <type_traits>
#include <cmath>
#include <limits>

namespace oah::core
{
    static constexpr size_t npos = static_cast<size_t>(-1);
    static constexpr double NaN = std::numeric_limits<double>::quiet_NaN();

    enum BucketState {EMPTY, OCCUPIED, DELETED};

    struct EMPTY{};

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
    struct EntryType : EntryBase<Key>, EntryValueLayer<Value> {};
}