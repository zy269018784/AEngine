#pragma once
#include <Math/GSquareMatrix.h>
#include <Math/Quaternion.h>
#include <Util/Optional.h>
#include <Type/Types.h>
#include <Math/Math.h>
#include <Type/Point3fi.h>
#include <Util/Frame.h>
#include <GRay/GRay.h>
#include <Intersection/SurfaceInteraction.h>
namespace Render
{
    class GTransform {
    public:
        // 默认构造函数
        GTransform() = default;

        // 构造函数
        GTransform(const GSquareMatrix<4>& m) : m(m) {
                Optional<GSquareMatrix<4>> inv = Inverse(m);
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

        // 构造函数
        GTransform(const GFloat mat[4][4]) : GTransform(GSquareMatrix<4>(mat)) {}

        // 构造函数
        GTransform(const GSquareMatrix<4>& m, const GSquareMatrix<4>& mInv) : m(m), mInv(mInv) {}

        const GSquareMatrix<4>& GetMatrix() const { return m; }

        const GSquareMatrix<4>& GetInverseMatrix() const { return mInv; }

        bool IsIdentity() const { return m.IsIdentity(); }

        bool operator==(const GTransform& t) const { return t.m == m; }
        
        bool operator!=(const GTransform& t) const { return t.m != m; }

        GTransform operator*(const GTransform& t) const;

        GTransform & operator*=(const GTransform& t);

        explicit GTransform(const Frame& frame);

        // 四元数
        explicit GTransform(Quaternion q);

        // 四元数
        explicit operator Quaternion() const;

        // 四元数
        void Decompose(Vector3f* T, GSquareMatrix<4>* R, GSquareMatrix<4>* S) const;

        template <typename T>
        GNormal3<T> operator()(GNormal3<T>) const;

        template <typename T>
        GPoint3<T> operator()(GPoint3<T> p) const;
        
        template <typename T>
        inline GVector3<T> operator()(GVector3<T> v) const;

        GBounds3f operator()(const GBounds3f& b) const;

        template <typename T>
        inline GNormal3<T> ApplyInverse(GNormal3<T>) const;

        template <typename T>
        inline GPoint3<T> ApplyInverse(GPoint3<T> p) const;

        template <typename T>
        inline GVector3<T> ApplyInverse(GVector3<T> v) const;

        inline GRay ApplyInverse(const GRay& r, GFloat* tMax = nullptr) const;

        GRay operator()(const GRay& r, GFloat* tMax = nullptr) const;

        SurfaceInteraction operator()(const SurfaceInteraction& si) const;

    private:
        // GTransform Private Members
        GSquareMatrix<4> m, mInv;
    };

    // GSquareMatrix Inline Functions
    template <int N>
    inline GSquareMatrix<N> operator*(GFloat s, const GSquareMatrix<N>& m) {
        return m * s;
    }

    inline GTransform Inverse(const GTransform& t) {
        return GTransform(t.GetInverseMatrix(), t.GetMatrix());
    }

    inline GTransform Transpose(const GTransform& t) {
        return GTransform(Transpose(t.GetMatrix()), Transpose(t.GetInverseMatrix()));
    }

    CPU_GPU
        inline GTransform::GTransform(const Frame& frame) 
        : GTransform(GSquareMatrix<4>(frame.x.x, frame.x.y, frame.x.z, 0, frame.y.x, frame.y.y,
            frame.y.z, 0, frame.z.x, frame.z.y, frame.z.z, 0, 0, 0, 0,
            1)) {}

