#pragma once
#include "GCore/GObject.h"
class GEXPORT GVirtualGlobalIllumination : public GObject
{
public:
    GVirtualGlobalIllumination(GObject* Parent = nullptr);
    /*
     * 析构函数要加virtual, 基类指针才能调用子类析构
     */
    virtual ~GVirtualGlobalIllumination();
private:

};

