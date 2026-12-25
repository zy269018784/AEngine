#pragma once
#include <GCore/GExport.h>
#include <GMath/Types/GTypeDeclaration.h>
#include <GMath/Types/GVector2.h>
#include <GMath/Types/GPoint2.h>
#include <GCore/Allocator/GPolymorphicAllocator.h>
#include <GCore/Allocator/Host/GHostMemoryResource.h>
#include <cstdint>
#include <string>
#if 1
using namespace GMath;
using namespace GCore;
namespace GMultiMedia
{
    class GEXPORT GImageFile
    {
    public:
        enum class PixelFormat : GUInt32
        {
            PF_R8_UINT,			        //   8 bit unsigned byte		R

            PF_R8G8B8_UINT,			    //   8 bit unsigned byte		R	G	B
            PF_R16G16B16_HALF,		    //   16 bit GFloatb				R	G	B
            PF_R32G32B32_FLOAT,		    //   32 bit GFloatb				R	G	B

            PF_R8G8B8A8_UINT,			//   8 bit unsigned byte		R	G	B	A
            PF_R16G16B16A16_HALF,		//   16 bit GFloatb				R	G	B	A
            PF_R32G32B32A32_FLOAT,		//   32 bit GFloatb				R	G	B	A

            PF_YUV420P,
        };
        enum class WrapMode : GUInt32
        {
            Black,
            Clamp,
            Repeat,
            OctahedralSphere
        };
    public:
        GImageFile() = default;
        GImageFile(GVector2u InResolution, GImageFile::PixelFormat InFormat, void* InPixels = nullptr);
        GImageFile(GVector2u InResolution, GImageFile::PixelFormat InFormat, GUInt8 **InData, GInt32 **InLinesize);
        GImageFile(GVector2u InResolution, GImageFile::PixelFormat InFormat, GPolymorphicAllocator *InAllocator);
       // virtual ~GImageFile() = default;
        virtual ~GImageFile();
    public:
        GUInt32 NChannels() const;
        GImageFile::PixelFormat GetFormat() const;
        GVector2u GetResolution() const;
        GFloat GetChannel(GPoint2i P, GInt32 Channel, WrapMode WrapModeU = WrapMode::Clamp, WrapMode WrapModeV = WrapMode::Clamp) const;
        GFloat GetChannel2(GPoint2i P, GInt32 Channel, WrapMode WrapModeU = WrapMode::Clamp, WrapMode WrapModeV = WrapMode::Clamp) const;
        GBool RemapPixelCoords(GPoint2i* P, WrapMode WrapModeU, WrapMode WrapModeV) const;
        void SetChannel(GPoint2i p, int c, GFloat v);
        void SetChannel2(GPoint2i p, int c, GFloat v);
        GUInt32 PixelOffset(GPoint2i p) const;
        GUInt32 PixelOffset2(GPoint2i p, GInt32 Channel) const;
        GUInt32 StrideBytes() const;
    public:
        void DrawImage(GVector2u P, const GImageFile& Image);
        void DrawEllipse(GVector2u Rect);
        void DrawLine(const GVector2u& p1, const GVector2u& p2);
        void DrawLine(GInt32 x1, GInt32 y1, GInt32 x2, GInt32 y2);
        void DrawRect(const GVector2u& rectangle);
        void DrawText(const GVector2u& position, const std::string& text);
    public:
        static GImageFile* Read(std::string filename, GPolymorphicAllocator *Allocator = nullptr);
        GBool Write(std::string name) const;
    private:
        static GImageFile* ReadPNG(const std::string name, GPolymorphicAllocator *Allocator);
        static GImageFile* ReadJPG(const std::string name, GPolymorphicAllocator *Allocator);
        static GImageFile* ReadTGA(const std::string name, GPolymorphicAllocator *Allocator);
        static GImageFile* ReadBMP(const std::string name, GPolymorphicAllocator *Allocator);
        static GImageFile* ReadHDR(const std::string name, GPolymorphicAllocator *Allocator);
        static GImageFile* ReadEXR(const std::string name, GPolymorphicAllocator *Allocator);
        static GImageFile* ReadWEBP(const std::string name, GPolymorphicAllocator *Allocator);
        static GImageFile* ReadGIF(const std::string name, GPolymorphicAllocator *Allocator);
    private:
        GBool WritePNG(std::string name) const;
        GBool WriteJPG(std::string name) const;
        GBool WriteTGA(std::string name) const;
        GBool WriteBMP(std::string name) const;
        GBool WriteHDR(std::string name) const;
        GBool WriteEXR(std::string name) const;
        GBool WriteWEBP(std::string name) const;
        GBool WriteGIF(std::string name) const;
        GBool WriteSVG(std::string name) const;
    private:
        /*
            分辨率
        */
        GVector2u Resolution;
        /*
            像素格式
        */
        PixelFormat Format;
        /*
            像素指针
        */
        void* Pixels = nullptr;

        /*
         * YUV 格式
         */
        GUInt8 **Data = nullptr;
        GInt32**Linesize = nullptr;
        /*
         * 多态内存分配器
         */
        GPolymorphicAllocator *Allocator = nullptr;
    };
}
#endif