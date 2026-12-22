#include <GMultiMedia/GFormatContext.h>
#include <GMultiMedia/GPacket.h>

namespace GMultiMedia
{
    GFormatContext::GFormatContext(GObject* Parent) : GObject(Parent)
    {

    }

    GFormatContext::~GFormatContext()
    {

    }

    int GFormatContext::AllocOutputContext2(const AVOutputFormat *oformat, const char *format_name, const char *filename)
    {
        return avformat_alloc_output_context2(&Handle, NULL, NULL, filename);
    }

    void GFormatContext::Free()
    {
        avformat_free_context(Handle);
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

    int GFormatContext::InterleavedWriteFrame(AVPacket *pkt)
    {
        return av_interleaved_write_frame(Handle, pkt);
    }

    int GFormatContext::InterleavedWriteFrame(GPacket *pkt)
    {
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
}