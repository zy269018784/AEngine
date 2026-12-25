#include <GMultiMedia/GImageFile.h>
#include <GMath/Utils/Util.h>
/*
c++
*/
#include <memory>
#include <vector>
#include <fstream>
/*
stb
*/
#define STBI_WINDOWS_UTF8
#include <stb_image.h>
#include <stb_image_write.h>
/*
openexr
*/
#include <OpenEXR/ImfHeader.h>
#include <OpenEXR/ImfFrameBuffer.h>
#include <OpenEXR/ImfThreading.h>
#include <OpenEXR/ImfNamespace.h>
#include <OpenEXR/ImfExport.h>
#include <OpenEXR/ImfForward.h>
#include <OpenEXR/ImfInputFile.h>
#include <OpenEXR/ImfOutputFile.h>
#include <OpenEXR/ImfTiledOutputFile.h>
#include <OpenEXR/ImfGenericInputFile.h>
#include <OpenEXR/ImfRgbaFile.h>
#include <OpenEXR/ImfRgba.h>
#include <OpenEXR/ImfChannelList.h>
/*
webp
*/
#include <webp/encode.h>
#include <webp/decode.h>
#include <webp/mux.h>
#include <webp/demux.h>
/*
gif
*/
//#include <gif_lib.h>

using namespace GMath;
#if 1
namespace GMultiMedia
{
	GBool HasExtension(std::string filename, std::string e) {
		std::string ext = e;
		if (!ext.empty() && ext[0] == '.')
			ext.erase(0, 1);

		size_t pos = filename.find('.');
		std::string filenameExtension;
		if (pos != std::string::npos)
		{
			filenameExtension = filename.substr(pos + 1);
		}

		if (ext.size() > filenameExtension.size())
			return false;
		return std::equal(ext.rbegin(), ext.rend(), filenameExtension.rbegin(),
			[](char a, char b) { return std::tolower(a) == std::tolower(b); });
	}

	GImageFile::GImageFile(GVector2u InResolution, PixelFormat InFormat, void* InPixels)
		: Resolution(InResolution), Format(InFormat), Pixels(InPixels)
	{
#if 0
		auto Count = Resolution.x * Resolution.y;
		if (!InPixels)
		{
			switch (InFormat)
			{
			case GImageFile::PixelFormat::PF_R8_UINT:
				Count *= 1;
				Pixels = (void*)(new GInt32[Count]);
				break;
			case GImageFile::PixelFormat::PF_R8G8B8_UINT:
				Count *= 3;
				Pixels = (void*)(new GInt32[Count]);
				break;
			case GImageFile::PixelFormat::PF_R32G32B32_FLOAT:
				Count *= 3;
				Pixels = (void*)(new GFloat[Count]);
				break;
			case GImageFile::PixelFormat::PF_R16G16B16_HALF:
				Count *= 1.5;
				Pixels = (void*)(new GFloat[Count]);
				break;
			case GImageFile::PixelFormat::PF_R8G8B8A8_UINT:
				Count *= 4;
				Pixels = (void*)(new GInt32[Count]);
				break;
			case GImageFile::PixelFormat::PF_R32G32B32A32_FLOAT:
				Count *= 4;
				Pixels = (void*)(new GFloat[Count]);
				break;
			case GImageFile::PixelFormat::PF_R16G16B16A16_HALF:
				Count *= 2;
				Pixels = (void*)(new GFloat[Count]);
				break;
			default:
				break;
			}
		}
#endif
	}

	GImageFile::GImageFile(GVector2u InResolution, GImageFile::PixelFormat InFormat, GUInt8 **InData, GInt32 **InLinesize)
		: Resolution(InResolution), Format(InFormat), Data(InData), Linesize(InLinesize)
	{

	}

	GImageFile::GImageFile(GVector2u InResolution, GImageFile::PixelFormat InFormat, GPolymorphicAllocator *InAllocator)
		: Resolution(InResolution), Format(InFormat), Allocator(InAllocator), Pixels(nullptr)
	{
		auto Count = Resolution.x * Resolution.y * NChannels();
		if (Allocator)
			Pixels = Allocator->allocate_bytes(Count);
	}

