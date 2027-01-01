#pragma once
#include <GCore/GExport.h>
#include <GCore/GObject.h>
#include <../GCore/Types/BasicTypes.h>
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
    /*
     * This structure stores compressed data.
     */
    class GEXPORT GPacket : public GObject
    {
    public:
        GPacket(GObject* Parent = nullptr);
        ~GPacket();
        AVPacket *GetHandle() const { return Handle; }
        /**
         * Allocate an AVPacket and set its fields to default values.  The resulting
         * struct must be freed using av_packet_free().
         *
         * @return An AVPacket filled with default values or NULL on failure.
         *
         * @note this only allocates the AVPacket itself, not the data buffers. Those
         * must be allocated through other means such as av_new_packet.
         *
         * @see av_new_packet
         */
        void Alloc();
        /**
         * Free the packet, if the packet is reference counted, it will be
         * unreferenced first.
         *
         * @param pkt packet to be freed. The pointer will be set to NULL.
         * @note passing NULL is a no-op.
         */
        void Free();
        /**
         * Convert valid timing fields (timestamps / durations) in a packet from one
         * timebase to another. Timestamps with unknown values (AV_NOPTS_VALUE) will be
         * ignored.
         *
         * @param pkt packet on which the conversion will be performed
         * @param tb_src source timebase, in which the timing fields in pkt are
         *               expressed
         * @param tb_dst destination timebase, to which the timing fields will be
         *               converted
         */
        void RescaleTs(AVRational tb_src, AVRational tb_dst);
        /**
         * Wipe the packet.
         *
         * Unreference the buffer referenced by the packet and reset the
         * remaining packet fields to their default values.
         *
         * @param pkt The packet to be unreferenced.
         */
        void Unref();
        int GetStreamIndex() const;
        void SetStreamIndex(int index);
        void SetPos(GInt64 Pos);
        void SetPts(GInt64 a);
        GInt64 GetPts() const;
        void SetDts(GInt64 a);
        GInt64 GetDts() const;

    private:
        AVPacket *Handle = nullptr;
    };
}

