#include <GMultiMedia/GPacket.h>

namespace GMultiMedia
{
    GPacket::GPacket(GObject* Parent) : GObject(Parent)
    {
        Alloc();
    }

    GPacket::~GPacket()
    {
        Free();
    }

    void GPacket::Alloc()
    {
        if (!Handle)
            Handle = av_packet_alloc();
    }

    void GPacket::Free()
    {
        av_packet_free(&Handle);
        Handle = nullptr;
    }

    void GPacket::RescaleTs(AVRational tb_src, AVRational tb_dst)
    {
        av_packet_rescale_ts(Handle, tb_src, tb_dst);
    }

    void GPacket::SetStreamIndex(int index)
    {
        Handle->stream_index = index;
    }

    int GPacket::GetStreamIndex() const
    {
        return Handle->stream_index;
    }

    void GPacket::Unref()
    {
        av_packet_unref(Handle);
    }

    void GPacket::SetPos(GInt64 Pos)
    {
        Handle->pos = Pos;
    }

    void GPacket::SetPts(GInt64 a)
    {
        Handle->pts = a;
    }

    GInt64 GPacket::GetPts() const
    {
        return Handle->pts;
    }

    void GPacket::SetDts(GInt64 a)
    {
        Handle->dts = a;
    }

    GInt64 GPacket::GetDts() const
    {
        return Handle->dts;
    }
}