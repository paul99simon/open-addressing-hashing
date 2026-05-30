#pragma once

#include <cstddef>
#include <bitset>
#include <optional>
#include <memory>
#include <variant>
#include <stdexcept>
#include <cassert>

#include "oah/core/Core.hpp"
#include "oah/hashing/TabulationHashFamily.hpp"
#include "oah/rehashStrategies/LinearScanRehashStrategy.hpp"
#include "oah/resizeStrategies/NoResize.hpp"

namespace oah
{
    namespace
    {
        template<size_t N>
        class Neighborhood
        {
            private:
                static constexpr size_t no_lz = static_cast<size_t>(-1);
                static constexpr size_t msb = 1ULL << 63;
                using Bitmap = std::conditional_t<(N <= 64), uint64_t, std::bitset<N>>;

                Bitmap mask{};

            public:

                Neighborhood<N>& set(size_t i) requires (N <= 64)
                {
                    mask |= (msb >> i);
                    return *this;
                }

                Neighborhood<N>& reset(size_t i) requires (N <= 64)
                {
                    mask &= (~(msb >> i));
                    return *this;
                }
                
                bool test(size_t i) const requires (N <= 64)
                {
                    return (mask & (msb >> i)) != 0;
                }

                size_t count_lz() const requires (N <= 64)
                {
                    if(mask == 0) return no_lz;
                    return std::countl_zero(mask);
                }
                
                bool all() const requires(N <= 64)
                {
                    return mask == static_cast<uint64_t>(-1);  
                }

                bool any() const requires(N <= 64)
                {
                    return mask != 0;  
                }
                
                bool none() const requires(N <= 64)
                {
                    return mask == 0;  
                }

                Neighborhood<N>& set(size_t i) requires (N > 64)
                {
                    mask.set(i);
                    return *this;
                }

                Neighborhood<N>& reset(size_t i) requires (N > 64)
                {
                    mask.reset(i);
                    return *this;
                }

                bool test(size_t i) const requires(N > 64) {return mask.test(i);}
                bool all() const requires(N > 64) { return mask.all();}
                bool any() const requires(N > 64) { return mask.any();}
                bool none() const requires(N > 64) { return mask.none();}

                size_t count_lz() const requires(N > 64)
                {
                    size_t count = 0;

                    for (size_t offset = 0; offset < N; offset++)
                    {
                        if (! mask.test(offset))
                        {
                            count++;
                            continue;
                        }
                        break;
                    }

                    return count;
                }

                Neighborhood<N>& operator=(const Neighborhood<N>& other)
                {
                    mask = other.mask;
                    return *this;
                }
        };
    }

    template<
        typename Key,
        typename Value = void,
        size_t NeighborhoodSize = 64,
        typename ResizeStrategy = NoResize,
        bool AssumeUniqueKeys = false,
        bool StoreHashFunctions = false
    >
    requires
        std::equality_comparable<Key> &&
        is_resize_strategy<ResizeStrategy>
    class HopscotchTable
    {
        public:
            class RehashAccess; /*forward declaration*/

        private:
            
            template<typename KeyType, typename ValueType, size_t NeighborhoodSizeValue>
            requires std::equality_comparable<Key>
            struct BucketType
            {
                EntryType<KeyType, ValueType> entry;
                BucketState state = BucketState::EMPTY;
                Neighborhood<NeighborhoodSizeValue> neighborhood;
            };

            using Entry = EntryType<Key, Value>;
            using Bucket = BucketType<Key, Value, NeighborhoodSize>;
            using RehashStrategy = LinearScanRehashStrategy;

            static constexpr size_t npos = static_cast<size_t>(-1);

            Bucket* __array;
            size_t __size  = 0;
            size_t __capacity = 0;
            std::unique_ptr<IHashFamily<Key>> __hashFamily;
            std::vector<std::unique_ptr<IHashFunction<Key>>> __hashFunctions;

            std::conditional_t<StoreHashFunctions,
                std::vector<std::unique_ptr<IHashFunction<Key>>>,
                std::monostate
            > __usedHashFunctions;

            RehashAccess __rehashAccess;

            void rehash_internal(size_t newCapacity) requires (! std::is_same_v<ResizeStrategy, NoResize>)
            {
                RehashStrategy::rehash(__rehashAccess, newCapacity);
            }

