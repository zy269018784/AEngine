#pragma once
#include <GMath/Types/BasicTypes.h>
#include <GMath/Types/GRay.h>
#include <GMath/Types/GTransform.h>
#include <GCore/GHostDevice.h>
#include <GCore/GExport.h>
namespace GMath {
    struct GEXPORT GCameraBaseParameters
    {
        GTransform cameraFromWorld;
        GTransform worldFromCamera;
        GPoint2i fullResolution;
        GCameraBaseParameters() = default;
        GCameraBaseParameters(const GTransform &cameraFromWorld, const GTransform &worldFromCamerm);
    };

    struct GEXPORT GCameraSample {
        GCameraSample() = default;
        /*
         * 光栅化空间
         */
        GPoint2f pFilm;
        GPoint2f pLens;
        GFloat time = 0;
        GFloat filterWeight = 1;
    };

    struct GEXPORT GFilm
    {
        GFilm() = default;
        GFilm(GPoint2i Res)
            : fullResolution(Res)
        {

        }
        GPoint2i fullResolution;
    };
    
    class GEXPORT GCameraBase {
    public:
        GCameraBase() = default;
        GCameraBase(GCameraBaseParameters p);
        
        G_HOST_DEVICE const GTransform& WorldFromCamera() const { return worldFromCamera; }

        G_HOST_DEVICE const GTransform& CameraFromWorld() const { return cameraFromWorld; }

        G_HOST_DEVICE GRay WorldFromCamera(const GRay& r) const {
            return worldFromCamera(r, 0);
        }

        G_HOST_DEVICE GVector3f WorldFromCamera(GVector3f v) const {
            return worldFromCamera(v);
        }

        G_HOST_DEVICE GNormal3f WorldFromCamera(GNormal3f n) const {
            return worldFromCamera(n);
        }

        G_HOST_DEVICE GRay CameraFromWorld(const GRay& r) const {
            return cameraFromWorld(r, 0);
        }

        G_HOST_DEVICE GVector3f CameraFromWorld(GVector3f v) const {
            return cameraFromWorld(v);
        }

        G_HOST_DEVICE GNormal3f CameraFromWorld(GNormal3f n) const {
            return cameraFromWorld(n);
        }

    protected:
        GTransform cameraFromWorld;
        GTransform worldFromCamera;
        GPoint2i fullResolution;
    };
}