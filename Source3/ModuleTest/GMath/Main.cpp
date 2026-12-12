#include <iostream>
#include <GMath/Camera/GPerspectiveCamera.h>
#include <GCore/GHostDevice.h>
using namespace GMath;
G_GLOBAL void RenderKernel(GPerspectiveCamera *camera);
int main()
{
    std::cout << "hello GMath" << std::endl;
    return 0;
}
#if 0
G_GLOBAL void RenderKernel(GPerspectiveCamera *camera )
{
    #if 0
    unsigned int blockID = blockIdx.x + blockIdx.y * gridDim.x + blockIdx.z * gridDim.x * gridDim.y;
    unsigned int blocksize = blockDim.x * blockDim.y * blockDim.z;
    unsigned int threadInBlockID = threadIdx.x + threadIdx.y * blockDim.x + threadIdx.z * blockDim.x * blockDim.y;
    unsigned int threadInGridID = blockID * blocksize + threadInBlockID;
    printf ("threadInBlockID %d\n", threadInBlockID);

    GCameraSample sample;
    sample.pFilm = GPoint2f(0, 0);
    GRay r = camera->GenerateRay(sample);
    printf("r %f %f %f", r.d[0], r.d[1], r.d[2]);
#endif
}
#endif