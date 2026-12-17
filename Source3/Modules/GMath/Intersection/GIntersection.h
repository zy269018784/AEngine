 #pragma once
#include <GCore/GExport.h>
#include <GMath/Types/GTypes.h>
#include <GMath/Intersection/GSurfaceInteraction.h>
namespace GMath
{
    // ShapeIntersection Definition
    struct GEXPORT GShapeIntersection {
        GShapeIntersection() : intr(), tHit(0) {}
        GShapeIntersection(const GSurfaceInteraction& intr, GFloat tHit)
            : intr(intr), tHit(tHit) {}
        GSurfaceInteraction intr;
        GFloat tHit;
    };
    // QuadricIntersection Definition
    struct GEXPORT GQuadricIntersection {
        GFloat tHit;
        GPoint3f pObj;
        GFloat phi;
    };
}