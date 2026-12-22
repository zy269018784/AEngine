#include <GMultiMedia/GFrame.h>
#include <GCore/Util/BitOps.h>

namespace GMultiMedia
{
    GFrame::GFrame(GObject* Parent) : GObject(Parent)
    {

    }

    GFrame::~GFrame()
    {

    }


    void GFrame::Alloc()
    {
        Handle = av_frame_alloc();
    }

    void GFrame::Free()
    {
        av_frame_free(&Handle);
    }

    std::array<int, AV_NUM_DATA_POINTERS> GFrame::GetLineSize()
    {
        std::array<int, AV_NUM_DATA_POINTERS> ls{};
        if (Handle) {                       // frame_ 是 GFrame 持有的 AVFrame*
            for (int i = 0; i < AV_NUM_DATA_POINTERS; ++i)
                ls[i] = Handle->linesize[i];
        }
        return ls;
    }

    void GFrame::SetWidth(int Width)
    {
        Handle->width = Width;
    }

    void GFrame::SetHeight(int Height)
    {
        Handle->height = Height;
    }

    void GFrame::SetSampleFormat(AVSampleFormat PixelFormat)
    {
        Handle->format = PixelFormat;
    }

    void GFrame::SetPixelFormat(AVPixelFormat PixelFormat)
    {
        Handle->format = PixelFormat;
    }

    void GFrame::SetSampleRate(int Rate)
    {
        Handle->sample_rate = Rate;
    }

    void GFrame::SetNBSamples(int NBSamples)
    {
        Handle->nb_samples = NBSamples;
    }

    int GFrame::GetNBSamples()
    {
        return Handle->nb_samples;
    }

    int GFrame::GetBuffer(int Align)
    {
        return av_frame_get_buffer(Handle, Align);
    }

    void GFrame::SetYUV(int Row, int Col, std::uint8_t Y, std::uint8_t U, std::uint8_t V)
    {
        Handle->data[0][Row * Handle->linesize[0] + Col] = Y;
        Handle->data[1][Row * Handle->linesize[1] + Col] = U;
        Handle->data[2][Row * Handle->linesize[2] + Col] = V;
    }

    void GFrame::SetRGB(int Row, int Col, std::uint8_t R, std::uint8_t G, std::uint8_t B)
    {
        Handle->data[0][Row * Handle->linesize[0] + Col] = R;
        Handle->data[1][Row * Handle->linesize[1] + Col] = G;
        Handle->data[2][Row * Handle->linesize[2] + Col] = B;
    }

    int GFrame::GetBuffer()
    {
        /*
         * @warning: if frame already has been allocated, calling this function will
         *           leak memory. In addition, undefined behavior can occur in certain
         *           cases.
         */
        /*
         * ffmpeg文档说了二次调用会内存泄露
         * 防止二次调用av_frame_get_buffer, 造成内存泄露.
         */
        if (BitTest(Flags, static_cast<int>(GFrame::FlagBits::BufferAllocated)))
            return 0;
        BitSet(Flags, static_cast<int>(GFrame::FlagBits::BufferAllocated));
        return av_frame_get_buffer(Handle, 0);
    }

    int GFrame::ChannelLayoutCopy(const AVChannelLayout *src)
    {
        return av_channel_layout_copy(&Handle->ch_layout, src);
    }

    int GFrame::MakeWritable()
    {
        return av_frame_make_writable(Handle);
    }

    void GFrame::SetChannel(int x, int y, int Channel, int Value)
    {
        Handle->data[Channel][y * Handle->linesize[Channel] + x] = Value;
    }

    void GFrame::SetPTS(GInt64 pts)
    {
        Handle->pts = pts;
    }
}