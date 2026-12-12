#include <cstdio>
#include <cuda_runtime.h>
#include <device_launch_parameters.h>
#include <GCore/Allocator/GPolymorphicAllocator.h>
#include <GCore/Allocator/CudaDevice/GCUDADeviceMemoryResource.h>
#include <GMath/Types/GFloat.h>

using namespace GCore;
using namespace GMath;
__global__ void helloKernel() {
    int tid = threadIdx.x + blockIdx.x * blockDim.x;


    GFloat g = gamma(0.3);

    printf("Hello World from thread %d (block %d, thread %d), gamma = %f\n",
       tid, blockIdx.x, threadIdx.x, g);
}

void launchHello() {

    GPolymorphicAllocator *allocator = new GPolymorphicAllocator(new GCUDADeviceMemoryResource());

    helloKernel<<<2, 1>>>();
    cudaDeviceSynchronize();

    cudaError_t err = cudaGetLastError();
    if (err != cudaSuccess)
        printf("CUDA error: %s\n", cudaGetErrorString(err));
}