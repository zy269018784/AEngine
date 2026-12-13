#pragma once
#include <GMath/Types/GTypeDeclaration.h>
#include <GMath/Types/GInterval.h>
#include <GMath/Types/GPoint3.h>
#include <GMath/Types/GVector3.h>
namespace GMath {
    class GEXPORT GPoint3fi : public GPoint3< GInterval> {
    public:
        using GPoint3< GInterval>::x;
        using GPoint3< GInterval>::y;
        using GPoint3< GInterval>::z;
        using GPoint3< GInterval>::HasNaN;
        using GPoint3< GInterval>::operator+;
        using GPoint3< GInterval>::operator*;
        using GPoint3< GInterval>::operator*=;

        GPoint3fi() = default;

        G_HOST_DEVICE GPoint3fi( GInterval x,  GInterval y,  GInterval z) : GPoint3< GInterval>(x, y, z) {}
    
        G_HOST_DEVICE GPoint3fi(GFloat x, GFloat y, GFloat z)
        : GPoint3< GInterval>( GInterval(x),  GInterval(y),  GInterval(z)) {}
    
        G_HOST_DEVICE GPoint3fi(const GPoint3f& p)
        : GPoint3< GInterval>( GInterval(p.x),  GInterval(p.y),  GInterval(p.z)) {}
    
        G_HOST_DEVICE GPoint3fi(GPoint3<GInterval> p) : GPoint3< GInterval>(p) {}
    
        G_HOST_DEVICE GPoint3fi(GPoint3f p, GVector3f e)
        : GPoint3< GInterval>( GInterval::FromValueAndError(p.x, e.x),
             GInterval::FromValueAndError(p.y, e.y),
             GInterval::FromValueAndError(p.z, e.z)) {}

        
        G_HOST_DEVICE GVector3f Error() const { return { x.Width() / 2, y.Width() / 2, z.Width() / 2 }; }
    
        G_HOST_DEVICE bool IsExact() const { return x.Width() == 0 && y.Width() == 0 && z.Width() == 0; }

        // Meh--can't seem to get these from GPoint3 via using declarations...
        template <typename U>
        G_HOST_DEVICE GPoint3fi operator+(GVector3<U> v) const {
            //DCHECK(!v.HasNaN());
            return { x + v.x, y + v.y, z + v.z };
        }
        template <typename U>
        G_HOST_DEVICE GPoint3fi& operator+=(GVector3<U> v) {
            //DCHECK(!v.HasNaN());
            x += v.x;
            y += v.y;
            z += v.z;
            return *this;
        }

        
        G_HOST_DEVICE GPoint3fi operator-() const { return { -x, -y, -z }; }

        template <typename U>
        G_HOST_DEVICE GPoint3fi operator-(GPoint3<U> p) const {
        //DCHECK(!p.HasNaN());
        return { x - p.x, y - p.y, z - p.z };
        }

        template <typename U>
        G_HOST_DEVICE GPoint3fi operator-(GVector3<U> v) const {
            //DCHECK(!v.HasNaN());
            return { x - v.x, y - v.y, z - v.z };
        }

        template <typename U>
        G_HOST_DEVICE GPoint3fi& operator-=(GVector3<U> v) {
            //DCHECK(!v.HasNaN());
            x -= v.x;
            y -= v.y;
            z -= v.z;
            return *this;
        }
    };
}