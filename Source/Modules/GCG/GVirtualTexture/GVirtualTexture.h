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
    GMath::GVector2i UV2PageCoord(GMath::GVector2f UV, std::uint32_t W, std::uint32_t H, int Mip);
    GMath::GVector2f UV2InPageUV(GMath::GVector2f UV, std::uint32_t W, std::uint32_t H, int Mip);
    /*
     * 第 mip 级纹理的宽度
     */
    std::uint32_t GetMipWidth( std::uint32_t W, int Mip) const;
    /*
     * 第 mip 级纹理的高度
     */
    std::uint32_t GetMipHeight( std::uint32_t H, int Mip) const;
    /*
     * 第 mip 级纹理在水平方向需要多少个逻辑页
     * pageX ∈ [0, pagesX(mip) - 1]
     */
    std::uint32_t GetPageCountX(std::uint32_t W, int Mip) const;
    /*
     * 第 mip 级纹理在垂直方向需要多少个逻辑页
     * pageY ∈ [0, pagesY(mip) - 1]
     */
    std::uint32_t GetPageCountY(std::uint32_t H, int Mip) const;
private:
    GMath::GVector2i PageSize;
};



