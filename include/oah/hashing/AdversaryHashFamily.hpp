
#pragma once

#include <cstddef>
#include <random>
#include <queue>
#include <array>
#include <vector>
#include <string>
#include <memory>

#include "oah/core/Core.hpp"
#include "oah/util/Type.hpp"

namespace oah
{
    template<typename Key>
    class AdversaryHashFunction : public IHashFunction<Key>
    {
        
        private:
            size_t __hash;

        public:

            explicit AdversaryHashFunction(size_t hash = 0) : __hash(hash)
            {}

            std::unique_ptr<IHashFunction<Key>> clone() const
            {
                return std::make_unique<AdversaryHashFunction>(this->__hash);
            }

            size_t operator()(const Key& k) const noexcept override
            {
                return __hash;
            }

            std::string to_string() const override
            {
                std::string result;
                result += type_name<AdversaryHashFunction<Key>>();
                result.pop_back();
                result += ", Hash = " + std::to_string(__hash) + ">";
                return result;
            }
    };

    template<typename Key>
    class AdversaryHashFamily : public IHashFamily<Key>
    {
        private:
            mutable std::mt19937 __engine{};
            mutable std::uniform_int_distribution<size_t> __distribution;
            mutable std::queue<size_t> __queued_hashes;

        public:
            AdversaryHashFamily(unsigned int initialSeed = 0, const std::vector<size_t>& hashes = {}) :
                __engine(initialSeed),
                __distribution(0, std::numeric_limits<unsigned int>::max())
            {
                for(size_t h : hashes)
                {
                    __queued_hashes.push(h);
                }
            }

            static std::unique_ptr<IHashFamily<Key>> create()
            {
                return std::make_unique<AdversaryHashFamily<Key>>();
            }


            std::unique_ptr<IHashFamily<Key>> clone() const
            {
                auto copy = std::make_unique<AdversaryHashFamily<Key>>();
                copy->__queued_hashes = this->__queued_hashes;
                copy->__engine = this->__engine;
                copy->__distribution = this->__distribution;
                return copy;
            }

            void reset()
            {
                __queued_hashes = {};
                __engine = std::mt19937{std::random_device{}()};
            }

            std::vector<std::unique_ptr<IHashFunction<Key>>>
            constructFunctions(std::size_t numberOfFunctions) const override
            {
                std::vector<std::unique_ptr<IHashFunction<Key>>> result;
                result.reserve(numberOfFunctions);

                for(size_t i = 0; i < numberOfFunctions; i++)
                {
                    size_t hash;

                    if (!__queued_hashes.empty())
                    {
                        hash = __queued_hashes.front();
                        __queued_hashes.pop();
                    }
                    else
                    {
                        hash = __distribution(__engine);
                    }

                    result.push_back(std::make_unique<AdversaryHashFunction<Key>>(hash));
                }

                return result;
            }
    };
}