            size_t contains_internal(const Key& key) const
            {
                size_t home = (*__hashFunctions[0])(key) % __capacity;
                auto mask = __array[home].neighborhood;

                while(mask.any())
                {
                    size_t offset = mask.count_lz();
                    mask.reset(offset);
                    size_t candidate = (home + offset) % __capacity;

                    if( __array[candidate].state == BucketState::OCCUPIED && __array[candidate].entry.key == key)
                    {
                        return candidate;
                    }

                }
                return npos;
            }

            size_t first_free_after_home(size_t home)
            {
                if(__size == __capacity) return npos;
                size_t free = home;
                while(__array[free].state != BucketState::EMPTY)
                {
                    free = (free+1) % __capacity;
                }
                return free;
            }

            size_t distance(size_t a, size_t b) {return (b + __capacity - a) % __capacity;}

            size_t move_toward(size_t target, size_t destination)
            {
                size_t dest_target_dist = distance(destination, target);
                bool swapped = true;

                while(dest_target_dist >= NeighborhoodSize)
                {
                    if(!swapped) return npos;
                    swapped = false;

                    size_t candidate = 0;
                    size_t home = 0;
                    size_t home_candidate_dist = 0;
                    size_t home_target_dist = 0;

                    for (size_t i = NeighborhoodSize-1; i > 0; i--)
                    {
                        candidate = distance(i, target);
                        home = (*__hashFunctions[0])(__array[candidate].entry.key) % __capacity;
                        home_candidate_dist = distance(home, candidate);
                        home_target_dist = distance(home, target);
                        
                        Bucket& homeBucket = __array[home];

                        if(home_target_dist < NeighborhoodSize)
                        {
                            homeBucket.neighborhood.reset(home_candidate_dist);
                            homeBucket.neighborhood.set(home_target_dist);
                            std::swap(__array[target].entry, __array[candidate].entry);
                            std::swap(__array[target].state, __array[candidate].state);

                            target = candidate;
                            dest_target_dist = distance(destination, target);
                            swapped = true;
                            break;
                        }
                    }
                }
                return target;
            }

            size_t insert_internal(const Entry& entry)
            {
                size_t hash = (*__hashFunctions[0])(entry.key);
                size_t home = hash % __capacity;
                Bucket& homeBucket = __array[home];

                if constexpr(!AssumeUniqueKeys)
                {
                    size_t index = contains_internal(entry.key);
                    if(index != npos)
                    {
                        __array[index].entry = entry;
                        return index;
                    }   
                }
                
                if(homeBucket.neighborhood.all()) return npos;

                size_t free = first_free_after_home(home);
                if(free == npos) return npos;

                free = move_toward(free, home);
                if(free == npos) return npos;
                
                __array[free].entry = entry;
                __array[free].state = BucketState::OCCUPIED;
                homeBucket.neighborhood.set(distance(home, free));
                return free;
            }

            size_t insert_common(const Entry& entry) requires ( std::is_same_v<ResizeStrategy, NoResize>)
            {
                size_t index = insert_internal(entry);
                if(index != npos) __size++;
                return index;
            }
            
            size_t insert_common(const Entry& entry) requires (! std::is_same_v<ResizeStrategy, NoResize>)
            {
                size_t index = insert_internal(entry);
                while(index == npos)
                {
                    rehash_internal(ResizeStrategy::increase(__capacity));
                    index = insert_internal(entry);
                }
                __size++;

                if(ResizeStrategy::needsResize(__size, __capacity) == ResizeNeeds::INCREASE)
                {
                    rehash_internal(ResizeStrategy::increase(__capacity));
                    index = contains_internal(entry.key);
                }
                return index;
            }

            void swap(HopscotchTable& other) noexcept
            {
                std::swap(__array, other.__array);
                std::swap(__size, other.__size);
                std::swap(__capacity, other.__capacity);
                std::swap(__hashFamily, other.__hashFamily);
                std::swap(__hashFunctions, other.__hashFunctions);
                if constexpr(StoreHashFunctions)
                {
                    std::swap(__usedHashFunctions, other.__usedHashFunctions);
                }
            }