	GImageFile::~GImageFile()
	{
		if (Allocator)
		{
			auto Count = Resolution.x * Resolution.y * NChannels();
			Allocator->deallocate_bytes(Pixels, Count);
		}
		else
		{
			GInt32* P8;
			GFloat* P32;
			switch (Format)
			{
			case GImageFile::PixelFormat::PF_R8G8B8_UINT:
			case GImageFile::PixelFormat::PF_R8G8B8A8_UINT:
				P8 = (GInt32*)(Pixels);
				delete P8;
				break;
			case GImageFile::PixelFormat::PF_R32G32B32_FLOAT:
			case GImageFile::PixelFormat::PF_R32G32B32A32_FLOAT:
				P32 = (GFloat*)(Pixels);
				delete P32;
				break;
			case GImageFile::PixelFormat::PF_R16G16B16_HALF:
			case GImageFile::PixelFormat::PF_R16G16B16A16_HALF:
				P32 = (GFloat*)(Pixels);
				delete P32;
				break;
			default:
				break;
			}
		}
	}

	GUInt32 GImageFile::NChannels() const
	{
		GInt32 N = 0;
		switch (Format)
		{
		case GImageFile::PixelFormat::PF_R8_UINT:
			N = 1;
			break;
		case GImageFile::PixelFormat::PF_R8G8B8_UINT:
		case GImageFile::PixelFormat::PF_R16G16B16_HALF:
		case GImageFile::PixelFormat::PF_R32G32B32_FLOAT:
			N = 3;
			break;
		case GImageFile::PixelFormat::PF_R8G8B8A8_UINT:
		case GImageFile::PixelFormat::PF_R16G16B16A16_HALF:
		case GImageFile::PixelFormat::PF_R32G32B32A32_FLOAT:
			N = 4;
			break;
		case GImageFile::PixelFormat::PF_YUV420P:
			N = 3;
			break;
		default:
			break;
		}

		return N;
	}

	GImageFile::PixelFormat GImageFile::GetFormat() const
	{
		return Format;
	}

	GVector2u GImageFile::GetResolution() const
	{
		return Resolution;
	}

	GFloat GImageFile::GetChannel(GPoint2i P, GInt32 Channel, WrapMode WrapModeU, WrapMode WrapModeV) const
	{
		GFloat V;
		if (Pixels)
		{
			if (!RemapPixelCoords(&P, WrapModeU, WrapModeV))
				return 0;
			GInt32 Offset	= PixelOffset(P) + Channel;
			GUInt8* P8		= (GUInt8*)(Pixels);
			GUInt16* P16	= (GUInt16*)(Pixels);
			GFloat* P32		= (GFloat*)(Pixels);
			switch (Format)
			{
			case GImageFile::PixelFormat::PF_R8G8B8_UINT:
			case GImageFile::PixelFormat::PF_R8G8B8A8_UINT:
				V = P8[Offset];
				break;
			case GImageFile::PixelFormat::PF_R16G16B16_HALF:
			case GImageFile::PixelFormat::PF_R16G16B16A16_HALF:
				V = P8[Offset];
				break;
			case GImageFile::PixelFormat::PF_R32G32B32_FLOAT:
			case GImageFile::PixelFormat::PF_R32G32B32A32_FLOAT:
				V = P32[Offset];
				break;
			case GImageFile::PixelFormat::PF_YUV420P:
				V = Data[Channel][PixelOffset(P)];
			default:
				break;
			}
		}
		else if (Data)
		{
			V = GetChannel2(P, Channel, WrapModeU, WrapModeV);
		}
		return V;
	}

	GFloat GImageFile::GetChannel2(GPoint2i P, GInt32 Channel, WrapMode WrapModeU, WrapMode WrapModeV) const
	{
		GFloat V;
		if (!RemapPixelCoords(&P, WrapModeU, WrapModeV))
			return 0;
		GInt32 Offset	= PixelOffset2(P, Channel);
		V = Data[Channel][Offset];
		return V;
	}

