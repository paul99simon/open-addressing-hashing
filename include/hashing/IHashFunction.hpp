#pragma once

#include <cstddef>
#include <string>
#include <memory>

namespace oah::hashing
{
    template<typename Key>
    class IHashFunction
    {
        public:
            virtual ~IHashFunction() = default;
            virtual std::unique_ptr<IHashFunction<Key>> clone() const = 0;
            virtual std::size_t operator()(const Key& key) const noexcept = 0;
            virtual std::string to_string() const = 0;
    };
}