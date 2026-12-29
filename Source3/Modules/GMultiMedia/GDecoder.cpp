#include <GMultiMedia/GDecoder.h>
#include <GMultiMedia/GFrame.h>


namespace GMultiMedia
{
    GDecoder::GDecoder(enum AVCodecID InCodecID, GObject* Parent)
        : CodecID(InCodecID), GObject(Parent)
    {
        Codec = new GCodec();
        Codec->FindEncoder(CodecID);

        CodecContext = new GCodecContext();
        CodecContext->Alloc(Codec);

        Frame = new GFrame();
        Frame->Alloc();
    }

    GDecoder::~GDecoder()
    {
        delete CodecContext;
        delete Codec;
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

    int GDecoder::DecodePacket(GPacket *pkt, DecodedDataHandle Callback)
    {
        int ret = 0;

        // submit the packet to the decoder
        ret = CodecContext->SendPacket(pkt);
        if (ret < 0) {
            // fprintf(stderr, "Error submitting a packet for decoding (%s)\n", av_err2str(ret));
            return ret;
        }

        // get all the available frames from the decoder
        while (ret >= 0) {
            ret = CodecContext->ReceiveFrame(Frame);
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
            ret = Callback(Frame);

            av_frame_unref(Frame->GetHandle());
        }

        return ret;
    }

    int GDecoder::CodecOpen2(AVDictionary **options)
    {
        return CodecContext->CodecOpen2(Codec, options);
    }

    int GDecoder::CodecOpen2()
    {
        int ret = 0;
        AVDictionary *opt_arg = nullptr;
        AVDictionary *opt = nullptr;
        av_dict_copy(&opt, opt_arg, 0);
        ret = CodecContext->CodecOpen2(Codec, &opt);
        av_dict_free(&opt);
        return ret;
    }

    void GDecoder::SetTimeBase(int TimeBase)
    {
        CodecContext->SetTimeBase(TimeBase);
    }

    void GDecoder::SetTimeBase(AVRational TimeBase)
    {
        CodecContext->SetTimeBase(TimeBase);
    }

    AVRational GDecoder::GetTimeBase()
    {
        return CodecContext->GetTimeBase();
    }

    AVRational GDecoder::GetFrameRate()
    {
        return CodecContext->GetFrameRate();
    }

    int GDecoder::CodecParametersToContext(const struct AVCodecParameters *par)
    {
        return CodecContext->CodecParametersToContext(par);
    }
}
