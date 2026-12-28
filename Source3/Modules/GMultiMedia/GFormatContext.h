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
        /**
         * Allocate an AVFormatContext for an output format.
         * FreeContext() can be used to free the context and everything allocated by the framework within it.
         * Handle is set to the created format context, or to NULL in case of failure.
         *
         * @param oformat       format to use for allocating the context, if NULL
         *                      format_name and filename are used instead
         * @param format_name   the name of output format to use for allocating the
         *                      context, if NULL filename is used instead
         * @param filename      the name of the filename to use for allocating the
         *                      context, may be NULL
         *
         * @return  >= 0 in case of success, a negative AVERROR code in case of
         *          failure
         */
        int AllocOutputContext2(const AVOutputFormat *oformat, const char *format_name, const char *filename);
        /**
         * Free AVFormatContext and all its streams.
         */
        void FreeContext();
        void Free();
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
         * Close an opened input FormatContext. Free it and all its contents
         * and set Handle to NULL.
         */
        void CloseInput();
        /**
         * Create and initialize a AVIOContext for accessing the
         * resource indicated by url.
         * @note When the resource indicated by url has been opened in
         * read+write mode, the AVIOContext can be used only for writing.
         *
         * @param s Used to return the pointer to the created AVIOContext.
         * In case of failure the pointed to value is set to NULL.
         * @param url resource to access
         * @param flags flags which control how the resource indicated by url
         * is to be opened
         * @return >= 0 in case of success, a negative value corresponding to an
         * AVERROR code in case of failure
         */
        int AvioOpen(const char *url, int flags);
        /**
         * Close the resource accessed by the AVIOContext *s, free it
         * and set the pointer pointing to it to NULL.
         * This function can only be used if s was opened by avio_open().
         *
         * The internal buffer is automatically flushed before closing the
         * resource.
         *
         * @return 0 on success, an AVERROR < 0 on error.
         * @see avio_close
         */
        int AvioClosep();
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
         * Allocate the stream private data and write the stream header to
         * an output media file.
         *
         * @param s        Media file handle, must be allocated with
         *                 avformat_alloc_context().
         *                 Its \ref AVFormatContext.oformat "oformat" field must be set
         *                 to the desired output format;
         *                 Its \ref AVFormatContext.pb "pb" field must be set to an
         *                 already opened ::AVIOContext.
         * @param options  An ::AVDictionary filled with AVFormatContext and
         *                 muxer-private options.
         *                 On return this parameter will be destroyed and replaced with
         *                 a dict containing options that were not found. May be NULL.
         *
         * @retval AVSTREAM_INIT_IN_WRITE_HEADER On success, if the codec had not already been
         *                                       fully initialized in avformat_init_output().
         * @retval AVSTREAM_INIT_IN_INIT_OUTPUT  On success, if the codec had already been fully
         *                                       initialized in avformat_init_output().
         * @retval AVERROR                       A negative AVERROR on failure.
         *
         * @see av_opt_find, av_dict_set, avio_open, av_oformat_next, avformat_init_output.
         */
        int WriteHeader(AVDictionary **options);
        /**
         * Write the stream trailer to an output media file and free the
         * file private data.
         *
         * May only be called after a successful call to avformat_write_header.
         *
         * @param s media file handle
         * @return 0 if OK, AVERROR_xxx on error
         */
        int WriteTrailer();
        /**
         * Write a packet to an output media file ensuring correct interleaving.
         *
         * This function will buffer the packets internally as needed to make sure the
         * packets in the output file are properly interleaved, usually ordered by
         * increasing dts. Callers doing their own interleaving should call
         * av_write_frame() instead of this function.
         *
         * Using this function instead of av_write_frame() can give muxers advance
         * knowledge of future packets, improving e.g. the behaviour of the mp4
         * muxer for VFR content in fragmenting mode.
         *
         * @param s media file handle
         * @param pkt The packet containing the data to be written.
         *            <br>
         *            If the packet is reference-counted, this function will take
         *            ownership of this reference and unreference it later when it sees
         *            fit. If the packet is not reference-counted, libavformat will
         *            make a copy.
         *            The returned packet will be blank (as if returned from
         *            av_packet_alloc()), even on error.
         *            <br>
         *            This parameter can be NULL (at any time, not just at the end), to
         *            flush the interleaving queues.
         *            <br>
         *            Packet's @ref AVPacket.stream_index "stream_index" field must be
         *            set to the index of the corresponding stream in @ref
         *            AVFormatContext.streams "s->streams".
         *            <br>
         *            The timestamps (@ref AVPacket.pts "pts", @ref AVPacket.dts "dts")
         *            must be set to correct values in the stream's timebase (unless the
         *            output format is flagged with the AVFMT_NOTIMESTAMPS flag, then
         *            they can be set to AV_NOPTS_VALUE).
         *            The dts for subsequent packets in one stream must be strictly
         *            increasing (unless the output format is flagged with the
         *            AVFMT_TS_NONSTRICT, then they merely have to be nondecreasing).
         *            @ref AVPacket.duration "duration" should also be set if known.
         *
         * @return 0 on success, a negative AVERROR on error.
         *
         * @see av_write_frame(), AVFormatContext.max_interleave_delta
         */
        int InterleavedWriteFrame(AVPacket *pkt);
        int InterleavedWriteFrame(GPacket *pkt);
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
        int ReadFrame(AVPacket *pkt);
        int ReadFrame(GPacket *pkt);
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

        int FindBestStream(enum AVMediaType type,
                        int wanted_stream_nb,
                        int related_stream,
                        const struct AVCodec **decoder_ret,
                        int flags);
        int FormatFindStreamInfo(AVDictionary **options);


        unsigned int GetNBStreams();


        GBool HasVideoCodec();
        GBool HasAudioCodec();

        GBool NeedGlobalHeader();



        int GetDuration();

        GStream *NewStream();

        AVStream *GetStream(int Index) const;


    private:
        AVFormatContext *Handle = nullptr;
    };
}

