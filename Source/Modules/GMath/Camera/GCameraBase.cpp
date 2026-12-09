#include <GMath/Camera/GCameraBase.h>

namespace GMath {

    GCameraBaseParameters::GCameraBaseParameters(const Transform& cameraFromWorld,
                                           const Transform& worldFromCamera)
    : cameraFromWorld(cameraFromWorld), worldFromCamera(worldFromCamera)
    {

    }

    GCameraBase::GCameraBase(GCameraBaseParameters p)
        : CameraFromWorld(p.cameraFromWorld), WorldFromCamera(p.worldFromCamera)
          {
    }
}