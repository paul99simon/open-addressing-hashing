#pragma once

#include <concepts>
#include <cstddef>

template<typename H, typename K>
concept HashFunctionConcept =  requires(const H& h, const K& k)
{
{ h(k) } noexcept -> std::convertible_to<std::size_t>;
};

