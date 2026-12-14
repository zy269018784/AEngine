#pragma once
#include <GCore/GExport.h>
#include <GCore/GHostDevice.h>
#include <GMath/Types/BasicTypes.h>
#include <GMath/Types/GTypeDeclaration.h>
#include <GMath/Types/GVector3.h>
namespace GMath {
    struct GEXPORT GBSDFSample {
        GBSDFSample() = default;
        G_HOST_DEVICE GBSDFSample(GFloat f, GVector3f wi, GFloat pdf,  GFloat eta = 1,
                GBool pdfIsProportional = false)
            : f(f),
            wi(wi),
            pdf(pdf),
            eta(eta),
            pdfIsProportional(pdfIsProportional) {}

        GFloat f;
        GVector3f wi;
        GFloat pdf = 0;
        GFloat eta = 1;
        GBool pdfIsProportional = false;
    };

}