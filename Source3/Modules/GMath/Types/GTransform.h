#pragma once
#include <GCore/GExport.h>
#include <GCore/GHostDevice.h>
#include <GCore/GOptional.h>
#include <GMath/Types/GSquareMatrix.h>
#include <GMath/Types/GQuaternion.h>
#include <GMath/Types/GRay.h>
#include <GMath/Utils/GFrame.h>
#include <GMath/Intersection/GSurfaceInteraction.h>

using namespace GCore;
namespace GMath
{
    /*
     * GTransform 依赖GSurfaceInteraction
     */
    class GEXPORT GTransform {
    public:
        GTransform() = default;

        G_HOST_DEVICE GTransform(const GSquareMatrix<4>& m) : m(m) {
                GOptional<GSquareMatrix<4>> inv = Inverse(m);
                if (inv)
                    mInv = *inv;
                else {
                    // Initialize _mInv_ with not-a-number values
                    GFloat NaN = std::numeric_limits<GFloat>::has_signaling_NaN
                        ? std::numeric_limits<GFloat>::signaling_NaN()
                        : std::numeric_limits<GFloat>::quiet_NaN();
                    for (int i = 0; i < 4; ++i)
                        for (int j = 0; j < 4; ++j)
                            mInv[i][j] = NaN;
                }
        }

        G_HOST_DEVICE GTransform(const GFloat mat[4][4]) : GTransform(GSquareMatrix<4>(mat)) {}

        G_HOST_DEVICE GTransform(const GSquareMatrix<4>& m, const GSquareMatrix<4>& mInv) : m(m), mInv(mInv) {}

        G_HOST_DEVICE const GSquareMatrix<4>& GetMatrix() const { return m; }

        G_HOST_DEVICE const GSquareMatrix<4>& GetInverseMatrix() const { return mInv; }

        G_HOST_DEVICE bool IsIdentity() const { return m.IsIdentity(); }

        G_HOST_DEVICE bool operator==(const GTransform& t) const { return t.m == m; }
        
        G_HOST_DEVICE bool operator!=(const GTransform& t) const { return t.m != m; }

        G_HOST_DEVICE GTransform operator*(const GTransform& t) const;

        G_HOST_DEVICE GTransform & operator*=(const GTransform& t);

        G_HOST_DEVICE explicit GTransform(const GFrame& frame);

        G_HOST_DEVICE explicit GTransform(GQuaternion q);

        G_HOST_DEVICE explicit operator GQuaternion() const;

        G_HOST_DEVICE void Decompose(GVector3f* T, GSquareMatrix<4>* R, GSquareMatrix<4>* S) const;

        template <typename T>
        G_HOST_DEVICE GNormal3<T> operator()(GNormal3<T>) const;

        template <typename T>
        G_HOST_DEVICE GPoint3<T> operator()(GPoint3<T> p) const;
        
        template <typename T>
        G_HOST_DEVICE inline GVector3<T> operator()(GVector3<T> v) const;

        G_HOST_DEVICE GBounds3f operator()(const GBounds3f& b) const;

        template <typename T>
        G_HOST_DEVICE inline GNormal3<T> ApplyInverse(GNormal3<T>) const;

        template <typename T>
        G_HOST_DEVICE inline GPoint3<T> ApplyInverse(GPoint3<T> p) const;

        template <typename T>
        G_HOST_DEVICE inline GVector3<T> ApplyInverse(GVector3<T> v) const;

        G_HOST_DEVICE inline GRay ApplyInverse(const GRay& r, GFloat* tMax = nullptr) const;

        G_HOST_DEVICE GRay operator()(const GRay& r, GFloat* tMax = nullptr) const;

        G_HOST_DEVICE GSurfaceInteraction operator()(const GSurfaceInteraction& si) const;

    private:
        // GTransform Private Members
        GSquareMatrix<4> m, mInv;
    };

    // GSquareMatrix Inline Functions
    template <int N>
    G_HOST_DEVICE inline GSquareMatrix<N> operator*(GFloat s, const GSquareMatrix<N>& m) {
        return m * s;
    }