	GBool GImageFile::RemapPixelCoords(GPoint2i* P, WrapMode WrapModeU, WrapMode WrapModeV) const
	{
		switch (WrapModeU)
		{
		case GImageFile::WrapMode::Black:
			break;
		case GImageFile::WrapMode::Clamp:
			P->x = Clamp(P->x, 0, Resolution.x - 1);
			break;
		case GImageFile::WrapMode::Repeat:
			P->x = Mod((GUInt32)P->x, Resolution.x);
			break;
		case GImageFile::WrapMode::OctahedralSphere:
			break;
		default:
			break;
		}
		switch (WrapModeV)
		{
		case GImageFile::WrapMode::Black:
			break;
		case GImageFile::WrapMode::Clamp:
			P->y = Clamp(P->y, 0, Resolution.x - 1);
			break;
		case GImageFile::WrapMode::Repeat:
			P->y = Mod((GUInt32)P->x, Resolution.y);
			break;
		case GImageFile::WrapMode::OctahedralSphere:
			break;
		default:
			break;
		}
		return true;
	}

	void GImageFile::SetChannel(GPoint2i p, int c, GFloat v)
	{
		if (Pixels)
		{
			GUInt8* P8 = (GUInt8*)(Pixels);
			GUInt16* P16 = (GUInt16*)(Pixels);
			GUInt32* P32 = (GUInt32*)(Pixels);
			switch (Format)
			{
			case GImageFile::PixelFormat::PF_R8G8B8_UINT:
			case GImageFile::PixelFormat::PF_R8G8B8A8_UINT:
				P8[PixelOffset(p) + c] = (GUInt8)v;
				break;
			case GImageFile::PixelFormat::PF_R16G16B16_HALF:
			case GImageFile::PixelFormat::PF_R16G16B16A16_HALF:
				P16[PixelOffset(p) + c] = v;
				break;
			case GImageFile::PixelFormat::PF_R32G32B32_FLOAT:
			case GImageFile::PixelFormat::PF_R32G32B32A32_FLOAT:
				P32[PixelOffset(p) + c] = v;
			default: break;
			}
		}
		else if (Data)
		{
			SetChannel2(p, c, v);
		}
	}

	void GImageFile::SetChannel2(GPoint2i P, int Channel, GFloat V)
	{
		Data[Channel][PixelOffset2(P, Channel)] = V;
	}

	GBool GImageFile::Write(std::string filename) const
	{
		if (HasExtension(filename, "png"))
			return WritePNG(filename);
		else if (HasExtension(filename, "jpg") || HasExtension(filename, "jpeg"))
			return WriteJPG(filename);
		else if (HasExtension(filename, "hdr"))
			return WriteHDR(filename);
		else if (HasExtension(filename, "tga"))
			return WriteTGA(filename);
		else if (HasExtension(filename, "bmp"))
			return WriteBMP(filename);
		else if (HasExtension(filename, "exr"))
			return WriteEXR(filename);
		else if (HasExtension(filename, "webp"))
			return WriteWEBP(filename);
		else if (HasExtension(filename, "gif"))
			return WriteGIF(filename);
		return false;
	}

	GUInt32 GImageFile::PixelOffset(GPoint2i p) const {
		 return NChannels() * (p.y * Resolution.x + p.x);
	}

	GUInt32 GImageFile::PixelOffset2(GPoint2i p, GInt32 Channel) const {
		GUInt32 Offset = 0;

		//Offset = p.y * Linesize[Channel] + p.x;
		switch (Format)
		{
		case GImageFile::PixelFormat::PF_R8G8B8_UINT:
		case GImageFile::PixelFormat::PF_R8G8B8A8_UINT:
			Offset = 3 * p.x;
			break;
		case GImageFile::PixelFormat::PF_R16G16B16_HALF:
		case GImageFile::PixelFormat::PF_R16G16B16A16_HALF:
			Offset = 6 * p.x;
			break;
		case GImageFile::PixelFormat::PF_R32G32B32_FLOAT:
		case GImageFile::PixelFormat::PF_R32G32B32A32_FLOAT:
			Offset = 12 * p.x;
			break;
		case GImageFile::PixelFormat::PF_YUV420P:
			Offset = p.x * 1;
		default:
			break;
		}
		Offset = p.y * Linesize[Channel][0] + p.x;
		return Offset;
	}

