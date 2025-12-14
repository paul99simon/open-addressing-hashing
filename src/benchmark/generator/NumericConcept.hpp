#pragma once

#include <concepts>
#include <type_traits>

template<typename T> concept Numeric = std::floating_point<T> || std::integral<T>;