    G_HOST_DEVICE inline GTransform Inverse(const GTransform& t) {
        return GTransform(t.GetInverseMatrix(), t.GetMatrix());
    }

    G_HOST_DEVICE inline GTransform Transpose(const GTransform& t) {
        return GTransform(Transpose(t.GetMatrix()), Transpose(t.GetInverseMatrix()));
    }

    G_HOST_DEVICE inline GTransform::GTransform(const GFrame& frame)
        : GTransform(GSquareMatrix<4>(frame.x.x, frame.x.y, frame.x.z, 0, frame.y.x, frame.y.y,
            frame.y.z, 0, frame.z.x, frame.z.y, frame.z.z, 0, 0, 0, 0,
            1)) {}

    G_HOST_DEVICE inline GTransform::GTransform(GQuaternion q) {
        GFloat xx = q.v.x * q.v.x, yy = q.v.y * q.v.y, zz = q.v.z * q.v.z;
        GFloat xy = q.v.x * q.v.y, xz = q.v.x * q.v.z, yz = q.v.y * q.v.z;
        GFloat wx = q.v.x * q.w, wy = q.v.y * q.w, wz = q.v.z * q.w;

        mInv[0][0] = 1 - 2 * (yy + zz);
        mInv[0][1] = 2 * (xy + wz);
        mInv[0][2] = 2 * (xz - wy);
        mInv[1][0] = 2 * (xy - wz);
        mInv[1][1] = 1 - 2 * (xx + zz);
        mInv[1][2] = 2 * (yz + wx);
        mInv[2][0] = 2 * (xz + wy);
        mInv[2][1] = 2 * (yz - wx);
        mInv[2][2] = 1 - 2 * (xx + yy);

        // Transpose since we are left-handed.  Ugh.
        m = Transpose(mInv);
    }


    template <typename T>
    G_HOST_DEVICE inline GNormal3<T> GTransform::operator()(GNormal3<T> n) const {
        T x = n.x, y = n.y, z = n.z;
        return GNormal3<T>(mInv[0][0] * x + mInv[1][0] * y + mInv[2][0] * z,
            mInv[0][1] * x + mInv[1][1] * y + mInv[2][1] * z,
            mInv[0][2] * x + mInv[1][2] * y + mInv[2][2] * z);
    }

    template <typename T>
    G_HOST_DEVICE inline GPoint3<T> GTransform::operator()(GPoint3<T> p) const {
        T xp = m[0][0] * p.x + m[0][1] * p.y + m[0][2] * p.z + m[0][3];
        T yp = m[1][0] * p.x + m[1][1] * p.y + m[1][2] * p.z + m[1][3];
        T zp = m[2][0] * p.x + m[2][1] * p.y + m[2][2] * p.z + m[2][3];
        T wp = m[3][0] * p.x + m[3][1] * p.y + m[3][2] * p.z + m[3][3];
        if (wp == 1)
            return GPoint3<T>(xp, yp, zp);
        else
            return GPoint3<T>(xp, yp, zp) / wp;
    }

    template <typename T>
    G_HOST_DEVICE inline GVector3<T> GTransform::operator()(GVector3<T> v) const {
        return GVector3<T>(m[0][0] * v.x + m[0][1] * v.y + m[0][2] * v.z,
            m[1][0] * v.x + m[1][1] * v.y + m[1][2] * v.z,
            m[2][0] * v.x + m[2][1] * v.y + m[2][2] * v.z);
    }

    template <typename T>
    G_HOST_DEVICE inline GNormal3<T> GTransform::ApplyInverse(GNormal3<T> n) const {
        T x = n.x, y = n.y, z = n.z;
        return GNormal3<T>(m[0][0] * x + m[1][0] * y + m[2][0] * z,
            m[0][1] * x + m[1][1] * y + m[2][1] * z,
            m[0][2] * x + m[1][2] * y + m[2][2] * z);
    }

