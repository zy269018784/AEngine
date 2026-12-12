#include <cstdio>
#include <cuda_runtime.h>
#include <device_launch_parameters.h>
#include <GCore/Allocator/GPolymorphicAllocator.h>
#include <GCore/Allocator/CudaDevice/GCUDADeviceMemoryResource.h>
#include <GMath/Types/GFloat.h>
#include <GMath/Utils/Util.h>

using namespace GCore;
using namespace GMath;
__global__ void helloKernel() {
    int tid = threadIdx.x + blockIdx.x * blockDim.x;


    GFloat g = FMA(10, 2, 3);

    GInt32 A = 30;
    GInt32 B = 40;
    B = Bit_Cast<GInt32, GInt32>(A);



    printf("Hello World from thread %d (block %d, thread %d), gamma = %f, A = %d, B = %d\n",
       tid, blockIdx.x, threadIdx.x, g, A, B);
}

void launchHello() {

    GPolymorphicAllocator *allocator = new GPolymorphicAllocator(new GCUDADeviceMemoryResource());

    helloKernel<<<2, 1>>>();
    cudaDeviceSynchronize();

    cudaError_t err = cudaGetLastError();
    if (err != cudaSuccess)
        printf("CUDA error: %s\n", cudaGetErrorString(err));
}