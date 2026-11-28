#pragma once
#include "GCore/GObject.h"
#include "GMath/Types/GTypeDeclaration.h"
#include "GMath/Types/GVector2.h"
#include <cstdint>

class GEXPORT GVirtualTexture : public GObject
{
public:
    void SetPageSize(std::int32_t Size);
    GMath::GVector2i GetPageSize() const;
    GMath::GVector2i UV2PageCoord(GMath::GVector2f UV);
    GMath::GVector2f UV2InPageUV(GMath::GVector2f UV);
    std::uint32_t GetMipWidth( std::uint32_t W, int Mip) const;
    std::uint32_t GetMipHeight( std::uint32_t H, int Mip) const;
    std::uint32_t GetPagesX(std::uint32_t W, int Mip, int P) const;
    std::uint32_t GetPagesY(std::uint32_t H, int Mip, int P) const;
private:
    GMath::GVector2i PageSize;
};



