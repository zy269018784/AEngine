#include <GMultiMedia/GCodec.h>

namespace GMultiMedia
{
    GCodec::GCodec(GObject* Parent) : GObject(Parent)
    {

    }

    GCodec::~GCodec()
    {

    }

    void GCodec::FindEncoderByName(GString Name)
    {
        Handle = avcodec_find_encoder_by_name(Name.ConstStr());
    }
}