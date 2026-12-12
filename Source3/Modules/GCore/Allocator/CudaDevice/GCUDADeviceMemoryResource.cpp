#include <GCore/Allocator/CudaDevice//GCUDADeviceMemoryResource.h>

#if Module_Support_Cuda
    #include <cuda.h>
    #include <cuda_runtime_api.h>
#endif
namespace GCore {
    GCUDADeviceMemoryResource GCUDADeviceMemoryResource::singleton;

    void* GCUDADeviceMemoryResource::do_allocate(size_t bytes, size_t alignment) {
        void* ptr;
#if Module_Support_Cuda
        cudaMallocManaged(&ptr, bytes);
#endif
        count += bytes;
        return ptr;
    }

    void GCUDADeviceMemoryResource::do_deallocate(void* p, size_t bytes, size_t alignment) {
#if Module_Support_Cuda
        cudaFree(p);
#endif
        count -= bytes;
    }

    void GCUDADeviceMemoryResource::do_memset(void* devPtr, int value, size_t count) {
#if Module_Support_Cuda
        cudaMemset(devPtr, value, count);
#endif
    }

    bool GCUDADeviceMemoryResource::do_is_equal(const GMemoryResource& other) const noexcept {
        return this == &other;
    }

    long long GCUDADeviceMemoryResource::do_count() const {
        return count;
    }
}