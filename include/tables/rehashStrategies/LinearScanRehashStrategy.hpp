#pragma once


#include <cstddef>
#include "concepts/RehashAccessConcept.hpp"
#include "concepts/ResizePolicyConcept.hpp"

struct LinearScanRehashStrategy
{

    private:



    public:

        template<typename Access>
        requires RehashAccessConcept<Access>
        static void rehash(Access& access, size_t newCapacity)
        {
            using Bucket = Access::bucket_type;
            using BucketState = Access::bucketState;
            using Resizepolicy = Access::resize_policy;

            Bucket* old = access.getArray();
            const size_t oldCapacity = access.getCapacity();
            
            Bucket* next = nullptr;
            
            bool done = false;
            
            while(!done)
            {
                done = true;
                next = new Bucket[newCapacity];
                access.replaceArray(next, newCapacity);

                for(size_t i = 0 ; i < oldCapacity; i++)
                {
                    if(old[i].state != BucketState::OCCUPIED) continue;

                    size_t index = access.insert(old[i].entry);
                    
                    if(index == static_cast<size_t>(-1))
                    {
                        newCapacity = Resizepolicy::increase(newCapacity);
                        delete[] next;
                        done = false;
                        break;
                    }
                }
            }
            delete[] old;
        }
};