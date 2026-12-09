#pragma once
#include <GMath/Camera/GPerspectiveCamera.h>

namespace GMath {

    struct GCameraSample;
    class GRay;

    class GPerspectiveCamera : public GProjectiveCamera
    {
    public:
        GPerspectiveCamera() =default;
        GPerspectiveCamera(GCameraBaseParameters baseParameters, GFloat fov,
            GBounds2f screenWindow, GFloat lensRadius, GFloat focalDist)
            : GProjectiveCamera(baseParameters, Perspective(fov, 1e-2f, 1000.f), screenWindow,
                lensRadius, focalDist) {
            cosTotalWidth = 0;
            dxCamera = {};
            dyCamera = {};
        }

        GRay GenerateRay(GCameraSample sample) const;

    private:
        // GPerspectiveCamera Private Members
        GVector3f dxCamera, dyCamera;
    };
}