	GUInt32 GImageFile::StrideBytes() const
	{
		return Resolution.x * NChannels();
	}

	GImageFile* GImageFile::Read(std::string filename, GPolymorphicAllocator *Allocator)
	{
		if (HasExtension(filename, "png"))
			return ReadPNG(filename, Allocator);
		else if (HasExtension(filename, "jpg") || HasExtension(filename, "jpeg"))
			return ReadJPG(filename, Allocator);
		else if (HasExtension(filename, "hdr"))
			return ReadHDR(filename, Allocator);
		else if (HasExtension(filename, "tga"))
			return ReadTGA(filename, Allocator);
		else if (HasExtension(filename, "bmp"))
			return ReadBMP(filename, Allocator);
		else if (HasExtension(filename, "exr"))
			return ReadEXR(filename, Allocator);
		else if (HasExtension(filename, "webp"))
			return ReadWEBP(filename, Allocator);
		return nullptr;
	}

	GImageFile* GImageFile::ReadPNG(const std::string filename, GPolymorphicAllocator *Allocator)
	{
		GImageFile* image = nullptr;
		GInt32 width, height, channels;
		GUInt8* data = (GUInt8 *)stbi_load(filename.c_str(), &width, &height, &channels, 0);
		std::cout << "png channels " << channels << " " << width << " " << height << std::endl;
		if (data) {
			std::cout << "data " << data[0] << " " << data[1] << std::endl;
			std::vector<GUInt8> pixels;
			std::copy(data, data + (width * height * channels), std::back_inserter(pixels));

			switch (channels) {
			case 3:
				image = new GImageFile(GVector2u(width, height), PixelFormat::PF_R8G8B8_UINT, Allocator);
				std::copy(pixels.begin(), pixels.end(), (GUInt8*)image->Pixels);
				break;
			case 4:
				image = new GImageFile(GVector2u(width, height), PixelFormat::PF_R8G8B8A8_UINT, Allocator);
				std::copy(pixels.begin(), pixels.end(), (GUInt8*)image->Pixels);
				break;
			default:
				printf("%s: %d channel image unsupported.", filename.c_str(), channels);
			}
		}
		return image;
	}

	GImageFile* GImageFile::ReadJPG(const std::string filename, GPolymorphicAllocator *Allocator)
	{
		GImageFile* image = nullptr;
		GInt32 width, height, channels;
		GUInt8* data = stbi_load(filename.c_str(), &width, &height, &channels, 0);
		if (data) {
			std::vector<GUInt8> pixels;
			std::copy(data, data + width * height * channels / sizeof(unsigned char), std::back_inserter(pixels));

			switch (channels) {
			case 3:
				image = new GImageFile(GVector2u(width, height), PixelFormat::PF_R8G8B8_UINT, Allocator);
				std::copy(pixels.begin(), pixels.end(), (GUInt8*)image->Pixels);
				break;
			case 4:
				image = new GImageFile(GVector2u(width, height), PixelFormat::PF_R8G8B8A8_UINT, Allocator);
				std::copy(pixels.begin(), pixels.end(), (GUInt8*)image->Pixels);
				break;
			default:
				printf("%s: %d channel image unsupported.", filename.c_str(), channels);
			}
		}
		return image;
	}

