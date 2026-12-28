#pragma once
#include <GCore/GExport.h>
#include <GCore/GObject.h>
#include <GMultiMedia/GFormatContext.h>
#include <GMultiMedia/GCodecContext.h>
#include <GMultiMedia/GStream.h>
#include <GMultiMedia/GDecoder.h>



using namespace GCore;
namespace GMultiMedia
{

    class GEXPORT GDeMuxer : public GObject
    {
    public:
        GDeMuxer(GObject* Parent = nullptr);
        ~GDeMuxer();
        //AVCodec *GetHandle() const { return Handle; }
        GFormatContext *GetFormatContext() const { return FormatContext; }
        int OpenInput(const char *url, const AVInputFormat *fmt, AVDictionary **options);
        void CloseInput();
        int FindBestStream(enum AVMediaType type,
                        int wanted_stream_nb,
                        int related_stream,
                        const struct AVCodec **decoder_ret,
                        int flags);
        int FormatFindStreamInfo(AVDictionary **options);

        int FindVideoStream();
        int FindAudioStream();

        int ReadFrame(AVPacket *pkt);
        int SeekFrame(int stream_index, int64_t timestamp, int flags);
        int SeekFile(int stream_index, int64_t min_ts, int64_t ts, int64_t max_ts, int flags);

        GDecoder *GetVideoDecoder() const { return VideoDecoder; };
        GDecoder *GetAudioDecoder() const { return AudioDecoder; };
        int GetVideoStreamIndex() const { return VideoStreamIndex; };
        int GetAudioStreamIndex() const { return AudioStreamIndex; };

        void DumpFormat(int index, const char *url, int is_output);

        AVStream *GetStream(int Index) const;
    private:
        //AVCodec *Handle;
        GFormatContext * FormatContext = nullptr;
        //GStream *VideoStream = nullptr;
        //GStream *AudioStream = nullptr;
        GDecoder *VideoDecoder = nullptr;
        GDecoder *AudioDecoder = nullptr;
        int VideoStreamIndex = 0;
        int AudioStreamIndex = 0;
    };
}

