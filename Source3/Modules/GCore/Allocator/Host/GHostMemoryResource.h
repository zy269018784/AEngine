#pragma once
#include <GCore/Allocator/GMemoryResource.h>
#include <GCore/GExport.h>
#include <stdlib.h>
#include <cstring>

namespace GCore {
    class GEXPORT GHostMemoryResource : public GMemoryResource {
    private:
        void* do_allocate(size_t size, size_t alignment);
        void do_deallocate(void* ptr, size_t bytes, size_t alignment);
        void do_memset(void* devPtr, int value, size_t count);
        bool do_is_equal(const GMemoryResource& other) const noexcept;
        long long do_count() const;
    private:
        long long count;
    public:
        static GHostMemoryResource singleton;
    };


}