	GImageFile* GImageFile::ReadTGA(const std::string filename, GPolymorphicAllocator *Allocator)
	{
		GImageFile* image = nullptr;
		GInt32 width, height, channels;
		GUInt8* data = stbi_load(filename.c_str(), &width, &height, &channels, 0);
		if (data) {
			std::vector<GUInt8> pixels;
			std::copy(data, data + width * height * channels / sizeof(unsigned char), std::back_inserter(pixels));

			switch (channels) {
			case 3:
				image = new GImageFile(GVector2u(width, height), PixelFormat::PF_R8G8B8_UINT, Allocator);
				std::copy(pixels.begin(), pixels.end(), (GUInt8*)image->Pixels);
				break;
			case 4:
				image = new GImageFile(GVector2u(width, height), PixelFormat::PF_R8G8B8A8_UINT, Allocator);
				std::copy(pixels.begin(), pixels.end(), (GUInt8*)image->Pixels);
				break;
			default:
				printf("%s: %d channel image unsupported.", filename.c_str(), channels);
			}
		}
		return image;
	}

	GImageFile* GImageFile::ReadBMP(const std::string filename, GPolymorphicAllocator *Allocator)
	{
		GImageFile* image = nullptr;
		GInt32 width, height, channels;
		GUInt8* data = stbi_load(filename.c_str(), &width, &height, &channels, 0);
		if (data) {
			std::vector<GUInt8> pixels;
			std::copy(data, data + width * height * channels / sizeof(unsigned char), std::back_inserter(pixels));

			switch (channels) {
			case 3:
				image = new GImageFile(GVector2u(width, height), PixelFormat::PF_R8G8B8_UINT, Allocator);
				std::copy(pixels.begin(), pixels.end(), (GUInt8*)image->Pixels);
				break;
			case 4:
				image = new GImageFile(GVector2u(width, height), PixelFormat::PF_R8G8B8A8_UINT, Allocator);
				std::copy(pixels.begin(), pixels.end(), (GUInt8*)image->Pixels);
				break;
			default:
				printf("%s: %d channel image unsupported.", filename.c_str(), channels);
			}
		}
		return image;
	}

	GImageFile* GImageFile::ReadHDR(const std::string filename, GPolymorphicAllocator *Allocator)
	{
		GImageFile* image = nullptr;
		GInt32 width, height, channels;
		GFloat* data = stbi_loadf(filename.c_str(), &width, &height, &channels, 0);
		if (data) {
			std::vector<GFloat> pixels;
			std::copy(data, data + width * height * channels / sizeof(unsigned char), std::back_inserter(pixels));

			switch (channels) {
			case 3:
				image = new GImageFile(GVector2u(width, height), PixelFormat::PF_R32G32B32_FLOAT, Allocator);
				std::copy(pixels.begin(), pixels.end(), (GInt32*)image->Pixels);
				break;
			case 4:
				image = new GImageFile(GVector2u(width, height), PixelFormat::PF_R32G32B32A32_FLOAT, Allocator);
				std::copy(pixels.begin(), pixels.end(), (GInt32*)image->Pixels);
				break;
			default:
				printf("%s: %d channel image unsupported.", filename.c_str(), channels);
			}
		}
		return image;
	}

	GImageFile* GImageFile::ReadEXR(const std::string filename, GPolymorphicAllocator *Allocator)
	{
		return nullptr;
	}

	static std::vector<GUInt8> readFile(const std::string& filename) {
		std::ifstream file(filename, std::ios::binary | std::ios::ate);
		if (!file.is_open()) return {};

		size_t size = file.tellg();
		file.seekg(0);
		std::vector<GUInt8> data(size);
		file.read(reinterpret_cast<char*>(data.data()), size);
		file.close();
		return data;
	}

