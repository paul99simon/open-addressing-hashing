#pragma once

#include <array>
#include <memory>

#include "oah/core/Core.hpp"
#include "oah/hashing/TabulationHashFamily.hpp"
#include "oah/hashing/XXH3HashFamily.hpp"
#include "oah/hashing/AdversaryHashFamily.hpp"

namespace oah_test
{
    using namespace oah;

    enum class HashFamilyType : size_t
    {
        TABULATION_HASH,
        XXH3_HASH,
        ADVERSARY_HASH,
    };

    template<typename Key>
    struct HashFamilyDescriptor
    {
        HashFamilyType hash_family_type;
        std::string name;
        std::unique_ptr<IHashFamily<Key>> (*create)();
    };

    template<typename Key>
    inline const std::array<HashFamilyDescriptor<Key>, 3> hash_families = {{
        {HashFamilyType::TABULATION_HASH,   "tabulation",   &TabulationHashFamily<Key>::create},
        {HashFamilyType::XXH3_HASH,         "xxh3",         &XXH3HashFamily<Key>::create},
        {HashFamilyType::ADVERSARY_HASH,    "adversary",    &AdversaryHashFamily<Key>::create}
    }};
}