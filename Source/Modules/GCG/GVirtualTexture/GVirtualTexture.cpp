#include "GCG/GVirtualTexture/GVirtualTexture.h"
#include "GMath/Math.h"
void GVirtualTexture::SetPageSize(std::int32_t Size)
{
    PageSize = GMath::GVector2i(Size, Size);
}

GMath::GVector2i GVirtualTexture::GetPageSize() const
{
    return PageSize;
}

GMath::GVector2i GVirtualTexture::UV2PageCoord(GMath::GVector2f UV)
{
    return GMath::Floor(UV * PageSize);
}

GMath::GVector2f GVirtualTexture::UV2InPageUV(GMath::GVector2f UV)
{
    return GMath::Frac(UV * PageSize);
}

 std::uint32_t GetMipWidth( std::uint32_t W, int Mip) const
{
    return std::max(W, W >> Mip);
}

 std::uint32_t GetMipHeight( std::uint32_t H, int Mip) const
{
    return std::max(H, H >> Mip);
}

std::uint32_t GetPagesX(std::uint32_t W, int Mip, int P) const
{
    return GMath::Ceil(GetMipWidth(W, Mip) / P);
}

std::uint32_t GetPagesY(std::uint32_t H, int Mip, int P) const
{
    return GMath::Ceil(GetMipWidth(H, Mip) / P);
}