	GImageFile* GImageFile::ReadWEBP(const std::string filename, GPolymorphicAllocator *Allocator)
	{
		GImageFile* image = nullptr;
		GInt32 width, height, channels;
		GUInt8* rgb_data = nullptr;
		// 读取文件数据
		std::vector<GUInt8> webp_data = readFile(filename);
		if (webp_data.empty()) {
			return {};
		}

		WebPBitstreamFeatures features;
		VP8StatusCode status = WebPGetFeatures(webp_data.data(), webp_data.size(), &features);
		//std::cout << "ReadWEBP features.has_alpha " << features.has_alpha << " " << features.width  << " " << features.height << std::endl;
		if (!features.has_alpha)
		{
			// 解码为 RGB
			rgb_data = WebPDecodeRGB(webp_data.data(), webp_data.size(), &width, &height);
			if (!rgb_data) {
				std::cerr << "Failed to decode WebP as RGB" << std::endl;
				return {};
			}

			/*
				拷贝到临时缓冲
			*/
			std::vector<GInt32> pixels;
			std::copy(rgb_data, rgb_data + width * height * 3, std::back_inserter(pixels));
			/*
				拷贝image内存
			*/
			image = new GImageFile(GVector2u(width, height), PixelFormat::PF_R8G8B8_UINT);
			std::copy(pixels.begin(), pixels.end(), (GInt32*)image->Pixels);
		}
		else
		{
			// 解码为 RGBA
			rgb_data = WebPDecodeRGBA(webp_data.data(), webp_data.size(), &width, &height);
			if (!rgb_data) {
				std::cerr << "Failed to decode WebP as RGB" << std::endl;
				return {};
			}

			/*
				拷贝到临时缓冲
			*/
			std::vector<GInt32> pixels;
			std::copy(rgb_data, rgb_data + width * height * 4, std::back_inserter(pixels));

			/*
				拷贝image内存
			*/
			image = new GImageFile(GVector2u(width, height), PixelFormat::PF_R8G8B8A8_UINT);
			std::copy(pixels.begin(), pixels.end(), (GInt32*)image->Pixels);
		}

		WebPFree(rgb_data);
		return image;
	}

	GImageFile* GImageFile::ReadGIF(const std::string name, GPolymorphicAllocator *Allocator)
	{
		GImageFile* image = nullptr;
		return image;
	}

	GBool GImageFile::WritePNG(std::string filename) const
	{
	#if 1
		std::unique_ptr<GUInt8[]> Pixel8 = std::make_unique<GUInt8[]>(NChannels() * Resolution.x * Resolution.y);
		for (GInt32 row = 0; row < Resolution.y; row++) {
			for (GInt32 col = 0; col < Resolution.x; col++) {
				for (GInt32 c = 0; c < NChannels(); ++c) {
					Pixel8[NChannels() * (row * Resolution.x + col) + c] = GetChannel({ col, row }, c);
				}
			}
		}

		stbi_write_png(filename.c_str(), Resolution.x, Resolution.y, NChannels(), Pixel8.get(), StrideBytes());

		return true;
	#else
		return fpng::fpng_encode_image_to_file(filename.c_str(), p8, resolution.x, Resolution.y, channelNameSize);
	#endif
	}

	GBool GImageFile::WriteJPG(std::string filename) const
	{
		std::unique_ptr<GUInt8[]> Pixel8 = std::make_unique<GUInt8[]>(NChannels() * Resolution.x * Resolution.y);
		for (GInt32 row = 0; row < Resolution.y; row++) {
			for (GInt32 col = 0; col < Resolution.x; col++) {
				for (GInt32 c = 0; c < NChannels(); ++c) {
					Pixel8[NChannels() * (row * Resolution.x + col) + c] = GetChannel({ col, row }, c);
				}
			}
		}
		stbi_write_jpg(filename.c_str(), Resolution.x, Resolution.y, NChannels(), Pixel8.get(), 100);
		return true;
	}

	GBool GImageFile::WriteTGA(std::string filename) const
	{
		std::unique_ptr<GUInt8[]> Pixel8 = std::make_unique<GUInt8[]>(NChannels() * Resolution.x * Resolution.y);
		for (GInt32 row = 0; row < Resolution.y; row++) {
			for (GInt32 col = 0; col < Resolution.x; col++) {
				for (GInt32 c = 0; c < NChannels(); ++c) {
					Pixel8[NChannels() * (row * Resolution.x + col) + c] = GetChannel({ col, row }, c);
				}
			}
		}
		stbi_write_tga(filename.c_str(), Resolution.x, Resolution.y, NChannels(), Pixel8.get());
		return true;
	}

