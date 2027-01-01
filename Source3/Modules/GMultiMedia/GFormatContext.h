#pragma once
#include <GCore/GExport.h>
#include <GCore/GObject.h>
#include <../GCore/Types/BasicTypes.h>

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
        /**
         * 构造函数：创建一个 GFormatContext 对象。
         * 此时 Handle 为 nullptr，尚未关联任何 AVFormatContext。
         *
         * @param Parent  父对象指针，用于 GObject 树形管理，可为 nullptr
         */
        GFormatContext(GObject* Parent = nullptr);

        /**
         * 析构函数：释放 GFormatContext 持有的资源。
         * 实现中应调用 Free() / CloseInput() / FreeContext() 等清理 Handle，
         * 避免内存泄漏。
         */
        ~GFormatContext();
    public:
        /*
         * FFmpeg Wrapper
         */
        /**
         * 获取底层的 AVFormatContext 句柄。
         *
         * @return 指向 AVFormatContext 的指针，可能为 nullptr
         */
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
         * 释放 Handle 所指向的 AVFormatContext 及其内部所有流，
         * 并将 Handle 置为 nullptr。
         * 适用于由 AllocOutputContext2 创建的输出上下文。
         */
        void FreeContext();

        /**
         * 释放当前对象持有的 FormatContext 资源。
         * 根据上下文的打开方式（输入/输出）选择正确的关闭路径，
         * 并将 Handle 置空，防止悬空指针。
         */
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
         * Close an opened input AVFormatContext. Free it and all its contents
         * and set *s to NULL.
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
       // int ReadFrame(AVPacket *pkt);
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
         * Test if the given container can store a codec.
         *
         * @param ofmt           container to check for compatibility
         * @param codec_id       codec to potentially store in container
         * @param std_compliance standards compliance level, one of FF_COMPLIANCE_*
         *
         * @return 1 if codec with ID codec_id can be stored in ofmt, 0 if it cannot.
         *         A negative number if this information is not available.
         */
        int QueryCodec(enum AVCodecID codec_id,  int std_compliance);
        /**
         * 获取当前 FormatContext 中的流数量。
         *
         * @return 流数量（AVFormatContext::nb_streams）
         */
        unsigned int GetNBStreams();
    public:
        /**
         * 判断当前上下文是否包含视频流。
         *
         * @return GBool，true 表示存在视频流
         */
        GBool HasVideoCodec();

        /**
         * 判断当前上下文是否包含音频流。
         *
         * @return GBool，true 表示存在音频流
         */
        GBool HasAudioCodec();

        /**
         * 判断当前封装格式是否需要全局头（global header）。
         * 通常用于判断编码器是否需要在第一个数据包之前写入
         * 额外的全局头信息（如 H.264 的 extradata）。
         *
         * @return GBool，true 表示需要全局头
         */
        GBool NeedGlobalHeader();

        /**
         * 获取当前媒体文件的时长。
         * 通常读取 AVFormatContext::duration，并换算为以毫秒或
         * 项目约定的时间单位表示的值。
         *
         * @return 时长值；若无法获取可能返回 0 或负值
         */
        int GetDuration();

        /**
         * 在当前 FormatContext 中新建一条流。
         * 内部调用 avformat_new_stream，并将其封装为 GStream 返回。
         *
         * @return 新建的 GStream 指针；失败时返回 nullptr
         */
        GStream *NewStream();

        /**
         * 获取指定索引的流。
         *
         * @param Index  流索引，范围 [0, nb_streams)
         * @return 指向 AVStream 的指针；索引非法时返回 nullptr
         */
        AVStream *GetStream(int Index) const;


    private:
        AVFormatContext *Handle = nullptr;
    };
}