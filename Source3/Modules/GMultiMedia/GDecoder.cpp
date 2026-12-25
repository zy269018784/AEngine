#include <GMultiMedia/GDecoder.h>

#include "GFrame.h"

namespace GMultiMedia
{
    GDecoder::GDecoder(GObject* Parent) : GObject(Parent)
    {

    }

    GDecoder::~GDecoder()
    {

    }

    void GDecoder::FindEncoderByName(GString Name)
    {
        Handle = avcodec_find_encoder_by_name(Name.ConstStr());
    }

    int GDecoder::FindEncoder(enum AVCodecID id)
    {
        Handle = avcodec_find_encoder(id);
        if (!Handle)
            return -1;
        return 0;
    }

    int GDecoder::DecodePacket(GPacket *pkt, EncodedDataHandle Callback)
    {
        int ret = 0;

        // submit the packet to the decoder
        ret = CodecContext->SendPacket(pkt);
        if (ret < 0) {
            // fprintf(stderr, "Error submitting a packet for decoding (%s)\n", av_err2str(ret));
            return ret;
        }
        GFrame *frame = nullptr;
        // get all the available frames from the decoder
        while (ret >= 0) {
            ret = CodecContext->ReceiveFrame(frame);
            if (ret < 0) {
                // those two return values are special and mean there is no output
                // frame available, but there were no errors during decoding
                if (ret == AVERROR_EOF || ret == AVERROR(EAGAIN))
                    return 0;

                //fprintf(stderr, "Error during decoding (%s)\n", av_err2str(ret));
                return ret;
            }
            /*
             * 调用回调, 处理解码后的frame
             */
            ret = Callback(frame);

            av_frame_unref(frame->GetHandle());
        }

        return ret;
    }
}
