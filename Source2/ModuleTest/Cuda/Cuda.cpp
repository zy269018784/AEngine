#include <cstdio>
#include <cuda_runtime.h>
#include <device_launch_parameters.h>
#include <GMath/Camera/GPerspectiveCamera.h>
#include <GCore/Allocator/GPolymorphicAllocator.h>
#include <GCore/Allocator/CudaDevice/GCUDADeviceMemoryResource.h>
using namespace GMath;
using namespace GCore;
__global__ void helloKernel(GPerspectiveCamera *camera) {
    int tid = threadIdx.x + blockIdx.x * blockDim.x;
    printf("Hello World from thread %d (block %d, thread %d)\n",
           tid, blockIdx.x, threadIdx.x);

    GCameraSample sample;
    sample.pFilm = GPoint2f(400, 300);
    GRay r = camera->GenerateRay(sample);
    printf("d %f %f %f\n", r.d.x, r.d.y, r.d.z);
}

void launchHello() {

    GPolymorphicAllocator *allocator = new GPolymorphicAllocator(new GCUDADeviceMemoryResource());

    GTransform cameraFromWorld; GTransform worldFromCamerm;
 #if 0
    GCameraBaseParameters baseParameters(cameraFromWorld, worldFromCamerm);
    GFloat fov = 45;
    GBounds2f screenWindow({0, 0}, {800, 600});
    GFloat lensRadius;
    GFloat focalDist;
#endif
    GPerspectiveCamera *camera = allocator->allocate_object<GPerspectiveCamera>(1);
   // allocator->construct(camera, baseParameters, fov, screenWindow, lensRadius, focalDist);

    helloKernel<<<2, 4>>>(camera);
    cudaDeviceSynchronize();

    cudaError_t err = cudaGetLastError();
    if (err != cudaSuccess)
        printf("CUDA error: %s\n", cudaGetErrorString(err));
}