            friend void swap(HopscotchTable& a, HopscotchTable& b) noexcept
            {
                a.swap(b);
            }

        public:
            using key_type = Key;
            using value_type = Value;
            using entry_type = Entry;

            class RehashAccess
            {
                private:
                    friend class HopscotchTable;
                    HopscotchTable& table;
                    explicit RehashAccess(HopscotchTable& table) : table(table) {}
            
                public:
                    using bucket_type = HopscotchTable::Bucket;
                    using bucketState = BucketState;
                    using entry_type = HopscotchTable::entry_type;
                    using resize_strategy = ResizeStrategy;
                    
                    size_t insert(Entry& entry)
                    {
                        return table.insert_internal(entry);
                    }

                    size_t capacity()
                    {
                        return table.__capacity;
                    }

                    Bucket* getArray() const
                    {
                        return table.__array;
                    }

                    void replaceArray(Bucket* array, size_t capacity)
                    {
                        table.__capacity = capacity;
                        table.__array = array;
                        table.__hashFunctions = table.__hashFamily->constructFunctions(1);

                        if constexpr(StoreHashFunctions)
                        {
                            for(auto& func : table.__hashFunctions)
                            {
                                table.__usedHashFunctions.push_back(func->clone());
                            }
                        }
                    }
            };

            static_assert(is_rehash_strategy<RehashStrategy, RehashAccess>);

            HopscotchTable(size_t capacity = 128, const IHashFamily<Key>& hashFamily = TabulationHashFamily<Key>{}) :
                __hashFamily(hashFamily.clone()),
                __hashFunctions(hashFamily.constructFunctions(1)),
                __rehashAccess(*this)
            {
                if(NeighborhoodSize > capacity) throw std::runtime_error("capacity must be at least as big as neighborhood size");
                this->__capacity = capacity;
                this->__array = new Bucket[capacity];

                if constexpr(StoreHashFunctions)
                {
                    for(auto& func : __hashFunctions)
                    {
                        __usedHashFunctions.push_back(func->clone());
                    }
                }
            }

            HopscotchTable(const IHashFamily<Key>& hashFamily) : HopscotchTable(128, hashFamily){}

            HopscotchTable(const HopscotchTable& other) :
                __capacity(other.__capacity),
                __size(other.__size),
                __hashFamily(other.__hashFamily->clone()),
                __rehashAccess(*this)
            {
                this->__hashFunctions.reserve(other.__hashFunctions.size());
                for(size_t i = 0; i < other.__hashFunctions.size();i++)
                {
                    this->__hashFunctions.push_back(other.__hashFunctions[i]->clone());
                }

                Bucket* array = new Bucket[this->__capacity];
                try
                {
                    copy_buckets(other.__array, array, this->__capacity);
                }
                catch(...)
                {
                    delete[] array;
                    throw;
                }
                this->__array = array;

                if constexpr(StoreHashFunctions)
                {
                    this->__usedHashFunctions.reserve(other.__usedHashFunctions.size());
                    for(size_t i = 0; i < other.__usedHashFunctions.size();i++)
                    {
                        this->__usedHashFunctions.push_back(other.__usedHashFunctions[i]->clone());
                    }
                }
            }

            HopscotchTable(HopscotchTable&& other) noexcept :
                __array(other.__array),
                __size(other.__size),
                __capacity(other.__capacity),
                __hashFamily(std::move(other.__hashFamily)),
                __hashFunctions(std::move(other.__hashFunctions)),
                __rehashAccess(*this)
            {
                other.__size = 0;
                other.__hashFamily = this->__hashFamily->clone();
                other.__hashFamily->reset();
                other.__hashFunctions = other.__hashFamily->constructFunctions(1);
                
                if constexpr (std::is_same_v<NoResize, ResizeStrategy>) other.__capacity = this->__capacity;
                else                                                    other.__capacity = 128;
                
                other.__array = new Bucket[other.__capacity];

                if constexpr(StoreHashFunctions)
                {
                    __usedHashFunctions = std::move(other.__usedHashFunctions);
                }
            }

            ~HopscotchTable()
            {
                delete[] __array;
            }

            HopscotchTable& operator=(const HopscotchTable& other)
            {
                if(this != &other)
                {
                    HopscotchTable temp(other);
                    swap(temp);
                }
                return *this;
            }

