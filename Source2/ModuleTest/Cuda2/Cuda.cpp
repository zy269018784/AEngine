#include <cstdio>
#include <cuda_runtime.h>
#include <device_launch_parameters.h>

__global__ void helloKernel() {
    int tid = threadIdx.x + blockIdx.x * blockDim.x;
    printf("Hello World from thread %d (block %d, thread %d)\n",
           tid, blockIdx.x, threadIdx.x);
}

void launchHello() {
    helloKernel<<<2, 4>>>();
    cudaDeviceSynchronize();

    cudaError_t err = cudaGetLastError();
    if (err != cudaSuccess)
        printf("CUDA error: %s\n", cudaGetErrorString(err));
}