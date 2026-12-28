#include <GMultiMedia/GFormatContext.h>
#include <GMultiMedia/GPacket.h>

namespace GMultiMedia
{
    GFormatContext::GFormatContext(GObject* Parent) : GObject(Parent)
    {

    }

    GFormatContext::~GFormatContext()
    {
        FreeContext();
    }

    int GFormatContext::AllocOutputContext2(const AVOutputFormat *oformat, const char *format_name, const char *filename)
    {
        return avformat_alloc_output_context2(&Handle, oformat, format_name, filename);
    }

    void GFormatContext::FreeContext()
    {
        avformat_free_context(Handle);
        Handle = nullptr;
    }

    void GFormatContext::Free()
    {
        avformat_free_context(Handle);
        Handle = nullptr;
    }


    int GFormatContext::OpenInput(const char *url, const AVInputFormat *fmt, AVDictionary **options)
    {
        return avformat_open_input(&Handle, url, fmt, options);
    }

    void GFormatContext::CloseInput()
    {
        avformat_close_input(&Handle);
    }

    int GFormatContext::FindBestStream(enum AVMediaType type,
                        int wanted_stream_nb,
                        int related_stream,
                        const struct AVCodec **decoder_ret,
                        int flags)
    {
        return av_find_best_stream(Handle, type, wanted_stream_nb, related_stream, decoder_ret, flags);
    }

    int GFormatContext::FormatFindStreamInfo(AVDictionary **options)
    {
        return avformat_find_stream_info(Handle, options);
    }

    int GFormatContext::QueryCodec(enum AVCodecID codec_id,  int std_compliance)
    {
        return avformat_query_codec(Handle->oformat, codec_id, std_compliance);
    }

    int GFormatContext::WriteHeader(AVDictionary **options)
    {
        return avformat_write_header(Handle, options);
    }

    int GFormatContext::WriteTrailer()
    {
        return av_write_trailer(Handle);
    }

    unsigned int GFormatContext::GetNBStreams()
    {
        return Handle->nb_streams;
    }
#if 0
    int GFormatContext::InterleavedWriteFrame(AVPacket *pkt)
    {
        return av_interleaved_write_frame(Handle, pkt);
    }
#endif
    int GFormatContext::InterleavedWriteFrame(GPacket *pkt)
    {
        if (!pkt)
            return av_interleaved_write_frame(Handle, nullptr);
        return av_interleaved_write_frame(Handle, pkt->GetHandle());
    }

    int GFormatContext::AvioOpen(const char *url, int flags)
    {
        return avio_open(&Handle->pb, url, flags);
    }

    int GFormatContext::AvioClosep()
    {
        return avio_closep(&Handle->pb);
    }

    void GFormatContext::DumpFormat(int index, const char *url, int is_output)
    {
        return av_dump_format(Handle, index, url, is_output);
    }

    GBool GFormatContext::HasVideoCodec()
    {
        if (Handle->oformat->video_codec != AV_CODEC_ID_NONE)
            return true;
        return false;
    }

    GBool GFormatContext::HasAudioCodec()
    {
        if (Handle->oformat->audio_codec != AV_CODEC_ID_NONE)
            return true;
        return false;
    }

    GBool GFormatContext::NeedGlobalHeader()
    {
        if (Handle->oformat->flags & AVFMT_GLOBALHEADER)
            return true;
        return false;
    }
#if 0
    int GFormatContext::ReadFrame(AVPacket *pkt)
    {
        return av_read_frame(Handle, pkt);
    }
#endif
    int GFormatContext::ReadFrame(GPacket *pkt)
    {
        if (!pkt)
            return -1;
        return av_read_frame(Handle, pkt->GetHandle());
    }

    int GFormatContext::GetDuration()
    {
        return Handle->duration;
    }

    GStream *GFormatContext::NewStream()
    {
        GStream *Stream = new GStream();

        Stream->NewStream(this);

        return Stream;
    }

    AVStream *GFormatContext::GetStream(int Index) const
    {
        return Handle->streams[Index];
    }

    int GFormatContext::SeekFrame(int stream_index, int64_t timestamp, int flags)
    {
        return av_seek_frame(Handle, stream_index, timestamp, flags);
    }

    int GFormatContext::SeekFile(int stream_index, int64_t min_ts, int64_t ts, int64_t max_ts, int flags)
    {
        return avformat_seek_file(Handle, stream_index, min_ts, ts, max_ts, flags);
    }
}