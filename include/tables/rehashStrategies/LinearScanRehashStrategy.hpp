#pragma once

#include <cstddef>
#include "concepts/RehashAccessConcept.hpp"
#include "concepts/ResizePolicyConcept.hpp"

struct LinearScanRehashStrategy
{
    private:

        static constexpr size_t npos = static_cast<size_t>(-1);
        
        template<typename Access>
        requires RehashAccessConcept<Access>
        static size_t tryRehash(Access& access, Access::bucket_type* old, size_t oldCapacity)
        {
            using Resizepolicy = Access::resize_policy;
            using BucketState = Access::bucketState;

            for(size_t i = 0 ; i < oldCapacity; i++)
            {
                if(old[i].state != BucketState::OCCUPIED) continue;
                size_t index = access.insert(old[i].entry);
                if(index == npos) return Resizepolicy::increase(access.getCapacity());
            }
            return 0;
        }

    public:

        template<typename Access>
        requires RehashAccessConcept<Access>
        static void rehash(Access& access, size_t newCapacity)
        {
            using Bucket = Access::bucket_type;

            Bucket* old = access.getArray();
            const size_t oldCapacity = access.getCapacity();
            
            Bucket* next = new Bucket[newCapacity];
            access.replaceArray(next, newCapacity);
            
            while((newCapacity = tryRehash(access, old, oldCapacity)) != 0)
            {
                delete[] next;
                next = new Bucket[newCapacity];
                access.replaceArray(next, newCapacity);
            }
            delete[] old;
        }
};