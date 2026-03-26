#pragma once

#include <memory>
#include <vector>

#include "oah/hashing/IHashFunction.hpp"

namespace oah::hashing
{
    template<typename Key>
    class IHashFamily
    {
        public:
            virtual ~IHashFamily() = default;
            virtual std::unique_ptr<IHashFamily<Key>> clone() const = 0;
            virtual std::vector<std::unique_ptr<IHashFunction<Key>>> constructFunctions(std::size_t numberOfFunctions) const = 0;
    };
}