#pragma once
#include <GMath/Camera/GProjectiveCamera.h>
#include <GCore/GExport.h>
#include <stdio.h>
namespace GMath {

    struct GCameraSample;
    class GRay;

    class GEXPORT GPerspectiveCamera : public GProjectiveCamera
    {
    public:
        GPerspectiveCamera() =default;
        G_HOST_DEVICE GPerspectiveCamera(GCameraBaseParameters baseParameters, GFloat fov,
            GBounds2f screenWindow, GFloat lensRadius, GFloat focalDist)
            : GProjectiveCamera(baseParameters, Perspective(fov, 1e-2f, 1000.f), screenWindow,
                lensRadius, focalDist) {

            cosTotalWidth = 0;
            dxCamera = {};
            dyCamera = {};
            printf("hello GPerspectiveCamera\n");
        }

        G_HOST_DEVICE GRay GenerateRay(GCameraSample sample) const;

    private:
        // GPerspectiveCamera Private Members
        GVector3f dxCamera, dyCamera;
        GFloat cosTotalWidth;
    };
}