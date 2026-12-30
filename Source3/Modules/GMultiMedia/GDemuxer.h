#pragma once
#include <GCore/GExport.h>
#include <GCore/GObject.h>
#include <GCore/Container/GVector.h>
#include <GCore/Container/GMap.h>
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
        GFormatContext *GetFormatContext() const { return FormatContext; }
    public:
        /*
         * FFmpeg Wrapper
         */
        /**
         * Open an input stream and read the header. The codecs are not opened.
         * The stream must be closed with avformat_close_input().
         *
         * @param url      URL of the stream to open.
         * @param fmt      If non-NULL, this parameter forces a specific input format.
         *                 Otherwise the format is autodetected.
         * @param options  A dictionary filled with AVFormatContext and demuxer-private
         *                 options.
         *                 On return this parameter will be destroyed and replaced with
         *                 a dict containing options that were not found. May be NULL.
         *
         * @return 0 on success; on failure: frees ps, sets its pointer to NULL,
         *         and returns a negative AVERROR.
         *
         * @note If you want to use custom IO, preallocate the format context and set its pb field.
         */
        int OpenInput(const char *url, const AVInputFormat *fmt, AVDictionary **options);

        /**
         * Close an opened input AVFormatContext. Free it and all its contents
         * and set *s to NULL.
         */
        void CloseInput();
        /**
         * Find the "best" stream in the file.
         * The best stream is determined according to various heuristics as the most
         * likely to be what the user expects.
         * If the decoder parameter is non-NULL, av_find_best_stream will find the
         * default decoder for the stream's codec; streams for which no decoder can
         * be found are ignored.
         *
         * @param ic                media file handle
         * @param type              stream type: video, audio, subtitles, etc.
         * @param wanted_stream_nb  user-requested stream number,
         *                          or -1 for automatic selection
         * @param related_stream    try to find a stream related (eg. in the same
         *                          program) to this one, or -1 if none
         * @param decoder_ret       if non-NULL, returns the decoder for the
         *                          selected stream
         * @param flags             flags; none are currently defined
         *
         * @return  the non-negative stream number in case of success,
         *          AVERROR_STREAM_NOT_FOUND if no stream with the requested type
         *          could be found,
         *          AVERROR_DECODER_NOT_FOUND if streams were found but no decoder
         *
         * @note  If av_find_best_stream returns successfully and decoder_ret is not
         *        NULL, then *decoder_ret is guaranteed to be set to a valid AVCodec.
         */
        int FindBestStream(enum AVMediaType type,
                        int wanted_stream_nb,
                        int related_stream,
                        const struct AVCodec **decoder_ret,
                        int flags);

        /**
         * Read packets of a media file to get stream information. This
         * is useful for file formats with no headers such as MPEG. This
         * function also computes the real framerate in case of MPEG-2 repeat
         * frame mode.
         * The logical file position is not changed by this function;
         * examined packets may be buffered for later processing.
         *
         * @param ic media file handle
         * @param options  If non-NULL, an ic.nb_streams long array of pointers to
         *                 dictionaries, where i-th member contains options for
         *                 codec corresponding to i-th stream.
         *                 On return each dictionary will be filled with options that were not found.
         * @return >=0 if OK, AVERROR_xxx on error
         *
         * @note this function isn't guaranteed to open all the codecs, so
         *       options being non-empty at return is a perfectly normal behavior.
         *
         * @todo Let the user decide somehow what information is needed so that
         *       we do not waste time getting stuff the user does not need.
         */
        int FormatFindStreamInfo(AVDictionary **options);

        /**
         * 获取流数量。
         */
        unsigned int GetNBStreams() const;
        /**
         * Return the next frame of a stream.
         * This function returns what is stored in the file, and does not validate
         * that what is there are valid frames for the decoder. It will split what is
         * stored in the file into frames and return one for each call. It will not
         * omit invalid data between valid frames so as to give the decoder the maximum
         * information possible for decoding.
         *
         * On success, the returned packet is reference-counted (pkt->buf is set) and
         * valid indefinitely. The packet must be freed with av_packet_unref() when
         * it is no longer needed. For video, the packet contains exactly one frame.
         * For audio, it contains an integer number of frames if each frame has
         * a known fixed size (e.g. PCM or ADPCM data). If the audio frames have
         * a variable size (e.g. MPEG audio), then it contains one frame.
         *
         * pkt->pts, pkt->dts and pkt->duration are always set to correct
         * values in AVStream.time_base units (and guessed if the format cannot
         * provide them). pkt->pts can be AV_NOPTS_VALUE if the video format
         * has B-frames, so it is better to rely on pkt->dts if you do not
         * decompress the payload.
         *
         * @return 0 if OK, < 0 on error or end of file. On error, pkt will be blank
         *         (as if it came from av_packet_alloc()).
         *
         * @note pkt will be initialized, so it may be uninitialized, but it must not
         *       contain data that needs to be freed.
         */
        int ReadFrame(GPacket *pkt);
        /**
         * Seek to the keyframe at timestamp.
         * 'timestamp' in 'stream_index'.
         *
         * @param s            media file handle
         * @param stream_index If stream_index is (-1), a default stream is selected,
         *                     and timestamp is automatically converted from
         *                     AV_TIME_BASE units to the stream specific time_base.
         * @param timestamp    Timestamp in AVStream.time_base units or, if no stream
         *                     is specified, in AV_TIME_BASE units.
         * @param flags        flags which select direction and seeking mode
         *
         * @return >= 0 on success
         */
        int SeekFrame(int stream_index, int64_t timestamp, int flags);
        /**
         * Seek to timestamp ts.
         * Seeking will be done so that the point from which all active streams
         * can be presented successfully will be closest to ts and within min/max_ts.
         * Active streams are all streams that have AVStream.discard < AVDISCARD_ALL.
         *
         * If flags contain AVSEEK_FLAG_BYTE, then all timestamps are in bytes and
         * are the file position (this may not be supported by all demuxers).
         * If flags contain AVSEEK_FLAG_FRAME, then all timestamps are in frames
         * in the stream with stream_index (this may not be supported by all demuxers).
         * Otherwise all timestamps are in units of the stream selected by stream_index
         * or if stream_index is -1, in AV_TIME_BASE units.
         * If flags contain AVSEEK_FLAG_ANY, then non-keyframes are treated as
         * keyframes (this may not be supported by all demuxers).
         * If flags contain AVSEEK_FLAG_BACKWARD, it is ignored.
         *
         * @param s            media file handle
         * @param stream_index index of the stream which is used as time base reference
         * @param min_ts       smallest acceptable timestamp
         * @param ts           target timestamp
         * @param max_ts       largest acceptable timestamp
         * @param flags        flags
         * @return >=0 on success, error code otherwise
         *
         * @note This is part of the new seek API which is still under construction.
         */
        int SeekFile(int stream_index, int64_t min_ts, int64_t ts, int64_t max_ts, int flags);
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
        void DumpFormat(int index, const char *url, int is_output);
    public:
        int FindVideoStream();
        int FindAudioStream();



        GDecoder *GetVideoDecoder() const { return VideoDecoder; };
        GDecoder *GetAudioDecoder() const { return AudioDecoder; };
        int GetVideoStreamIndex() const { return VideoStreamIndex; };
        int GetAudioStreamIndex() const { return AudioStreamIndex; };



        AVStream *GetStream(int Index) const;

        int AddVideoDecoder();
        int AddAudioDecoder();
        GDecoder *GetVideoDecoder(int StreamIndex) const;
        GDecoder *GetAudioDecoder(int StreamIndex) const;
        GDecoder *GetDecoder(int StreamIndex) const;
       // int AddDecoder();
    private:
        //AVCodec *Handle;
        GFormatContext * FormatContext = nullptr;
        //GStream *VideoStream = nullptr;
        //GStream *AudioStream = nullptr;
        GDecoder *VideoDecoder = nullptr;
        GDecoder *AudioDecoder = nullptr;
        /*
         * 每个流一个解码器
         * first: stream index
         * second: decoder
         */
        //GVector<std::pair<int, GDecoder *>> VideoDecoders;
        // GVector<std::pair<int, GDecoder *>> AudioDecoders;

        GMap<int, GDecoder *> VideoDecoders;
        GMap<int, GDecoder *> AudioDecoders;
        GMap<int, GDecoder *> Decoders;
        int VideoStreamIndex = 0;
        int AudioStreamIndex = 0;
    };
}

