#pragma once
#include <GCore/GExport.h>
#include <GCore/GHostDevice.h>
#include <GMath/Types/BasicTypes.h>
#include <GMath/Types/GTypeDeclaration.h>
#include <GMath/Types/GVector3.h>
#include <GMath/Types/GVectorMath.h>
#include <GMath/Types/GNormal3.h>

namespace GMath {
    class GEXPORT GFrame {
    public:
        // GFrame Public Methods
        G_HOST_DEVICE GFrame() : x(1, 0, 0), y(0, 1, 0), z(0, 0, 1) {}

        G_HOST_DEVICE GFrame(GVector3f x, GVector3f y, GVector3f z);

        G_HOST_DEVICE static GFrame FromXZ(GVector3f x, GVector3f z) { return GFrame(x, Cross(z, x), z); }

        G_HOST_DEVICE static GFrame FromXY(GVector3f x, GVector3f y) { return GFrame(x, y, Cross(x, y)); }

        G_HOST_DEVICE static GFrame FromZ(GVector3f z) {
            GVector3f x, y;
            CoordinateSystem(z, &x, &y);
            return GFrame(x, y, z);
        }

        G_HOST_DEVICE static GFrame FromX(GVector3f x) {
            GVector3f y, z;
            CoordinateSystem(x, &y, &z);
            return GFrame(x, y, z);
        }

        G_HOST_DEVICE static GFrame FromY(GVector3f y) {
            GVector3f x, z;
            CoordinateSystem(y, &z, &x);
            return GFrame(x, y, z);
        }

        G_HOST_DEVICE static GFrame FromX(GNormal3f x) {
            GVector3f y, z;
            CoordinateSystem(x, &y, &z);
            return GFrame(GVector3f(x), y, z);
        }

        G_HOST_DEVICE static GFrame FromY(GNormal3f y) {
            GVector3f x, z;
            CoordinateSystem(y, &z, &x);
            return GFrame(x, GVector3f(y), z);
        }

        G_HOST_DEVICE static GFrame FromZ(GNormal3f z) { return FromZ(GVector3f(z)); }

        G_HOST_DEVICE GVector3f ToLocal(GVector3f v) const {
            return GVector3f(Dot(v, x), Dot(v, y), Dot(v, z));
        }

        G_HOST_DEVICE GNormal3f ToLocal(GNormal3f n) const {
            return GNormal3f(Dot(n, x), Dot(n, y), Dot(n, z));
        }

        G_HOST_DEVICE GVector3f FromLocal(GVector3f v) const { return x * v.x + y * v.y + z * v.z ; }

        G_HOST_DEVICE GNormal3f FromLocal(GNormal3f n) const { return GNormal3f(x * n.x + y * n.y + z * n.z); }

        // GFrame Public Members
        GVector3f x, y, z;
    };
    G_HOST_DEVICE inline GFrame::GFrame(GVector3f x, GVector3f y, GVector3f z) : x(x), y(y), z(z) {
#if 0
        std::abs(LengthSquared(x) - 1);
        std::abs(LengthSquared(y) - 1);
        std::abs(LengthSquared(z) - 1);
        std::abs(Dot(x, y));
        std::abs(Dot(y, z));
        std::abs(Dot(z, x));
#endif
    }
}