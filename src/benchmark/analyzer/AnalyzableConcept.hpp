#pragma once

#include <cstddef>
#include <concepts>
#include <type_traits>

#include "AnalysisResult.hpp"

template<typename T>
concept AnalyzableConcept = requires(T t, size_t n)
{
    { t.getResult() } -> std::same_as<AnalysisResult>;
};