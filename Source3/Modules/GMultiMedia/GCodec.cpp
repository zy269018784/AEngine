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

    void GCodec::FindDecoderByName(GString Name)
    {
        Handle = avcodec_find_decoder_by_name(Name.ConstStr());
    }

    int GCodec::FindEncoder(enum AVCodecID id)
    {
        Handle = avcodec_find_encoder(id);
        if (!Handle)
            return -1;
        return 0;
    }

    int GCodec::FindDecoder(enum AVCodecID id)
    {
        Handle = avcodec_find_decoder(id);
        if (!Handle)
            return -1;
        return 0;
    }

}