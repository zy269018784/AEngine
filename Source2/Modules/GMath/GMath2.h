#pragma once
#include <GCore/GHostDevice.h>
#include <GMath/Types/GTypes.h>

namespace GMath
{
    // Point3
    template <typename T>
    G_HOST_DEVICE inline auto Distance(GPoint3<T> p1, GPoint3<T> p2) -> T {
        return Length(p1 - p2);
    }
    // Point2
    template <typename T>
    G_HOST_DEVICE inline auto Distance(GPoint2<T> p1, GPoint2<T> p2) -> T {
        return Length(p1 - p2);
    }
}