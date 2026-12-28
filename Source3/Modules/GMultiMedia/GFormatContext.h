#pragma once
#include <GCore/GExport.h>
#include <GCore/GObject.h>
#include <GMath/Types/BasicTypes.h>

#include "GStream.h"

extern "C" {
    #include <libavcodec/avcodec.h>
    #include <libavformat/avformat.h>
    #include <libavformat/avio.h>
    #include <libavdevice/avdevice.h>
    #include <libavfilter/avfilter.h>
}
using namespace GCore;
using namespace GMath;
namespace GMultiMedia
{
    class GPacket;
    class GEXPORT GFormatContext : public GObject
    {
    public:
        GFormatContext(GObject* Parent = nullptr);
        ~GFormatContext();
        AVFormatContext *GetHandle() const { return Handle; }

        int AllocOutputContext2(const AVOutputFormat *oformat, const char *format_name, const char *filename);
        int OpenInput(const char *url, const AVInputFormat *fmt, AVDictionary **options);
        void CloseInput();
        int FindBestStream(enum AVMediaType type,
                        int wanted_stream_nb,
                        int related_stream,
                        const struct AVCodec **decoder_ret,
                        int flags);
        int FormatFindStreamInfo(AVDictionary **options);
        void Free();
        int WriteHeader(AVDictionary **options);
        int WriteTrailer();
        unsigned int GetNBStreams();

        int InterleavedWriteFrame(AVPacket *pkt);
        /*
         * Write a packet to an output media file ensuring correct interleaving.
         */
        int InterleavedWriteFrame(GPacket *pkt);

        int AvioOpen(const char *url, int flags);
        int AvioClosep();

        /**
         * Print detailed information about the input or output format, such as
         * duration, bitrate, streams, container, programs, metadata, side data,
         * codec and time base.
         *
         * @param ic        the context to analyze
         * @param index     index of the stream to dump information about
         * @param url       the URL to print, such as source or destination file
         * @param is_output Select whether the specified context is an input(0) or output(1)
         */
        void DumpFormat(int index,
                            const char *url,
                            int is_output);

        GBool HasVideoCodec();
        GBool HasAudioCodec();

        GBool NeedGlobalHeader();

        int ReadFrame(AVPacket *pkt);

        int ReadFrame(GPacket *pkt);

        int GetDuration();

        GStream *NewStream();

        AVStream *GetStream(int Index) const;

        int SeekFrame(int stream_index, int64_t timestamp, int flags);

        int SeekFile(int stream_index, int64_t min_ts, int64_t ts, int64_t max_ts, int flags);
    private:
        AVFormatContext *Handle = nullptr;
    };
}

