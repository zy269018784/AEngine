#include <cstdio>
#include <cuda_runtime.h>
#include <device_launch_parameters.h>
#include <GCore/Allocator/GPolymorphicAllocator.h>
#include <GCore/Allocator/CudaDevice/GCUDADeviceMemoryResource.h>
#include <GMath/Types/GFloat.h>
#include <GMath/Utils/Util.h>
#include <GMath/Types/GTypeDeclaration.h>
#include <GMath/Types/GPoint2.h>
#include <GMath/Types/GBounds2.h>
#include <GMath/Types/GPoint3fi.h>
#include <GMath/Types/GTypes.h>
#include <GMath/Camera/GPerspectiveCamera.h>
#include <GMath/BxDF/GBSDF.h>
#include <GMath/BxDF/GDiffuseBxDF.h>
using namespace GCore;
using namespace GMath;
__global__ void helloKernel(GPerspectiveCamera *camera) {
    int tid = threadIdx.x + blockIdx.x * blockDim.x;


    GFloat g = FMA(10, 2, 3);

    GInt32 A = 30;
    GInt32 B = 40;
    B = Bit_Cast<GInt32, GInt32>(A);

    GPoint2f a(0, 0);
    GPoint2f b(100, 300);
    auto c = a - b;

    GPoint3fi fi;

    GBounds2 bounds(a, b);
    auto l1 = bounds.Lerp2(GPoint2f(0.1, 0.5));

   // printf("Hello World from thread %d (block %d, thread %d), gamma = %f, A = %d, B = %d\n",
   //    tid, blockIdx.x, threadIdx.x, g, A, B);
    //printf("A = %d, B = %d , c = %f %f, l1 = %f %f\n", A, B, c.x, c.y, l1.x, l1.y);
    GCameraSample sample;
    GRay ray ;
#if 0
    sample.pFilm = GPoint2f(0, 300);
    ray = camera->GenerateRay(sample);

    sample.pFilm = GPoint2f(400, 300);
    ray = camera->GenerateRay(sample);

    sample.pFilm = GPoint2f(800, 300);
    ray = camera->GenerateRay(sample);

    sample.pFilm = GPoint2f(800, 0);
    camera->GenerateRay(sample);

    sample.pFilm = GPoint2f(800, 300);
    camera->GenerateRay(sample);

    sample.pFilm = GPoint2f(800, 600);
    camera->GenerateRay(sample);
#endif
    //printf("%f %f %f %f %f %f\n", ray.o.x, ray.o.y, ray.o.z, ray.d.x, ray.d.y, ray.d.z);

    GBSDF bsdf;
}

void launchHello() {
    GTransform cameraFromWorld = LookAt({0, 0, 0}, {0, 0, -1}, {0, 1, 0});
    GTransform worldFromCamera;
    worldFromCamera = cameraFromWorld.GetInverseMatrix();
    GCameraBaseParameters baseParameters(cameraFromWorld, worldFromCamera);
    baseParameters.fullResolution = GPoint2i(800, 600);
    GFloat fov = 45;
    GBounds2f screenWindow = { {-800/600, -1}, { 800/600, 1} };
    GFloat lensRadius = 1;
    GFloat focalDist = 1;

    auto p1 = worldFromCamera(GPoint3f(0, 0, 1));
    printf("p1 = %f %f %f\n", p1[0], p1[1], p1[2]);

    GPolymorphicAllocator *allocator = new GPolymorphicAllocator(new GCUDADeviceMemoryResource());
   // GPerspectiveCamera *camera = nullptr;
    GPerspectiveCamera *camera = allocator->allocate_object<GPerspectiveCamera>(1);
    allocator->construct<GPerspectiveCamera>(camera, baseParameters, fov, screenWindow, lensRadius, focalDist);
    GInt32 * p = allocator->new_object<GInt32>(10);
    printf("p= %d\n", p[0]);
    helloKernel<<<1, 1>>>(camera);
    cudaDeviceSynchronize();

    cudaError_t err = cudaGetLastError();
    if (err != cudaSuccess)
        printf("CUDA error: %s\n", cudaGetErrorString(err));
}