#include <iostream>
#include <cstdio>
#include <GCore/Allocator/GPolymorphicAllocator.h>
#include <GCore/Allocator/CudaDevice/GCUDADeviceMemoryResource.h>
#include <GCore/Allocator/Host/GHostMemoryResource.h>
#include <GMath/Types/GFloat.h>
#include <GMath/Utils/Util.h>
#include <GMath/Types/GTypeDeclaration.h>
#include <GMath/Types/GPoint2.h>
#include <GMath/Types/GBounds2.h>
#include <GMath/Types/GPoint3fi.h>
#include <GMath/Types/GTypes.h>
#include <GMath/Camera/GPerspectiveCamera.h>
#include <GMath/Shapes/GTriangle.h>
#include <GMath/Types/GRay.h>
#include <GMath/BxDF/GBSDF.h>
#include <GMath/BxDF/GDiffuseBxDF.h>
#include <GMultiMedia/GImageFile.h>
using namespace GCore;
using namespace GMath;
using namespace GMultiMedia;
void launchHello();

int main()
{

    GTransform cameraFromWorld = LookAt({0, 0, 0}, {0, 0, 1}, {0, 1, 0});
    GTransform worldFromCamera(cameraFromWorld.GetInverseMatrix());

    GPoint3f p11(0, 0, 0);

    GPoint3f p21(0, 0, 0);
    GPoint3f p31(0, 0, 0);

    p21 = cameraFromWorld(p11);
    p31 = worldFromCamera(p21);

    printf("p21 %f %f %f\n", p21.x, p21.y, p21.z);
    printf("p31 %f %f %f\n", p31.x, p31.y, p31.z);



    GCameraBaseParameters baseParameters(cameraFromWorld, worldFromCamera);
    baseParameters.fullResolution = GPoint2i(800, 600);
    GFloat fov = 45;
    GFloat lensRadius = 0;
    GFloat focalDist = 1;

    GPolymorphicAllocator *allocator = new GPolymorphicAllocator(new GCUDADeviceMemoryResource());

    GPerspectiveCamera *camera = allocator->allocate_object<GPerspectiveCamera>(1);
    allocator->construct<GPerspectiveCamera>(camera, baseParameters, fov, lensRadius, focalDist);

    GCameraSample sample;
    sample.pFilm = GPoint2f(799, 300);
    GRay ray = camera->GenerateRay(sample);
   // GPoint3f p1(-100, -100, 2000), p2( 100, -100, 2000), p3( 100, 100, 2000);
    GPoint3f p1(-2666.67f, -2000.0f, 2000);
    GPoint3f p2( 2666.67f, -2000.0f, 2000);
    GPoint3f p3( 2666.67f,  2000.0f, 2000);
    GTriangle tri(&p1, &p2, &p3);
  //  tri.Intersect(ray);

    sample.pFilm = GPoint2f(401, 300);
    ray = camera->GenerateRay(sample);
    GOptional<GShapeIntersection> intr = tri.Intersect(ray);
    std::cout << ray.o.x << " "<< ray.o.y << " "<< ray.o.z << " "  << std::endl;
    std::cout << ray.d.x << " "<< ray.d.y << " "<< ray.d.z << " "  << std::endl;
    if (intr)
    {
        std::cout << "intr" << std::endl;
        std::cout << intr->intr.p().x << " "<< intr->intr.p().y << " "<< intr->intr.p().z << " "  << std::endl;
    }
    return 0;

    GImageFile FILE(GVector2u(800, 600), GImageFile::PixelFormat::PF_R8G8B8_UINT, allocator);
    for (int i = 0; i < 800; i++)
    {
        for (int j = 0; j < 600; j++)
        {
            sample.pFilm = GPoint2f(i, j);
            ray = camera->GenerateRay(sample);
            GOptional<GShapeIntersection> intr = tri.Intersect(ray);
            if (intr)
            {
                FILE.SetChannel(GPoint2i(i, j), 0, 255);
                FILE.SetChannel(GPoint2i(i, j), 1, 255);
                FILE.SetChannel(GPoint2i(i, j), 2, 0);
              //  std::cout << "i j " << i << " " << j << std::endl;
            }
        }
    }

    FILE.Write("1.png");

    //launchHello();
    return 0;
}