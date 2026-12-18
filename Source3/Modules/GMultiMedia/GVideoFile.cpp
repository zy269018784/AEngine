#include <GMultiMedia/GVideoFile.h>
extern "C" {
    #include <libavcodec/avcodec.h>
    #include <libavformat/avformat.h>
    #include <libavformat/avio.h>
    #include <libavdevice/avdevice.h>
    #include <libavfilter/avfilter.h>
}
namespace GMultiMedia
{
    GVideoFile::GVideoFile(GObject* Parent)
        : GObject(Parent)
    {

    }

    void GVideoFile::Encode(GString FileName)
    {

    }

    void GVideoFile::Decode(GString FileName)
    {

    }
}