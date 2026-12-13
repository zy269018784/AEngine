#pragma once
#include <GCore/GExport.h>
#include <GCore/GHostDevice.h>
#include <GMath/Types/BasicTypes.h>
#include <GMath/Types/GVector3.h>
#include <GMath/Types/GTypeDeclaration.h>
#include <GMath/Types/GVectorMath.h>
#include <GMath/GTrigonometry.h>

namespace GMath {
    class GEXPORT GQuaternion {
    public:
        // GQuaternion Public Methods
        GQuaternion() = default;

        G_HOST_DEVICE GQuaternion(GVector3f v_, GFloat w_) : v(v_), w(w_) {}

        G_HOST_DEVICE GQuaternion& operator+=(GQuaternion q) {
            v += q.v;
            w += q.w;
            return *this;
        }

        G_HOST_DEVICE GQuaternion operator+(GQuaternion q) const { return { v + q.v, w + q.w }; }
       
        G_HOST_DEVICE GQuaternion& operator-=(GQuaternion q) {
            v -= q.v;
            w -= q.w;
            return *this;
        }
    
        G_HOST_DEVICE GQuaternion operator-() const { return { -v, -w }; }
    
        G_HOST_DEVICE GQuaternion operator-(GQuaternion q) const { return { v - q.v, w - q.w }; }
    
        G_HOST_DEVICE GQuaternion& operator*=(GFloat f) {
            v *= f;
            w *= f;
            return *this;
        }
       
        G_HOST_DEVICE GQuaternion operator*(GFloat f) const { return { v * f, w * f }; }
        
        G_HOST_DEVICE GQuaternion& operator/=(GFloat f) {
            //DCHECK_NE(0, f);
            v /= f;
            w /= f;
            return *this;
        }
       
        G_HOST_DEVICE GQuaternion operator/(GFloat f) const {
            //DCHECK_NE(0, f);
            return { v / f, w / f };
        }

        //std::string ToString() const;

        // GQuaternion Public Members
        GVector3f v;
        GFloat w = 1;
    };


    G_HOST_DEVICE inline GFloat Dot(GQuaternion q1, GQuaternion q2) {
        return Dot(q1.v, q2.v) + q1.w * q2.w;
    }

    G_HOST_DEVICE inline GFloat Length(GQuaternion q) {
        return std::sqrt(Dot(q, q));
    }
    G_HOST_DEVICE inline GQuaternion Normalize(GQuaternion q) {
       // DCHECK_GT(Length(q), 0);
        return q / Length(q);
    }

    G_HOST_DEVICE inline GFloat AngleBetween(GQuaternion q1, GQuaternion q2) {
        if (Dot(q1, q2) < 0)
            return Pi - 2 * SafeASin(Length(q1 + q2) / 2);
        else
            return 2 * SafeASin(Length(q2 - q1) / 2);
    }

    // http://www.plunk.org/~hatch/rightway.html
    G_HOST_DEVICE inline GQuaternion Slerp(GFloat t, GQuaternion q1, GQuaternion q2) {
        GFloat theta = AngleBetween(q1, q2);
        GFloat sinThetaOverTheta = SinXOverX(theta);
        return q1 * (1 - t) * SinXOverX((1 - t) * theta) / sinThetaOverTheta +
            q2 * t * SinXOverX(t * theta) / sinThetaOverTheta;
    }
}