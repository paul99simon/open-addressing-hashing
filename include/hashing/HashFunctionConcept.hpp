#pragma once

#include <concepts>
#include <cstddef>

template<typename Hash, typename Key>
concept HashFunctionConcept =  requires(const Hash& h, const Key& k)
{
    { h(k) } noexcept -> std::convertible_to<std::size_t>;
};

