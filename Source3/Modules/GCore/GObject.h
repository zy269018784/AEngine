#pragma once
#include <GCore/GExport.h>
#include <GCore/GString.h>
namespace GCore
{
    class GEXPORT GObject
    {
    public:
        GObject(GObject* Parent = nullptr);
        virtual ~GObject();
        GString GetName() const;
        void SetName(const GString& name);
    private:
        GString Name;
        GObject* Parent;
    };
}


