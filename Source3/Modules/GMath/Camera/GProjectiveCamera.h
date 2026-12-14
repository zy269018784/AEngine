#pragma once
#include <GMath/Camera/GCameraBase.h>
#include <GMath/Types/BasicTypes.h>
#include <GMath/Types/GTransform.h>

namespace GMath {
    /*
     *           GBounds2f screenWindow = { {-800/600, -1}, { 800/600, 1} };
     *          左下角         右下角        右上角            左上角
     * Screen   (-1,  -1)     (  1,   0)    (  1,  1)       (-1, 1)  原点在中间,   x+朝右, y+朝上
     * NDC      ( 0,  -1)     (  1,  -1)    (  1,  0)       ( 0, 0)  原点在左上角, x+朝右, y+朝上
     * Raster   ( 0, 600)     (800, 600)    (800,  0)       ( 0, 0)  原点在左上角, x+朝右, y+朝下
     * Camera
     */
    class GProjectiveCamera : public GCameraBase {
    public:
        // GProjectiveCamera Public Methods
        G_HOST_DEVICE GProjectiveCamera() = default;

        G_HOST_DEVICE GProjectiveCamera(GCameraBaseParameters baseParameters,
            const GTransform& screenFromCamera, GBounds2f screenWindow,
            GFloat lensRadius, GFloat focalDistance)
            : GCameraBase(baseParameters),
            screenFromCamera(screenFromCamera),
            lensRadius(lensRadius),
            focalDistance(focalDistance) {
            
            // -> NDC
            NDCFromScreen =
                Scale(1 / (screenWindow.pMax.x - screenWindow.pMin.x),
                    1 / (screenWindow.pMax.y - screenWindow.pMin.y), 1) *
                Translate(GVector3f(-screenWindow.pMin.x, -screenWindow.pMax.y, 0));


            // -> raster 
            rasterFromNDC =
                Scale(fullResolution.x, -fullResolution.y, 1);
            rasterFromScreen = rasterFromNDC * NDCFromScreen;

            // -> screen
            //screenFromCamera = Perspective(fov, 1e-2f, 1000.f);
            screenFromRaster = Inverse(rasterFromScreen);
            screenFromNDC    = Inverse(NDCFromScreen);

            // -> NDC
            NDCFromRaster = Inverse(rasterFromNDC);
            NDCFromCamera = NDCFromScreen * screenFromCamera;
            // -> raster
            rasterFromCamera = rasterFromNDC * NDCFromCamera;
            // -> camera
            cameraFromRaster = Inverse(screenFromCamera) * screenFromRaster;
            cameraFromNDC = cameraFromRaster * rasterFromNDC;
            cameraFromScreen = cameraFromRaster * rasterFromScreen;
        }
    public:
        // GProjectiveCamera Protected Members
        GTransform screenFromCamera;     // ��֪: Perspective(fov, 1e-2f, 1000.f);
        GTransform screenFromRaster;     // Inverse(rasterFromScreen)
        GTransform screenFromNDC;        // Inverse(NDCFromScreen)
        GTransform rasterFromScreen;     // rasterFromNDC * NDCFromScreen;
        GTransform rasterFromNDC;        // ��֪: Scale(film.FullResolution().x, -film.FullResolution().y, 1);
        GTransform rasterFromCamera;     // Inverse(cameraFromRaster)
        GTransform cameraFromRaster;     // Inverse(screenFromCamera) * screenFromRaster;
        GTransform cameraFromNDC;        // cameraFromRaster * rasterFromNDC;
        GTransform cameraFromScreen;     // cameraFromRaster * rasterFromScreen;
        GTransform NDCFromScreen;        // ��֪:
        GTransform NDCFromRaster;        // Inverse(rasterFromNDC) = NDCFromScreen * screenFromRaster
        GTransform NDCFromCamera;        // Inverse(cameraFromNDC) = NDCFromScreen * screenFromCamera
        GFloat lensRadius, focalDistance;
    };

}