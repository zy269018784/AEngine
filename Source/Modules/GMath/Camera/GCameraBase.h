#pragma once
#include <GMath/Types/BasicTypes.h>
#include <GMath/Types/GRay.h>
#include <GMath/Types/GTransform.h>

namespace GMath {
    struct GCameraBaseParameters
    {
        GTransform cameraFromWorld;
        GTransform worldFromCamera;
        CameraBaseParameters() = default;
        CameraBaseParameters(const GTransform &cameraFromWorld, const GTransform &worldFromCamerm);
    };

    struct GCameraSample {
        GPoint2f pFilm;
        GPoint2f pLens;
        GFloat time = 0;
        GFloat filterWeight = 1;
    };
    
    class GCameraBase {
    public:
        GCameraBase() = default;
        GCameraBase(CameraBaseParameters p);
        
        const GTransform& WorldFromCamera() const { return WorldFromCamera; }

        const GTransform& CameraFromWorld() const { return CameraFromWorld; }

        GRay WorldFromCamera(const GRay& r) const {
            return WorldFromCamera(r, 0);
        }

        GVector3f WorldFromCamera(GVector3f v) const {
            return WorldFromCamera(v);
        }

        GNormal3f WorldFromCamera(GNormal3f n) const {
            return WorldFromCamera(n);
        }

        GRay CameraFromWorld(const GRay& r) const {
            return CameraFromWorld(r, 0);
        }

        GVector3f CameraFromWorld(GVector3f v) const {
            return CameraFromWorld(v);
        }

        GNormal3f CameraFromWorld(GNormal3f n) const {
            return CameraFromWorld(n);
        }

    protected:
        GTransform CameraFromWorld;
        GTransform WorldFromCamera;
    };
}