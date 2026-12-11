#include <cstdio>
#include <cuda_runtime.h>
#include <device_launch_parameters.h>
#include <GMath/Camera/GPerspectiveCamera.h>
#include <GCore/Allocator/GPolymorphicAllocator.h>
#include <GCore/Allocator/CudaDevice/GCUDADeviceMemoryResource.h>
using namespace GMath;
__global__ void helloKernel(GPerspectiveCamera *camera) {
    int tid = threadIdx.x + blockIdx.x * blockDim.x;
    printf("Hello World from thread %d (block %d, thread %d)\n",
           tid, blockIdx.x, threadIdx.x);
}

void launchHello() {

    GPolymorphicAllocator *allocator = new GPolymorphicAllocator(new GCUDADeviceMemoryResource());
    GPerspectiveCamera *camera = allocator->allocate_object<GPerspectiveCamera>(1);
    
    helloKernel<<<2, 4>>>(camera);
    cudaDeviceSynchronize();

    cudaError_t err = cudaGetLastError();
    if (err != cudaSuccess)
        printf("CUDA error: %s\n", cudaGetErrorString(err));
}