            HopscotchTable& operator=(HopscotchTable&& other) noexcept
            {
                swap(other);
                return *this;
            }

            // Reuses the memory of the current table to copy the content of the other table, without deallocating and reallocating memory.
            // This is used for benchmarking purposes, to avoid the overhead of memory allocation and deallocation when copying the table.
            void copy_assign_inplace(const HopscotchTable& other)
            {
                    assert(this->__capacity == other.__capacity);
                    std::memcpy(this->__array, other.__array, other.__capacity * sizeof(Bucket));
                    this->__size = other.__size;
                    this->__hashFamily = other.__hashFamily->clone();
                    this->__hashFunctions.clear();
                    for(size_t i = 0; i < other.__hashFunctions.size();i++)
                    {
                        this->__hashFunctions.push_back(other.__hashFunctions[i]->clone());
                    }
                    if constexpr (StoreHashFunctions)
                    {
                        this->__usedHashFunctions.clear();
                        for(size_t i = 0; i < other.__usedHashFunctions.size();i++)
                        {
                            this->__usedHashFunctions.push_back(other.__usedHashFunctions[i]->clone());
                        }
                    }
            }

            size_t size() const {return __size;}

            size_t capacity() const {return __capacity;}

            size_t insert(const Key& key) requires (std::is_same_v<Value, void>)
            {
                Entry entry {key};
                return insert_common(entry);
            }

            template<typename V = Value>
            size_t insert(const Key& key, const V& value)  requires (!std::is_same_v<Value, void>)
            {
                Entry entry {key, value};
                return insert_common(entry);
            }

            bool contains(const Key& key) const
            {
                return contains_internal(key) != npos;
            }

            std::optional<Value> find(const Key& key) const requires (! std::is_same_v<Value, void>)
            {
                size_t index = contains_internal(key);
                return index == npos ? std::nullopt : std::optional<Value>{__array[index].entry.value};
            }

            size_t remove(const Key& key) requires ( std::is_same_v<ResizeStrategy, NoResize>)
            {
                size_t home = (*__hashFunctions[0])(key) % __capacity;
                auto mask = __array[home].neighborhood;

                while(mask.any())
                {
                    size_t offset = mask.count_lz();
                    mask.reset(offset);

                    size_t candidate = (home + offset) % __capacity;

                    if( __array[candidate].state == BucketState::OCCUPIED && __array[candidate].entry.key == key)
                    {
                        __array[candidate].state = BucketState::EMPTY;
                        __array[home].neighborhood.reset(offset);
                        __size--;
                        return candidate;
                    }
                }
                return npos;
            }       

            size_t remove(const Key& key) requires (! std::is_same_v<ResizeStrategy, NoResize>)
            {
                size_t home = (*__hashFunctions[0])(key) % __capacity;
                auto mask = __array[home].neighborhood;

                while(mask.any())
                {
                    size_t offset = mask.count_lz();
                    mask.reset(offset);
                    
                    size_t candidate = (home + offset) % __capacity;

                    if( __array[candidate].state == BucketState::OCCUPIED && __array[candidate].entry.key == key)
                    {
                        __array[candidate].state = BucketState::EMPTY;
                        __array[home].neighborhood.reset(offset);
                        __size--;

                        if(ResizeStrategy::needsResize(__size, __capacity) == ResizeNeeds::DECREASE)
                        {
                            rehash_internal(ResizeStrategy::decrease(__capacity));
                        }
                        return candidate;
                    }
                }
                return npos;
            } 

            const std::vector<std::unique_ptr<IHashFunction<Key>>>& hashFunctionHistory() const requires (StoreHashFunctions)
            {
                return __usedHashFunctions;
            }
            
            //Shallow memory footprint of the table, excluding the memory used by the:
            // - hash family
            // - hash functions
            // - insert strategy
            // - resize strategy
            // - partitioning strategy
            // - rehash strategy
            // - function history (if stored)
            size_t shallow_memory_footprint() const
            {
                size_t total_memory = 0;
                size_t bucketMemory = sizeof(Bucket) * __capacity;
                total_memory += bucketMemory;
                total_memory += sizeof(*this);
                return total_memory;
            }
    };
}