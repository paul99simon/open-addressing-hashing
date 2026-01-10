#pragma once

#include <cstddef>

struct AnalysisResult
{
    size_t totalKeysAnalyzed = 0;
    size_t totalCollissions = 0;
    size_t maxProbesForKey = 0;
    double averageProbesPerKey = 0.0;
};