#pragma once

#include <cstddef>
#include <type_traits>
#include <cmath>
#include <cstring>
#include <limits>
#include <optional>
#include <algorithm>
#include <memory>
#include <vector>

namespace oah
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

    template <typename T>
    concept is_map = requires(T t, T::key_type k, T::value_type v)
    {
        typename T::key_type;
        typename T::value_type;
        typename T::entry_type;
        { t.insert(k, v) } -> std::same_as<std::size_t>;
        { t.contains(k) } -> std::same_as<bool>;
        { t.remove(k) } -> std::same_as<std::size_t>;
        { t.find(k) } -> std::same_as<std::optional<typename T::value_type>>;
        { t.size() } -> std::same_as<std::size_t>;
        { t.capacity() } -> std::same_as<std::size_t>;
    };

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

    template<typename Key>
    class IHashFunction
    {
        public:
            virtual ~IHashFunction() = default;
            virtual std::unique_ptr<IHashFunction<Key>> clone() const = 0;
            virtual std::size_t operator()(const Key& key) const noexcept = 0;
            virtual std::string to_string() const = 0;
    };

    template<typename Key>
    class IHashFamily
    {
        public:
            virtual ~IHashFamily() = default;
            virtual std::unique_ptr<IHashFamily<Key>> clone() const = 0;
            virtual std::unique_ptr<IHashFamily<Key>> create() const = 0;
            virtual std::vector<std::unique_ptr<IHashFunction<Key>>> constructFunctions(std::size_t numberOfFunctions) const = 0;
    };

    template <typename T>
    concept is_probing_strategy = requires(T a, size_t h, size_t i, size_t n)
    {
        { a(h, i, n) } -> std::convertible_to<size_t>;
    };

    template<typename AccessType>
    concept is_rehash_access = requires (
        AccessType& access,
        typename AccessType::entry_type& entry,
        typename AccessType::bucket_type* array,
        size_t capacity
    )
    {
        typename AccessType::resize_strategy;
        typename AccessType::entry_type;
        typename AccessType::bucket_type;
        typename AccessType::bucketState;

        {access.insert(entry)} -> std::same_as<size_t>;
        {access.capacity()} -> std::same_as<size_t>;
        {access.getArray()} -> std::same_as<typename AccessType::bucket_type*>;
        {access.replaceArray(array, capacity)} -> std::same_as<void>;
    };

    template<typename Strategy, typename AccessType>
    concept is_rehash_strategy =
        is_rehash_access<AccessType> &&
        requires (
            Strategy& strategy,
            AccessType& access,
            size_t newCapacity
        )
    {
        {Strategy:: template rehash(access, newCapacity)} -> std::same_as<void>;
    };

    enum ResizeNeeds{INCREASE, DECREASE, NO_NEED};

    template<typename ResizeStrategy>
    concept is_resize_strategy = requires(size_t m, size_t n)
    {
        { ResizeStrategy::needsResize(m, n) } -> std::same_as<ResizeNeeds>;
        { ResizeStrategy::increase(n) } -> std::same_as<size_t>;
        { ResizeStrategy::decrease(n) } -> std::same_as<size_t>;
    };

    template<typename Bucket>
    requires
        std::is_trivially_copyable_v<Bucket> ||
        std::is_copy_assignable_v<Bucket>
    void copy_buckets(const Bucket* src, Bucket* dest, size_t n) noexcept
    {
        if constexpr (std::is_trivially_copyable_v<Bucket>)
        {
            std::memcpy(dest, src, n * sizeof(Bucket));
        }
        else
        {
            std::copy_n(src, n, dest);
        }
    }
}