	GBool GImageFile::WriteBMP(std::string filename) const
	{
		std::unique_ptr<GUInt8[]> Pixel8 = std::make_unique<GUInt8[]>(NChannels() * Resolution.x * Resolution.y);
		for (GInt32 row = 0; row < Resolution.y; row++) {
			for (GInt32 col = 0; col < Resolution.x; col++) {
				for (GInt32 c = 0; c < NChannels(); ++c) {
					Pixel8[NChannels() * (row * Resolution.x + col) + c] = GetChannel({ col, row }, c);
				}
			}
		}
		stbi_write_bmp(filename.c_str(), Resolution.x, Resolution.y, NChannels(), Pixel8.get());
		return true;
	}

	GBool GImageFile::WriteHDR(std::string filename) const
	{
		std::unique_ptr<GFloat []> Pixel32 = std::make_unique<GFloat[]>(NChannels() * Resolution.x * Resolution.y);
		for (GInt32 row = 0; row < Resolution.y; row++) {
			for (GInt32 col = 0; col < Resolution.x; col++) {
				for (GInt32 c = 0; c < NChannels(); ++c) {
					Pixel32[NChannels() * (row * Resolution.x + col) + c] = GetChannel({ col, row }, c);
				}
			}
		}
		stbi_write_hdr(filename.c_str(), Resolution.x, Resolution.y, NChannels(), Pixel32.get());
		return true;
	}

	GBool GImageFile::WriteEXR(std::string filename) const
	{
		Imf::Rgba* pixels = new Imf::Rgba[Resolution.x * Resolution.y];

		for (GInt32 row = 0; row < Resolution.y; row++) {
			for (GInt32 col = 0; col < Resolution.x; col++) {
				if (NChannels() > 0)
					pixels[(row * Resolution.x + col)].r = (GetChannel({ col, row }, 0));
				if (NChannels() > 1)
					pixels[(row * Resolution.x + col)].g = (GetChannel({ col, row }, 1));
				if (NChannels() > 2)
					pixels[(row * Resolution.x + col)].b = (GetChannel({ col, row }, 2));
				if (NChannels() > 3)
					pixels[(row * Resolution.x + col)].a = (GetChannel({ col, row }, 3));
				else pixels[(row * Resolution.x + col)].a = 1.0f;
			}
		}

		Imf::RgbaChannels chs;
		if (NChannels() == 4)
			chs = Imf::WRITE_RGBA;
		else
			chs = Imf::WRITE_RGB;
		chs = Imf::WRITE_RGBA;

		Imf::RgbaOutputFile file(filename.c_str(), Resolution.x, Resolution.y, chs);
		file.setFrameBuffer(pixels, 1, Resolution.x);
		file.writePixels(Resolution.y);

		delete[] pixels;
		return true;
	}
	/*
		std::unique_ptr<GFloat []> Pixel32 = std::make_unique<GFloat[]>(NChannels() * Resolution.x * Resolution.y);
		for (GInt32 row = 0; row < Resolution.y; row++) {
			for (GInt32 col = 0; col < Resolution.x; col++) {
				for (GInt32 c = 0; c < NChannels(); ++c) {
					Pixel32[NChannels() * (row * Resolution.x + col) + c] = GetChannel({ col, row }, c);
				}
			}
		}
		stbi_write_hdr(filename.c_str(), Resolution.x, Resolution.y, NChannels(), Pixel32.get());
		return true;
	*/
	GBool GImageFile::WriteWEBP(std::string filename) const
	{
		GUInt8* output = nullptr;
		size_t size = 0;
		if (4 == NChannels())
		{
			const GUInt8* rgba_data = (GUInt8*)Pixels;
			// 编码 RGBA 数据（支持透明度）
			size = WebPEncodeRGBA(rgba_data, Resolution.x, Resolution.y, Resolution.x * 4, 80.f, &output);
		}
		else
		{
			GUInt8* rgb_data = (GUInt8*)Pixels;
			// 编码 RGB 数据
			size = WebPEncodeRGB(rgb_data, Resolution.x, Resolution.y, Resolution.x * 3, 80.f , &output);
		}

		if (size == 0) {
			std::cerr << "WebP encoding failed" << std::endl;
			return false;
		}

		std::ofstream file(filename, std::ios::binary);
		if (!file.is_open()) {
			WebPFree(output);
			return false;
		}

		file.write(reinterpret_cast<char*>(output), size);
		file.close();
		WebPFree(output);
		return true;
	}

