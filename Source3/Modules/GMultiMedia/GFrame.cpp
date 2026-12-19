#include <GMultiMedia/GFrame.h>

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

    void GFrame::SetWidth(int Width)
    {
        Handle->width = Width;
    }

    void GFrame::SetHeight(int Height)
    {
        Handle->height = Height;
    }

    void GFrame::SetPixelFormat(AVPixelFormat PixelFormat)
    {
        Handle->format = PixelFormat;
    }

    void GFrame::MakeWritable()
    {
        av_frame_make_writable(Handle);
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
}