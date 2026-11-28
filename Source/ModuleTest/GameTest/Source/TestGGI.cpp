#include "GCG/GVirtualGlobalIllumination/GVirtualGlobalIllumination.h"
#include "GCG/GVirtualTexture/GVirtualTexture.h"
#include <iostream>
int TestGGI(int argc, char **argv)
{
    GVirtualGlobalIllumination GObj;
    GVirtualTexture VTObj;
    VTObj.SetPageSize(16);
    auto PageCoord = VTObj.UV2PageCoord(GMath::GVector2f(0.37, 0.82), 2048, 2048, 0);
    auto InPageUV = VTObj.UV2InPageUV(GMath::GVector2f(0.37, 0.82), 2048, 2048, 0);
    std::cout << PageCoord.x << " " << PageCoord.y << std::endl;
    std::cout << InPageUV.x << " " << InPageUV.y << std::endl;
    std::cout << " PageCountX " << VTObj.GetPageCountX(2048, 1) << std::endl;
    std::cout << " PageCountY " << VTObj.GetPageCountY(2048, 1)<< std::endl;
    return 0;
}