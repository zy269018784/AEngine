 #pragma once
#include <GMath/Types/GTypes.h>
#include <GMath/Intersection/GSurfaceInteraction.h>
namespace GMath
{
    // ShapeIntersection Definition
    struct GShapeIntersection {
        GSurfaceInteraction intr;
        GFloat tHit;
    };
    // QuadricIntersection Definition
    struct GQuadricIntersection {
        GFloat tHit;
        GPoint3f pObj;
        GFloat phi;
    };
}