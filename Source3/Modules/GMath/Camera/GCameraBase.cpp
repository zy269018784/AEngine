#include <GMath/Camera/GCameraBase.h>

namespace GMath {

    GCameraBaseParameters::GCameraBaseParameters(const GTransform& cameraFromWorld,
                                           const GTransform& worldFromCamera)
    : cameraFromWorld(cameraFromWorld), worldFromCamera(worldFromCamera)
    {

    }

    GCameraBase::GCameraBase(GCameraBaseParameters p)
        : cameraFromWorld(p.cameraFromWorld), worldFromCamera(p.worldFromCamera),  fullResolution(p.fullResolution)
          {
    }
}