    template <typename T>
    G_HOST_DEVICE inline GPoint3<T> GTransform::ApplyInverse(GPoint3<T> p) const {
        T x = p.x, y = p.y, z = p.z;
        T xp = (mInv[0][0] * x + mInv[0][1] * y) + (mInv[0][2] * z + mInv[0][3]);
        T yp = (mInv[1][0] * x + mInv[1][1] * y) + (mInv[1][2] * z + mInv[1][3]);
        T zp = (mInv[2][0] * x + mInv[2][1] * y) + (mInv[2][2] * z + mInv[2][3]);
        T wp = (mInv[3][0] * x + mInv[3][1] * y) + (mInv[3][2] * z + mInv[3][3]);
        //CHECK_NE(wp, 0);
        if (wp == 1)
            return GPoint3<T>(xp, yp, zp);
        else
            return GPoint3<T>(xp, yp, zp) / wp;
    }

    template <typename T>
    G_HOST_DEVICE inline GVector3<T> GTransform::ApplyInverse(GVector3<T> v) const {
        T x = v.x, y = v.y, z = v.z;
        return GVector3<T>(mInv[0][0] * x + mInv[0][1] * y + mInv[0][2] * z,
            mInv[1][0] * x + mInv[1][1] * y + mInv[1][2] * z,
            mInv[2][0] * x + mInv[2][1] * y + mInv[2][2] * z);
    }

    G_HOST_DEVICE inline GRay GTransform::ApplyInverse(const GRay& r, GFloat* tMax) const {
        GPoint3fi o = ApplyInverse(GPoint3fi(r.o));

        GVector3f d = ApplyInverse(r.d);
        // Offset ray origin to edge of error bounds and compute _tMax_
        GFloat lengthSquared = LengthSquared(d);
        if (lengthSquared > 0) {
            GVector3f oError(o.x.Width() / 2, o.y.Width() / 2, o.z.Width() / 2);
            GFloat dt = Dot(Abs(d), oError) / lengthSquared;
            o += d * dt;
            if (tMax)
                *tMax -= dt;
        }
        //return GRay(GPoint3f(o), d, r.time, r.medium);
       // return GRay(GPoint3f(o), d, r.time);
        return GRay(GPoint3f(o), d);
    }

    G_HOST_DEVICE inline GRay GTransform::operator()(const GRay& r, GFloat* tMax) const {
        GPoint3fi o = (*this)(GPoint3fi(r.o));
        GVector3f d = (*this)(r.d);
        // Offset ray origin to edge of error bounds and compute _tMax_
        if (GFloat lengthSquared = LengthSquared(d); lengthSquared > 0) {
            GFloat dt = Dot(Abs(d), o.Error()) / lengthSquared;
            o += d * dt;
            if (tMax)
                *tMax -= dt;
        }

        return GRay(GPoint3f(o), d);
    }


    // GTransform Function Declarations
    G_HOST_DEVICE GEXPORT GTransform Translate(GVector3f delta);

    G_HOST_DEVICE GEXPORT  GTransform Scale(GFloat x, GFloat y, GFloat z);

    G_HOST_DEVICE GEXPORT GTransform RotateX(GFloat theta);

    G_HOST_DEVICE GEXPORT GTransform RotateY(GFloat theta);

    G_HOST_DEVICE GEXPORT GTransform RotateZ(GFloat theta);

    G_HOST_DEVICE GEXPORT GTransform Rotate(GFloat sinTheta, GFloat cosTheta, GVector3f axis);
    G_HOST_DEVICE GEXPORT GTransform Rotate(GFloat theta, GVector3f axis);

    G_HOST_DEVICE GEXPORT GTransform LookAt(GPoint3f pos, GPoint3f look, GVector3f up);

    G_HOST_DEVICE GEXPORT GTransform Orthographic(GFloat znear, GFloat zfar);

    G_HOST_DEVICE GEXPORT GTransform Perspective(GFloat fov, GFloat znear, GFloat zfar);

    static void showTransform(GTransform& t) {
        const GSquareMatrix<4>& mat = t.GetMatrix();
        for (int i = 0; i < 4; i++)
            std::cout << mat[i][0] << " " << mat[i][1] << " " << mat[i][2] << " " << mat[i][3] << std::endl;
    }
}