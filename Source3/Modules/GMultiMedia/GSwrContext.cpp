#include <GMultiMedia/GSwrContext.h>

namespace GMultiMedia
{
    GSwrContext::GSwrContext(GObject* Parent) : GObject(Parent)
    {

    }

    GSwrContext::~GSwrContext()
    {

    }

    int GSwrContext::Init()
    {
        return swr_init(Handle);
    }

    void GSwrContext::Alloc()
    {
        Handle = swr_alloc();
    }

    void GSwrContext::Free()
    {
        swr_free(&Handle);
    }
}