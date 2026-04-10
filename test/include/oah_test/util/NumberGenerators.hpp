#pragma once

#include <stdexcept>
#include <concepts>
#include <type_traits>
#include <vector>
#include <unordered_set>
#include <random>

namespace oah_test
{
    template<typename Generator, typename Number>
    concept is_number_generator = std::integral<Number> && requires (Generator generator, size_t n, Number min, Number max, unsigned int seed)
    {
        { generator.seed() } -> std::convertible_to<unsigned int>;
        { generator.re_seed(seed) } -> std::same_as<void>;
        { generator.getRandomSequence(n, min, max) } -> std::same_as<std::vector<Number>>;
    };

    template<typename Number>
    requires std::integral<Number>
    class RandomGenerator
    {
        protected:
            std::mt19937 __engine;
            unsigned int __seed;

        public:

            virtual ~RandomGenerator() = default;

            RandomGenerator(unsigned int seed = 0) : __seed(seed), __engine(seed) {} 
            
            virtual std::vector<Number> getRandomSequence(size_t n, Number min_incl, Number max_excl)
            {
                if(min_incl >= max_excl) throw std::invalid_argument("Invalid range: min_incl must be less than max_excl.");

                std::uniform_int_distribution<Number> distribution(min_incl, max_excl);
                std::vector<Number> result;

                while(result.size() != n)
                {
                    result.push_back(distribution(__engine));
                }
                return result;
            }

            unsigned int seed() const {return __seed;}

            void re_seed(unsigned int seed)
            {
                this->seed = seed;
                this->__engine = std::mt19937(seed);
            }
    };

    template<typename Number>
    requires std::integral<Number>
    class UniqueRandomGenerator : public RandomGenerator<Number>
    {
        public:
            UniqueRandomGenerator(unsigned int seed = 0) :
                RandomGenerator<Number>(seed)
            {}
        
            std::vector<Number> getRandomSequence(size_t n, Number min_incl, Number max_excl) override
            {
                std::vector<Number> vec{};
                return getRandomSequence(n, min_incl, max_excl, vec);
            }

            std::vector<Number> getRandomSequence(size_t n, Number min_incl, Number max_excl, const std::vector<Number>& exclusive)
            {
                std::unordered_set<Number> exclusive_set(exclusive.begin(), exclusive.end());
                
                if(min_incl >= max_excl) throw std::invalid_argument("Invalid range: min_incl must be less than max_excl.");
                if(max_excl - min_incl -  exclusive.size() < n)
                {
                    throw std::invalid_argument(
                        "Cannot generate unique sequence: the number of requested elements exceeds the size of the integer range."
                    );
                }
                
                std::unordered_set<Number> set;
                set.reserve(n);
                std::uniform_int_distribution<Number> distribution(min_incl, max_excl - 1);

                while(set.size() != n) 
                {
                    Number candidate = distribution(this->__engine);
                    if(! (set.contains(candidate) || exclusive_set.contains(candidate)))
                    {
                        set.insert(candidate);
                    }
                }

                return std::vector<Number>(set.begin(), set.end());
            }
    };
}