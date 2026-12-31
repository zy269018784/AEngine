#include <GMultiMedia/GDecoder.h>
#include <GMultiMedia/GFrame.h>


namespace GMultiMedia
{
    GDecoder::GDecoder(enum AVCodecID InCodecID, GObject* Parent)
        : CodecID(InCodecID), GObject(Parent)
    {
        Codec = new GCodec();
        Codec->FindDecoder(CodecID);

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

    int GDecoder::DecodeOnePacket(GPacket *pkt, DecodedDataHandle Callback)
    {
        int ret = 0;

        // submit the packet to the decoder
        ret = CodecContext->SendPacket(pkt);
        if (ret < 0) {
            // fprintf(stderr, "Error submitting a packet for decoding (%s)\n", av_err2str(ret));
            return ret;
        }

        ret = CodecContext->ReceiveFrame(Frame);
        if (ret < 0) {
            // those two return values are special and mean there is no output
            // frame available, but there were no errors during decoding
            if (ret == AVERROR_EOF || ret == AVERROR(EAGAIN))
                return 0;

            //fprintf(stderr, "Error during decoding (%s)\n", av_err2str(ret));
            return ret;
        }

        return ret;
    }

    int GDecoder::DecodePacket2(GPacket *pkt, DecodedDataHandle Callback)
    {
        int ret = 0;
        printf("debug 1\n");
        // submit the packet to the decoder
        ret = SendPacket(pkt);
        if (ret < 0) {
             fprintf(stderr, "Error submitting a packet for decoding (%d)\n", ret);
            return ret;
        }

        // get all the available frames from the decoder
        while (ret >= 0) {
            printf("debug 2\n");
            // ret = avcodec_receive_frame(Encoder->GetCodecContext()->GetHandle(), frame->GetHandle());
            ret = ReceiveFrame(GetFrame());
            if (ret < 0) {
                // those two return values are special and mean there is no output
                // frame available, but there were no errors during decoding
                if (ret == AVERROR_EOF || ret == AVERROR(EAGAIN))
                    return 0;

                fprintf(stderr, "Error during decoding (%d)\n", ret);
                return ret;
            }
            printf("debug 3\n");
            /*
             * 调用回调, 处理解码后的frame
             */
            ret = Callback(GetFrame());
            printf("debug 4\n");

            av_frame_unref(GetFrame()->GetHandle());
        }

        return ret;
    }

    int GDecoder::DecodePacket(GPacket *pkt, DecodedDataHandle Callback)
    {
        int ret = 0;

        // submit the packet to the decoder
        ret = SendPacket(pkt);
        if (ret < 0) {
            return ret;
        }

        // get all the available frames from the decoder
        while (ret >= 0) {
            ret = ReceiveFrame(GetFrame());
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
       //     printf("call back TYPE = %d\n", CodecContext->GetHandle()->codec->type);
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

    void GDecoder::SetWidth(int Width)
    {
        return CodecContext->SetWidth(Width);
    }

    int GDecoder::GetWidth() const
    {
        return CodecContext->GetWidth();
    }

    void GDecoder::SetHeight(int Height)
    {
        return CodecContext->SetHeight(Height);
    }

    int GDecoder::GetHeight() const
    {
        return CodecContext->GetHeight();
    }

    void GDecoder::SetCodecID( enum AVCodecID codec_id)
    {
        return CodecContext->SetCodecID(codec_id);
    }

    enum AVCodecID GDecoder::GetCodecID() const
    {
        return CodecContext->GetCodecID();
    }

    void GDecoder::SetMaxBFrames(int Count)
    {
        return CodecContext->SetMaxBFrames(Count);
    }

    int GDecoder::GetMaxBFrames() const
    {
        return CodecContext->GetMaxBFrames();
    }

    void GDecoder::SetMaxBDecision(int Count)
    {
        return CodecContext->SetMaxBDecision(Count);
    }

    int GDecoder::GetMaxBDecision() const
    {
        return CodecContext->GetMaxBDecision();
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

    void GDecoder::SetFrameRate(int FrameRate)
    {
        return CodecContext->SetFrameRate(FrameRate);
    }

    AVRational GDecoder::GetFrameRate() const
    {
        return CodecContext->GetFrameRate();
    }

    void GDecoder::SetSampleRate(int Rate)
    {
        return CodecContext->SetSampleRate(Rate);
    }

    int GDecoder::GetSampleRate() const
    {
        return CodecContext->GetSampleRate();
    }

    void GDecoder::SetPixelFormat(AVPixelFormat Format)
    {
        return CodecContext->SetPixelFormat(Format);
    }

    AVPixelFormat GDecoder::GetPixelFormat() const
    {
        return CodecContext->GetPixelFormat();
    }

    void GDecoder::SetSampleFormat(AVSampleFormat Format)
    {
        return CodecContext->SetSampleFormat(Format);
    }

    AVSampleFormat GDecoder::GetSampleFormat() const
    {
        return CodecContext->GetSampleFormat();
    }

    void GDecoder::SetFrameSize(int FrameSize)
    {
        return CodecContext->SetFrameSize(FrameSize);
    }

    int GDecoder::GetFrameSize() const
    {
        return CodecContext->GetFrameSize();
    }

    void GDecoder::SetBitRate(int BitRate)
    {
        return CodecContext->SetBitRate(BitRate);
    }

    int GDecoder::GetBitRate() const
    {
        return CodecContext->GetBitRate();
    }

    void GDecoder::SetGopSize(int Size)
    {
        return CodecContext->SetGopSize(Size);
    }

    int GDecoder::GetGopSize() const
    {
        return CodecContext->GetGopSize();
    }

    int GDecoder::ChannelLayoutCopy(const AVChannelLayout *src)
    {
        return CodecContext->ChannelLayoutCopy(src);
    }

    AVChannelLayout *GDecoder::GetChannelLayout() const
    {
        return CodecContext->GetChannelLayout();
    }

    int GDecoder::GetSupportedConfig(const AVCodec *codec, enum AVCodecConfig config,
                        unsigned flags, const void **out_configs,
                        int *out_num_configs)
    {
        return CodecContext->GetSupportedConfig(codec, config, flags, out_configs, out_num_configs);
    }

    int GDecoder::CodecParametersToContext(const struct AVCodecParameters *par)
    {
        return CodecContext->CodecParametersToContext(par);
    }

    int GDecoder::SendFrame(const AVFrame *Frame)
    {
        return CodecContext->SendFrame(Frame);
    }

    int GDecoder::SendFrame(const GFrame *Frame)
    {
        return CodecContext->SendFrame(Frame);
    }

    int GDecoder::ReceivePacket(AVPacket *Pkt)
    {
        return CodecContext->ReceivePacket(Pkt);
    }

    int GDecoder::ReceivePacket(GPacket *Pkt)
    {
        return CodecContext->ReceivePacket(Pkt);
    }

    int GDecoder::SendPacket(const AVPacket *Packet)
    {
        return CodecContext->SendPacket(Packet);
    }

    int GDecoder::SendPacket(const GPacket *Packet)
    {
        const AVPacket *Packet1 = nullptr;
        if (Packet)
            Packet1 = Packet->GetHandle();
        return CodecContext->SendPacket(Packet1);
    }

    int GDecoder::ReceiveFrame(AVFrame *frame)
    {
        return CodecContext->ReceiveFrame(frame);
    }

    int GDecoder::ReceiveFrame(GFrame *frame)
    {
        return CodecContext->ReceiveFrame(frame);
    }
}