    inline GTransform::GTransform(Quaternion q) {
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
    inline GNormal3<T> GTransform::operator()(GNormal3<T> n) const {
        T x = n.x, y = n.y, z = n.z;
        return GNormal3<T>(mInv[0][0] * x + mInv[1][0] * y + mInv[2][0] * z,
            mInv[0][1] * x + mInv[1][1] * y + mInv[2][1] * z,
            mInv[0][2] * x + mInv[1][2] * y + mInv[2][2] * z);
    }

    template <typename T>
    inline GPoint3<T> GTransform::operator()(GPoint3<T> p) const {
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
    inline GVector3<T> GTransform::operator()(GVector3<T> v) const {
        return GVector3<T>(m[0][0] * v.x + m[0][1] * v.y + m[0][2] * v.z,
            m[1][0] * v.x + m[1][1] * v.y + m[1][2] * v.z,
            m[2][0] * v.x + m[2][1] * v.y + m[2][2] * v.z);
    }

    template <typename T>
    inline GNormal3<T> GTransform::ApplyInverse(GNormal3<T> n) const {
        T x = n.x, y = n.y, z = n.z;
        return GNormal3<T>(m[0][0] * x + m[1][0] * y + m[2][0] * z,
            m[0][1] * x + m[1][1] * y + m[2][1] * z,
            m[0][2] * x + m[1][2] * y + m[2][2] * z);
    }

    template <typename T>
    inline GPoint3<T> GTransform::ApplyInverse(GPoint3<T> p) const {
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
    inline GVector3<T> GTransform::ApplyInverse(GVector3<T> v) const {
        T x = v.x, y = v.y, z = v.z;
        return GVector3<T>(mInv[0][0] * x + mInv[0][1] * y + mInv[0][2] * z,
            mInv[1][0] * x + mInv[1][1] * y + mInv[1][2] * z,
            mInv[2][0] * x + mInv[2][1] * y + mInv[2][2] * z);
    }

    inline GRay GTransform::ApplyInverse(const GRay& r, GFloat* tMax) const {
        Point3fi o = ApplyInverse(Point3fi(r.o));

        Vector3f d = ApplyInverse(r.d);
        // Offset ray origin to edge of error bounds and compute _tMax_
        GFloat lengthSquared = LengthSquared(d);
        if (lengthSquared > 0) {
            Vector3f oError(o.x.Width() / 2, o.y.Width() / 2, o.z.Width() / 2);
            GFloat dt = Dot(Abs(d), oError) / lengthSquared;
            o += d * dt;
            if (tMax)
                *tMax -= dt;
        }
        //return GRay(Point3f(o), d, r.time, r.medium);
       // return GRay(Point3f(o), d, r.time);
        return GRay(Point3f(o), d);
    }

    inline GRay GTransform::operator()(const GRay& r, GFloat* tMax) const {
        Point3fi o = (*this)(Point3fi(r.o));
        Vector3f d = (*this)(r.d);
        // Offset ray origin to edge of error bounds and compute _tMax_
        if (GFloat lengthSquared = LengthSquared(d); lengthSquared > 0) {
            GFloat dt = Dot(Abs(d), o.Error()) / lengthSquared;
            o += d * dt;
            if (tMax)
                *tMax -= dt;
        }

        //return GRay(Point3f(o), d, r.time, r.medium);
        return GRay(Point3f(o), d);
    }


    // GTransform Function Declarations
    GTransform Translate(Vector3f delta);

    GTransform Scale(GFloat x, GFloat y, GFloat z);

    GTransform RotateX(GFloat theta);

    GTransform RotateY(GFloat theta);

    GTransform RotateZ(GFloat theta);

    GTransform Rotate(GFloat sinTheta, GFloat cosTheta, Vector3f axis);
    GTransform Rotate(GFloat theta, Vector3f axis);

    GTransform LookAt(Point3f pos, Point3f look, Vector3f up);

    GTransform Orthographic(GFloat znear, GFloat zfar);

    GTransform Perspective(GFloat fov, GFloat znear, GFloat zfar);

    static void showTransform(GTransform& t) {
        const GSquareMatrix<4>& mat = t.GetMatrix();
        for (int i = 0; i < 4; i++)
            cout << mat[i][0] << " " << mat[i][1] << " " << mat[i][2] << " " << mat[i][3] << endl;
    }
}