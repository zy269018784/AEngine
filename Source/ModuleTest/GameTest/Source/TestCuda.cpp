#include <iostream>
#include <GCore/Allocator/CudaDevice/GCUDADeviceMemoryResource.h>
#include <GCore/Allocator/GPolymorphicAllocator.h>
#include <GCore/GHostDevice.h>
using namespace GCore;

#if GCore_Support_Cuda
    #include "cuda.h"
    #include "cuda_runtime.h"
    #include "device_launch_parameters.h"
#endif

G_GLOBAL void RenderKernel()
{
    unsigned int blockID = blockIdx.x + blockIdx.y * gridDim.x + blockIdx.z * gridDim.x * gridDim.y;
    unsigned int blocksize = blockDim.x * blockDim.y * blockDim.z;
    unsigned int threadInBlockID = threadIdx.x + threadIdx.y * blockDim.x + threadIdx.z * blockDim.x * blockDim.y;
    unsigned int threadInGridID = blockID * blocksize + threadInBlockID;
    printf ("threadInBlockID %d\n", threadInBlockID);
}

int TestCuda(int argc, char **argv)
{
    std::cout << "test cuda" << std::endl;
    GPolymorphicAllocator *allocator = new GPolymorphicAllocator(new GCUDADeviceMemoryResource());
    int * p = (int *)allocator->allocate_bytes(sizeof(int));
    for (int i = 0; i < 10; i++)
    {
        p[i] = i;
        std::cout << "p[" << i << "] = " << p[i] << std::endl;
    }
    allocator->deallocate_bytes(p, sizeof(int));

    int block_x = 2;
    int block_y = 1;
    int block_z = 1;
    dim3 grid(1, 1, 1), block(block_x, block_y, block_z);

    RenderKernel <<<grid, block >>>();
    // 同步
    cudaDeviceSynchronize();
    // 获取错误
    cudaError_t err = cudaGetLastError();
    if (err)
    {
        printf("cuda error::: %s %s\n", cudaGetErrorString(err), cudaGetErrorName(err));
    }
    delete allocator;
    return 0;
}

