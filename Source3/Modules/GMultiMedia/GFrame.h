#pragma once
#include <GCore/GExport.h>
#include <GCore/GObject.h>
#include <GMath/Types/GTypeDeclaration.h>
#include <../GCore/Types/BasicTypes.h>
extern "C" {
    #include <libavcodec/avcodec.h>
    #include <libavformat/avformat.h>
    #include <libavformat/avio.h>
    #include <libavdevice/avdevice.h>
    #include <libavfilter/avfilter.h>
}
#include <array>
using namespace GCore;
using namespace GMath;
namespace GMultiMedia
{
    /*
     * This structure describes decoded (raw) audio or video data.
     */
    class GEXPORT GFrame : public GObject
    {
    public:
        enum class FlagBits : GUInt32
        {
            BufferAllocated = 0x0,
            FrameAllocated  = 0x1,
            FrameFreed      = 0x2
        };
    public:
        GFrame(GObject* Parent = nullptr);
        ~GFrame();
        AVFrame *GetHandle() const { return Handle; }
        /**
         * Allocate an AVFrame and set its fields to default values.  The resulting
         * struct must be freed using av_frame_free().
         *
         * @return An AVFrame filled with default values or NULL on failure.
         *
         * @note this only allocates the AVFrame itself, not the data buffers. Those
         * must be allocated through other means, e.g. with av_frame_get_buffer() or
         * manually.
         */
        void Alloc();
        /**
         * Free the frame and any dynamically allocated objects in it,
         * e.g. extended_data. If the frame is reference counted, it will be
         * unreferenced first.
         *
         * @param frame frame to be freed. The pointer will be set to NULL.
         */
        void Free();
                /**
         * Allocate new buffer(s) for audio or video data.
         *
         * The following fields must be set on frame before calling this function:
         * - format (pixel format for video, sample format for audio)
         * - width and height for video
         * - nb_samples and ch_layout for audio
         *
         * This function will fill AVFrame.data and AVFrame.buf arrays and, if
         * necessary, allocate and fill AVFrame.extended_data and AVFrame.extended_buf.
         * For planar formats, one buffer will be allocated for each plane.
         *
         * @warning: if frame already has been allocated, calling this function will
         *           leak memory. In addition, undefined behavior can occur in certain
         *           cases.
         *
         * @param frame frame in which to store the new buffers.
         * @param align Required buffer size and data pointer alignment. If equal to 0,
         *              alignment will be chosen automatically for the current CPU.
         *              It is highly recommended to pass 0 here unless you know what
         *              you are doing.
         *
         * @return 0 on success, a negative AVERROR on error.
         */
        int GetBuffer();
        /**
         * Make a copy of a channel layout. This differs from just assigning src to dst
         * in that it allocates and copies the map for AV_CHANNEL_ORDER_CUSTOM.
         *
         * @note the destination channel_layout will be always uninitialized before copy.
         *
         * @param dst destination channel layout
         * @param src source channel layout
         * @return 0 on success, a negative AVERROR on error.
         */
        int ChannelLayoutCopy(const AVChannelLayout *src);
        /**
         * Ensure that the frame data is writable, avoiding data copy if possible.
         *
         * Do nothing if the frame is writable, allocate new buffers and copy the data
         * if it is not. Non-refcounted frames behave as non-writable, i.e. a copy
         * is always made.
         *
         * @return 0 on success, a negative AVERROR on error.
         *
         * @see av_frame_is_writable(), av_buffer_is_writable(),
         * av_buffer_make_writable()
         */
        int MakeWritable();
        /**
         * Allocate new buffer(s) for audio or video data.
         *
         * The following fields must be set on frame before calling this function:
         * - format (pixel format for video, sample format for audio)
         * - width and height for video
         * - nb_samples and ch_layout for audio
         *
         * This function will fill AVFrame.data and AVFrame.buf arrays and, if
         * necessary, allocate and fill AVFrame.extended_data and AVFrame.extended_buf.
         * For planar formats, one buffer will be allocated for each plane.
         *
         * @warning: if frame already has been allocated, calling this function will
         *           leak memory. In addition, undefined behavior can occur in certain
         *           cases.
         *
         * @param frame frame in which to store the new buffers.
         * @param align Required buffer size and data pointer alignment. If equal to 0,
         *              alignment will be chosen automatically for the current CPU.
         *              It is highly recommended to pass 0 here unless you know what
         *              you are doing.
         *
         * @return 0 on success, a negative AVERROR on error.
         */
        int GetBuffer(int Align);
        void SetWidth(int Width);
        void SetHeight(int Height);
        int GetWidth() const;
        int GetHeight() const;
        void SetSampleFormat(AVSampleFormat PixelFormat);
        void SetPixelFormat(AVPixelFormat PixelFormat);
        void SetSampleRate(int Rate);
        void SetNBSamples(int NBSamples);
        int GetNBSamples();

        void SetYUV(int Row, int Col, std::uint8_t Y, std::uint8_t U, std::uint8_t V);
        void SetRGB(int Row, int Col, std::uint8_t R, std::uint8_t G, std::uint8_t B);

        void SetChannel(int x, int y, int Channel, int Value);
        void SetPTS(GInt64 pts);
        GInt64 GetPTS() const;
        GUInt8 *GetData();
    private:
        AVFrame *Handle = nullptr;
        GUInt32 Flags = 0;
    };
}

