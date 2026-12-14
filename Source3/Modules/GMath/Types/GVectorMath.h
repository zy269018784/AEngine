#pragma once
#include <GCore/GExport.h>
#include <GCore/GHostDevice.h>
#include <GMath/Types/GVector3.h>
#include <GMath/Types/GPoint3.h>
#include <GMath/Types/GNormal3.h>
#include <GMath/Types/GTypeDeclaration.h>
#include <GMath/Types/GFloat.h>
namespace GMath
{
    G_HOST_DEVICE inline  GVector3f Cross(GVector3f v, GVector3f w)
    {
        return { DifferenceOfProducts(v.y, w.z, v.z, w.y),
                DifferenceOfProducts(v.z, w.x, v.x, w.z),
                DifferenceOfProducts(v.x, w.y, v.y, w.x) };
    }

    template <typename T>
    G_HOST_DEVICE inline GVector3<T> Cross(GVector3<T> v, GVector3<T> w) {
        return { DifferenceOfProducts(v.y, w.z, v.z, w.y),
                DifferenceOfProducts(v.z, w.x, v.x, w.z),
                DifferenceOfProducts(v.x, w.y, v.y, w.x) };
    }
    
    template <typename T>
    G_HOST_DEVICE inline void CoordinateSystem(GVector3<T> v1, GVector3<T>* v2, GVector3<T>* v3) {
        GFloat sign = std::copysign(GFloat(1), v1.z);
        GFloat a = -1 / (sign + v1.z);
        GFloat b = v1.x * v1.y * a;
        *v2 = GVector3<T>(1 + sign * Sqr(v1.x) * a, sign * b, -sign * v1.x);
        *v3 = GVector3<T>(b, sign + Sqr(v1.y) * a, -v1.y);
    }

    template <typename T>
    G_HOST_DEVICE inline void CoordinateSystem(GNormal3<T> v1, GVector3<T>* v2, GVector3<T>* v3) {
        GFloat sign = std::copysign(GFloat(1), v1.z);
        GFloat a = -1 / (sign + v1.z);
        GFloat b = v1.x * v1.y * a;
        *v2 = GVector3<T>(1 + sign * Sqr(v1.x) * a, sign * b, -sign * v1.x);
        *v3 = GVector3<T>(b, sign + Sqr(v1.y) * a, -v1.y);
    }
    
    template <typename T>
    G_HOST_DEVICE inline T Dot(GVector3<T> v, GVector3<T> w) {
        return v.x * w.x + v.y * w.y + v.z * w.z;
    }

    template <typename T>
    G_HOST_DEVICE inline T Dot(GVector3<T> v, GPoint3<T> w) {
        return v.x * w.x + v.y * w.y + v.z * w.z;
    }

    template <typename T>
    G_HOST_DEVICE inline T Dot(GPoint3<T> v, GVector3<T> w) {
        return v.x * w.x + v.y * w.y + v.z * w.z;
    }

    template <typename T>
    G_HOST_DEVICE inline T Dot(GVector3<T> v, GNormal3<T> w) {
        return v.x * w.x + v.y * w.y + v.z * w.z;
    }

    G_HOST_DEVICE inline bool SameHemisphere(GVector3f w, GVector3f wp) {
        return w.z * wp.z > 0;
    }

}