	GBool GImageFile::WriteGIF(std::string filename) const
	{
	#if 0
		GInt32 error = 0;
		GifFileType* gif = EGifOpenFileName(filename.c_str(), false, &error);
		if (!gif) {
			printf("Error creating GIF file: %s\n", GifErrorString(error));
			return 1;
		}

		GInt32 width  = Resolution.x;
		GInt32 height = Resolution.y;
		GInt32 colorMapSize = 256;

		// 创建颜色映射
		ColorMapObject* colorMap = GifMakeMapObject(colorMapSize, NULL);
		if (!colorMap) {
			printf("Error creating color map\n");
			EGifCloseFile(gif, &error);
			return 1;
		}

		// 填充颜色映射（这里创建一个简单的灰度映射）
		for (GInt32 i = 0; i < colorMapSize; i++) {
			colorMap->Colors[i].Red = i;
			colorMap->Colors[i].Green = i;
			colorMap->Colors[i].Blue = i;
		}

		// 设置 GIF 的全局颜色映射
		gif->SColorMap = colorMap;

		// 设置 GIF 屏幕描述符
		gif->SWidth  = width;
		gif->SHeight = height;
		gif->SColorResolution = 8;
		gif->SBackGroundColor = 0;
		gif->AspectByte = 0;

		// 分配图像数据（这里创建一个简单的渐变）
		GifByteType* pixels = (GifByteType*)malloc(width * height);
		for (GInt32 y = 0; y < height; y++) {
			for (GInt32 x = 0; x < width; x++) {
				GInt32 index = (x + y) % colorMapSize;
				pixels[y * width + x] = index;
			}
		}

		// 写入图像描述符
		if (EGifPutImageDesc(gif, 0, 0, width, height, false, NULL) != GIF_OK) {
			printf("Error writing image descriptor: %s\n", GifErrorString(gif->Error));
			free(pixels);
			GifFreeMapObject(colorMap);
			EGifCloseFile(gif, &error);
			return 1;
		}

		// 写入图像数据（按行写入）
		for (GInt32 i = 0; i < height; i++) {
			if (EGifPutLine(gif, pixels + i * width, width) != GIF_OK) {
				printf("Error writing image data: %s\n", GifErrorString(gif->Error));
				free(pixels);
				GifFreeMapObject(colorMap);
				EGifCloseFile(gif, &error);
				return 1;
			}
		}

		free(pixels);
		GifFreeMapObject(colorMap);
		EGifCloseFile(gif, &error);
	#endif
		return true;
	}

	GBool GImageFile::WriteSVG(std::string name) const
	{
		return true;
	}




	void GImageFile::DrawImage(GVector2u P, const GImageFile& Image)
	{
		GUInt8* Pixel8 = (GUInt8*)Pixels;
		for (GInt32 row = 0; row < Image.GetResolution().y; row++) {
			for (GInt32 col = 0; col < Image.GetResolution().x; col++) {
				for (GInt32 c = 0; c < NChannels(); ++c) {
					GInt32 row2 = P.y + row;
					GInt32 col2 = P.x + col;
					Pixel8[NChannels() * (row2 * Resolution.x + col2) + c] = Image.GetChannel({ col, row }, c);
				}
			}
		}
	}

	void GImageFile::DrawEllipse(GVector2u Rect)
	{

	}

	void GImageFile::DrawLine(const GVector2u& p1, const GVector2u& p2)
	{

	}

	void GImageFile::DrawLine(GInt32 x1, GInt32 y1, GInt32 x2, GInt32 y2)
	{

	}

	void GImageFile::DrawRect(const GVector2u& rectangle)
	{

	}

	void GImageFile::DrawText(const GVector2u& position, const std::string& text)
	{

	}
}
#endif