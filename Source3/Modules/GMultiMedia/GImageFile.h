#pragma once
#if 1
#include <GMath/Types/GTypeDeclaration.h>
#include <GMath/Types/GVector2.h>
#include <cstdint>
#include <string>
using namespace GMath;
class GImageFile
{
public:
	enum class PixelFormat : std::uint32_t
	{
        PF_R8_UINT,			        //   8 bit unsigned byte		R

        PF_R8G8B8_UINT,			//   8 bit unsigned byte		R	G	B
        PF_R16G16B16_HALF,		//   16 bit float				R	G	B
        PF_R32G32B32_FLOAT,		//   32 bit float				R	G	B
        
        PF_R8G8B8A8_UINT,			//   8 bit unsigned byte		R	G	B	A
        PF_R16G16B16A16_HALF,		//   16 bit float				R	G	B	A
        PF_R32G32B32A32_FLOAT,		//   32 bit float				R	G	B	A
	};
    enum class WrapMode : std::uint32_t
    { 
        Black, 
        Clamp, 
        Repeat, 
        OctahedralSphere
    };
public:
    GImageFile() = default;
    GImageFile(GVector2u InResolution, GImageFile::PixelFormat InFormat, void* InPixels = nullptr);
    virtual ~GImageFile();
public:
    int NChannels() const;
    GImageFile::PixelFormat GetFormat() const;
    GVector2u GetResolution() const;
    float GetChannel(GVector2i P, int Channel, WrapMode WrapModeU = WrapMode::Clamp, WrapMode WrapModeV = WrapMode::Clamp) const;
    bool RemapPixelCoords(GVector2i* P, WrapMode WrapModeU, WrapMode WrapModeV) const;
public:
    void DrawImage(GVector2u P, const GImageFile& Image);
    void DrawEllipse(GVector2u Rect);
    void DrawLine(const GVector2u& p1, const GVector2u& p2);
    void DrawLine(int x1, int y1, int x2, int y2);
    void DrawRect(const GVector2u& rectangle);
    void DrawText(const GVector2u& position, const std::string& text);
public:
	static GImageFile* Read(std::string filename);
    bool Write(std::string name) const;
private:
    static GImageFile* ReadPNG(const std::string name);
    static GImageFile* ReadJPG(const std::string name);
    static GImageFile* ReadTGA(const std::string name);
    static GImageFile* ReadBMP(const std::string name);
    static GImageFile* ReadHDR(const std::string name);
    static GImageFile* ReadEXR(const std::string name);
    static GImageFile* ReadWEBP(const std::string name);
    static GImageFile* ReadGIF(const std::string name);
private:
    bool WritePNG(std::string name) const;
    bool WriteJPG(std::string name) const;
    bool WriteTGA(std::string name) const;
    bool WriteBMP(std::string name) const;
    bool WriteHDR(std::string name) const;
    bool WriteEXR(std::string name) const;
    bool WriteWEBP(std::string name) const;
    bool WriteGIF(std::string name) const;
    bool WriteSVG(std::string name) const;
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
    void* Pixels;
};
#endif