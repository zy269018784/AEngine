#include <GMultiMedia/GFormatContext.h>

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
}