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
int Mux(int argc, char **argv);
int FFmpegDemuxDecode(int argc, char **argv);
int DemuxMux(int argc, char **argv);
int Remux(int argc, char **argv);
int FFMpegRemux(int argc, char **argv);
int FFmpegTranscode(int argc, char **argv);
int FFmpegTranscode2(int argc, char **argv);
int GMultiMediaTranscode(int argc, char **argv);
int FFmpegMux(int argc, char **argv);
int DemuxDecode(int argc, char **argv);
int FFmpegDemuxDecode2(int argc, char **argv);
int DemuxDecodeEncodeMux(int argc, char **argv);
int main(int argc, char **argv)
{
#if 0
    return DemuxDecodeEncodeMux(argc, argv);
    return FFmpegDemuxDecode2(argc, argv);
    return FFmpegDemuxDecode(argc, argv);
    return Remux(argc, argv);
    return DemuxDecode(argc, argv);



    return FFmpegTranscode2(argc, argv);
    return Mux(argc, argv);
    return FFmpegMux(argc, argv);
    return GMultiMediaTranscode(argc, argv);
    return FFMpegRemux(argc, argv);
    return DemuxMux(argc, argv);

#endif

    GTransform cameraFromWorld = LookAt({0, 0, 0}, {0, 0, 10}, {0, 1, 0});
    GTransform worldFromCamera(cameraFromWorld.GetInverseMatrix());

    GPoint2i Res(400, 400);

    GCameraBaseParameters baseParameters(cameraFromWorld, worldFromCamera);
    baseParameters.fullResolution = Res;
    GFloat fov = 45;
    GFloat lensRadius = 0;
    GFloat focalDist = 1;

    GPolymorphicAllocator *allocator = new GPolymorphicAllocator(new GCUDADeviceMemoryResource());

    GPerspectiveCamera *camera = allocator->allocate_object<GPerspectiveCamera>(1);
    allocator->construct<GPerspectiveCamera>(camera, baseParameters, fov, lensRadius, focalDist);

    GRay ray;

    GFloat Z = 1600;
    GPoint3f p1(-400, -400, Z), p2( 400, -400, Z), p3( 400, 400, Z);
    GPoint3f p11(400, -400, Z), p21( 400, -400, 800), p31( 400, 400, Z);
    GTriangle tri(&p1, &p2, &p3);
    GTriangle tri2(&p11, &p21, &p31);

    GCameraSample sample;

    GDiffuseBxDF bxdf;
    GBSDF bsdf(GNormal3f(0, 1, 0), {}, &bxdf);
    GBSDFSample Sample = bsdf.Sample_f(GVector3f(-1, -1, 0), 0.1, {0.12, 0.34});
    printf("wi %f %f %f\n", Sample.wi.x, Sample.wi.y, Sample.wi.z);


    GImageFile FILE(GVector2u(Res.x, Res.y), GImageFile::PixelFormat::PF_R8G8B8_UINT, allocator);
    for (int i = 0; i < FILE.GetResolution().x; i++)
    {
        for (int j = 0; j < FILE.GetResolution().y; j++)
        {
            sample.pFilm = GPoint2f(i, j);
            ray = camera->GenerateRay(sample);
            //GRay ray3;
            //ray3.o = GPoint3f(i, j, 0);
            //ray3.d = GVector3f(0, 0, 1);
            GOptional<GShapeIntersection> intr2 = tri.Intersect(ray);
            //std::cout << "i j " << i << " " << j << std::endl;
            if (intr2)
            {




                FILE.SetChannel(GPoint2i(i, j), 0, 255);
                FILE.SetChannel(GPoint2i(i, j), 1, 0);
                FILE.SetChannel(GPoint2i(i, j), 2, 255);
               // std::cout << ray3.o.x << " " << ray3.o.y << " " << ray3.o.z << std::endl;
               // std::cout << intr2->intr.p().x << " "<< intr2->intr.p().y << " "<< intr2->intr.p().z << " " << intr2->tHit  << std::endl;
                intr2.reset();
            }

            GOptional<GShapeIntersection> intr3 = tri2.Intersect(ray);
            //std::cout << "i j " << i << " " << j << std::endl;
            if (intr3)
            {
                FILE.SetChannel(GPoint2i(i, j), 0, 0);
                FILE.SetChannel(GPoint2i(i, j), 1, 255);
                FILE.SetChannel(GPoint2i(i, j), 2, 0);
                // std::cout << ray3.o.x << " " << ray3.o.y << " " << ray3.o.z << std::endl;
                // std::cout << intr2->intr.p().x << " "<< intr2->intr.p().y << " "<< intr2->intr.p().z << " " << intr2->tHit  << std::endl;
                intr3.reset();
            }
        }
    }

    FILE.Write("test.png");

    //launchHello();
    return 0;
}