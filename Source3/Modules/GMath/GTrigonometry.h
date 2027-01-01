#pragma once
#include <GCore/GExport.h>
#include <GCore/GHostDevice.h>
#include <../GCore/Types/BasicTypes.h>
#include <GMath/Types/GVector3.h>
#include <GMath/Types/GTypeDeclaration.h>
#include <GMath/Utils/Util.h>

namespace GMath
{
    G_HOST_DEVICE inline GFloat Radians(GFloat deg) {
        return (Pi / 180) * deg;
    }

    G_HOST_DEVICE inline GFloat Degrees(GFloat rad) {
        return (180 / Pi) * rad;
    }
    
    G_HOST_DEVICE inline GFloat SafeASin(GFloat x) {
        //DCHECK(x >= -1.0001 && x <= 1.0001);
        return std::asin(Clamp(x, -1, 1));
    }

    G_HOST_DEVICE inline GFloat SafeACos(GFloat x) {
        //DCHECK(x >= -1.0001 && x <= 1.0001);
        return std::acos(Clamp(x, -1, 1));
    }

    G_HOST_DEVICE inline GDouble SafeASin(GDouble x) {
        //DCHECK(x >= -1.0001 && x <= 1.0001);
        return std::asin(Clamp(x, -1, 1));
    }

    G_HOST_DEVICE inline GDouble SafeACos(GDouble x) {
        //DCHECK(x >= -1.0001 && x <= 1.0001);
        return std::acos(Clamp(x, -1, 1));
    }
    
    G_HOST_DEVICE inline GFloat SinXOverX(GFloat x) {
        if (1 + x * x == 1)
            return 1;
        return std::sin(x) / x;
    }

    G_HOST_DEVICE inline GFloat Sinc(GFloat x) {
        return SinXOverX(Pi * x);
    }

    G_HOST_DEVICE inline GFloat WindowedSinc(GFloat x, GFloat radius, GFloat tau) {
        if (std::abs(x) > radius)
            return 0;
        return Sinc(x) * Sinc(x / tau);
    }

    G_HOST_DEVICE inline GFloat CosTheta(GVector3f w) {
        return w.z;
    }
    G_HOST_DEVICE inline GFloat Cos2Theta(GVector3f w) {
        return w.z * w.z;
    }
    G_HOST_DEVICE inline GFloat AbsCosTheta(GVector3f w) {
        return abs(w.z);
    }

    G_HOST_DEVICE inline GFloat Sin2Theta(GVector3f w) {
        return fmaxf(0, 1 - Cos2Theta(w));
    }
    G_HOST_DEVICE inline GFloat SinTheta(GVector3f w) {
        return sqrtf(Sin2Theta(w));
        //return std::sqrt(Sin2Theta(w));
    }

    G_HOST_DEVICE inline GFloat TanTheta(GVector3f w) {
        return SinTheta(w) / CosTheta(w);
    }
    G_HOST_DEVICE inline GFloat Tan2Theta(GVector3f w) {
        return Sin2Theta(w) / Cos2Theta(w);
    }

    G_HOST_DEVICE inline GFloat CosPhi(GVector3f w) {
        GFloat sinTheta = SinTheta(w);
        return (sinTheta == 0) ? 1 : Clamp(w.x / sinTheta, -1, 1);
    }
    G_HOST_DEVICE inline GFloat SinPhi(GVector3f w) {
        GFloat sinTheta = SinTheta(w);
        return (sinTheta == 0) ? 0 : Clamp(w.y / sinTheta, -1, 1);
    }
}