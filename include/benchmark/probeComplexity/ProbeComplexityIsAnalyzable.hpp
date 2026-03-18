#pragma once

#include <cstddef>
#include <concepts>
#include <type_traits>
#include <span>

#include <boost/multiprecision/cpp_int.hpp>

#include "bucket/BucketState.hpp"

template<typename T>
concept ProbeComplexityType =
    std::same_as<T, std::size_t> ||
    std::same_as<T, boost::multiprecision::cpp_int>;


template<typename Table>
concept ProbeComplexityIsAnalyzable = requires(const Table table)
{
    typename Table::bucket_type;
    typename Table::entry_type; 

    requires ProbeComplexityType<decltype(std::declval<const typename Table::bucket_type>().probeComplexity)>;
    { std::declval<const typename Table::bucket_type>().state } -> std::convertible_to<BucketState>;
    { std::declval<const typename Table::bucket_type>().getInsertionTries() } -> std::same_as<std::size_t>;

    { table.getCapacity() } -> std::same_as<std::size_t>;
    { table.getArray() } -> std::same_as<std::span<const typename Table::bucket_type>>;
};