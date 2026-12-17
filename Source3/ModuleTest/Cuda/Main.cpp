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
#include <GMath/BxDF/GBSDF.h>
#include <GMath/BxDF/GDiffuseBxDF.h>
#include <GMultiMedia/GImageFile.h>
using namespace GCore;
using namespace GMath;
using namespace GMultiMedia;
void launchHello();

int main()
{
    std::cout << "hello cuda" << std::endl;
    //GPolymorphicAllocator *allocator = new GPolymorphicAllocator(new GHostMemoryResource());
    GPolymorphicAllocator *allocator = new GPolymorphicAllocator(new GCUDADeviceMemoryResource());
    //GUInt8 *pixels = (GUInt8 *)allocator->allocate_bytes(800 * 600 * 3);
    GImageFile FILE(GVector2u(800, 600), GImageFile::PixelFormat::PF_R8G8B8_UINT, allocator);
    FILE.SetChannel(GPoint2i(400, 300), 0, 255);
    FILE.SetChannel(GPoint2i(400, 300), 1, 255);
    FILE.SetChannel(GPoint2i(400, 300), 2, 0);
    FILE.Write("1.png");
    FILE.Write("1.jpg");
    FILE.Write("1.webp");
    FILE.Write("1.exr");
    FILE.Write("1.hdr");
    //launchHello();
    return 0;
}