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
}