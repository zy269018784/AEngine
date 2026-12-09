#include "GCG/GVirtualTexture/GVirtualTexture.h"
#include "../../GMath/GMath.h"
void GVirtualTexture::SetPageSize(std::int32_t Size)
{
    PageSize = GMath::GVector2i(Size, Size);
}

GMath::GVector2i GVirtualTexture::GetPageSize() const
{
    return PageSize;
}

GMath::GVector2i GVirtualTexture::UV2PageCoord(GMath::GVector2f UV, std::uint32_t W, std::uint32_t H, int Mip)
{
    GMath::GVector2f PageCount = GMath::GVector2f(GetPageCountX(W, Mip), GetPageCountY(H, Mip));
    return GMath::Floor(UV * PageCount);
}

GMath::GVector2f GVirtualTexture::UV2InPageUV(GMath::GVector2f UV, std::uint32_t W, std::uint32_t H,  int Mip)
{
    GMath::GVector2f PageCount = GMath::GVector2f(GetPageCountX(W, Mip), GetPageCountY(H, Mip));
    return GMath::Frac(UV * PageCount);
}

 std::uint32_t GVirtualTexture::GetMipWidth( std::uint32_t W, int Mip) const
{
    return std::max(1U, W >> Mip);
}

 std::uint32_t GVirtualTexture::GetMipHeight( std::uint32_t H, int Mip) const
{
    return std::max(1U, H >> Mip);
}

std::uint32_t GVirtualTexture::GetPageCountX(std::uint32_t W, int Mip) const
{
    return GMath::Ceil(GetMipWidth(W, Mip) / PageSize.x);
}

std::uint32_t GVirtualTexture::GetPageCountY(std::uint32_t H, int Mip) const
{
    return GMath::Ceil(GetMipWidth(H, Mip) / PageSize.y);
}