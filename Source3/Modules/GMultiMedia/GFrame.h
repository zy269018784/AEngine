#pragma once
#include <GCore/GExport.h>
#include <GCore/GObject.h>
#include <GMath/Types/GTypeDeclaration.h>
extern "C" {
    #include <libavcodec/avcodec.h>
    #include <libavformat/avformat.h>
    #include <libavformat/avio.h>
    #include <libavdevice/avdevice.h>
    #include <libavfilter/avfilter.h>
}
#include <array>
using namespace GCore;
using namespace GMath;
namespace GMultiMedia
{
    class GEXPORT GFrame : public GObject
    {
    public:
        GFrame(GObject* Parent = nullptr);
        ~GFrame();
        AVFrame *GetHandle() const { return Handle; }
        std::array<int, AV_NUM_DATA_POINTERS> GetLineSize();
        void Alloc();
        void Free();
        void SetWidth(int Width);
        void SetHeight(int Height);
        void SetSampleFormat(AVSampleFormat PixelFormat);
        void SetPixelFormat(AVPixelFormat PixelFormat);
        void SetSampleRate(int Rate);
        void SetNBSamples(int NBSamples);
        int GetNBSamples();
        int GetBuffer(int Align);
        void SetYUV(int Row, int Col, std::uint8_t Y, std::uint8_t U, std::uint8_t V);
        void SetRGB(int Row, int Col, std::uint8_t R, std::uint8_t G, std::uint8_t B);
        int GetBuffer();
        int ChannelLayoutCopy(const AVChannelLayout *src);
        int MakeWritable();
        void SetChannel(int x, int y, int Channel, int Value);
        void SetPTS(GInt64 pts);

        GUInt8 *GetData();
    private:
        AVFrame *Handle;
    };
}

