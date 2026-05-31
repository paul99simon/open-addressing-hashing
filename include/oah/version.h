#pragma once

#include <string_view>

namespace oah_benchmark
{
    struct version
    {
        static constexpr int major = 0;
        static constexpr int minor = 1;
        static constexpr int patch = 3;
        static constexpr std::string_view full = "0.1.3-v0.1.3-1-g80f3649-dirty";
    };

}
