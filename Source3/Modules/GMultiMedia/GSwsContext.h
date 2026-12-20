#pragma once
#include <GCore/GExport.h>
#include <GCore/GObject.h>
#include <GCore/GString.h>
extern "C" {
    #include <libswscale/swscale.h>
    #include <libswresample/swresample.h>
}
using namespace GCore;
namespace GMultiMedia
{
    class GEXPORT GSwsContext : public GObject
    {
    public:
        GSwsContext(GObject* Parent = nullptr);
        ~GSwsContext();
        const SwsContext *GetHandle() const { return Handle; }
    private:
        const SwsContext *Handle;
    };
}

