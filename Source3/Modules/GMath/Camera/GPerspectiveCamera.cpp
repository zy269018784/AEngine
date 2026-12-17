#include <GMath/Camera/GPerspectiveCamera.h>
#include <GMath/Types/BasicTypes.h>
#include <GMath/Sampling/GSampling.h>
#include <stdio.h>
namespace GMath {
    /*
     * 必须在cpp中也加G_HOST_DEVICE
     */
    /*
     *
     *
     */
    G_HOST_DEVICE GRay GPerspectiveCamera::GenerateRay(GCameraSample sample) const {
        GPoint3f pFilm = GPoint3f(sample.pFilm.x, sample.pFilm.y, 0);
       // printf("pFilm %f %f\n", pFilm.x, pFilm.y);
        GPoint3f pCamera = cameraFromRaster(pFilm);
      //  printf("pCamera %f %f %f\n", pCamera.x, pCamera.y, pCamera.z);
        GRay ray(GPoint3f(0, 0, 0), Normalize(GVector3f(pCamera)));

      //   printf("o = %f %f %f, d = %f %f %f\n", ray.o.x, ray.o.y, ray.o.z, ray.d.x, ray.d.y, ray.d.z);
        // Modify ray for depth of field
        if (lensRadius > 0) {
            // Sample point on lens
            GPoint2f pLens = lensRadius * SampleUniformDiskConcentric(sample.pLens);

            // Compute point on plane of focus
            GFloat ft = focalDistance / ray.d.z;
            GPoint3f pFocus = ray(ft);

            // Update ray for effect of lens
            ray.o = GPoint3f(pLens.x, pLens.y, 0);
            ray.d = Normalize(pFocus - ray.o);
        }

        GRay ray2 = WorldFromCamera(ray);
       // printf("ray2.o = %f %f %f, ray2.d = %f %f %f\n", ray2.o.x, ray2.o.y, ray2.o.z, ray2.d.x, ray2.d.y, ray2.d.z);
        return ray2;
        return WorldFromCamera(ray);
    }
}