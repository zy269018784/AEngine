#pragma once
#include <GCore/GObject.h>
#include <GCore/GString.h>
using namespace GCore;
namespace GMultiMedia
{
    class GVideoFile : public GObject
    {
    public:
        GVideoFile() = default;
        GVideoFile(GObject* Parent);
        void Encode(GString FileName);
        void Decode(GString FileName);
    };
}