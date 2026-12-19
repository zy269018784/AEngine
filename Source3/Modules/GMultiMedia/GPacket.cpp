#include <GMultiMedia/GPacket.h>

namespace GMultiMedia
{
    GPacket::GPacket(GObject* Parent) : GObject(Parent)
    {

    }

    GPacket::~GPacket()
    {

    }

    void GPacket::Alloc()
    {
        Handle = av_packet_alloc();
    }

    void GPacket::Free()
    {
        av_packet_free(&Handle);
    }

    void GPacket::RescaleTs(AVRational tb_src, AVRational tb_dst)
    {
        av_packet_rescale_ts(Handle, tb_src, tb_dst);
    }

    void GPacket::SetStreamIndex(int index)
    {
        Handle->stream_index = index;
    }
}