#pragma once
#include <GMath/Camera/GCameraBase.h>
#include <GMath/Types/BasicTypes.h>
#include <GMath/Types/GTransform.h>
#include <stdio.h>
namespace GMath {
    /*
     *           GBounds2f ScreenWindow = { {-800/600, -1}, { 800/600, 1} };
     *          左下角         右下角        右上角            左上角
     * Screen   (-1,  -1)     (  1,   0)    (  1,  1)       (-1, 1)  原点在中间,   x+朝右, y+朝上
     * NDC      ( 0,  -1)     (  1,  -1)    (  1,  0)       ( 0, 0)  原点在左上角, x+朝右, y+朝上
     * Raster   ( 0, 600)     (800, 600)    (800,  0)       ( 0, 0)  原点在左上角, x+朝右, y+朝下
     * Camera   (-0.004142 -0.002071 0.010000) ( 0.004142 -0.002071 0.010000) ( 0.004142 0.004142 0.010000) (-0.004142 0.004142 0.010000)
     */
    class GEXPORT GProjectiveCamera : public GCameraBase {
    public:
        // GProjectiveCamera Public Methods
        G_HOST_DEVICE GProjectiveCamera() = default;

        G_HOST_DEVICE GProjectiveCamera(GCameraBaseParameters baseParameters,
            const GTransform& screenFromCamera, 
            GFloat lensRadius, GFloat focalDistance)
            : GCameraBase(baseParameters),
            screenFromCamera(screenFromCamera),
            lensRadius(lensRadius),
            focalDistance(focalDistance) {

            ScreenWindow =  GBounds2f(
                GPoint2f ( -(GFloat)baseParameters.fullResolution.x / baseParameters.fullResolution.y, -1),
                GPoint2f (  (GFloat)baseParameters.fullResolution.x  / baseParameters.fullResolution.y,  1 )
            );

            printf("ScreenWindow %f %f %f %f\n",  ScreenWindow.pMin.x , ScreenWindow.pMin.y, ScreenWindow.pMax.x,ScreenWindow.pMax.y);

            // -> NDC
            NDCFromScreen =
                Scale(1 / (ScreenWindow.pMax.x - ScreenWindow.pMin.x),
                      1 / (ScreenWindow.pMax.y - ScreenWindow.pMin.y), 1) *
                Translate(GVector3f(-ScreenWindow.pMin.x, -ScreenWindow.pMax.y, 0));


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

            GPoint3f p1;
            GPoint3f p2;
            // ( 0, 600)     (800, 600)    (800,  0)       ( 0, 0)
            // (-0.004142 -0.002071 0.010000) ( 0.004142 -0.002071 0.010000) ( 0.004142 0.004142 0.010000) (-0.004142 0.004142 0.010000)
            p2 = cameraFromRaster(GPoint3f(0, 600, 0));
            printf("cameraFromRaster %f %f %f\n", p2.x, p2.y, p2.z);
            p2 = cameraFromRaster(GPoint3f(800, 600, 0));
            printf("cameraFromRaster %f %f %f\n", p2.x, p2.y, p2.z);
            p2 = cameraFromRaster(GPoint3f(800, 0, 0));
            printf("cameraFromRaster %f %f %f\n", p2.x, p2.y, p2.z);
            p2 = cameraFromRaster(GPoint3f(0, 0, 0));
            printf("cameraFromRaster %f %f %f\n", p2.x, p2.y, p2.z);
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

        GBounds2f ScreenWindow;
    };

}