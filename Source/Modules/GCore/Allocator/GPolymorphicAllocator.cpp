#include <GCore/Allocator/GPolymorphicAllocator.h>
#include <GCore/Allocator/Host/GHostMemoryResource.h>
#include <GCore/Allocator/GMemoryResource.h>

namespace GCore {
    static GHostMemoryResource* ndr;

    GMemoryResource*  new_delete_resource() noexcept {
        if (!ndr)
            ndr = new GHostMemoryResource;
        return ndr;
    }
}