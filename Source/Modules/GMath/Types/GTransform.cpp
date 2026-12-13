#include <GMath/Types/GTransform.h>
#include <GMath/Types/GTypeDeclaration.h>

namespace GMath {

    G_HOST_DEVICE GTransform::operator GQuaternion() const {
        GFloat trace = m[0][0] + m[1][1] + m[2][2];
        GQuaternion quat;
        if (trace > 0.f) {
            // Compute w from matrix trace, then xyz
            // 4w^2 = m[0][0] + m[1][1] + m[2][2] + m[3][3] (but m[3][3] == 1)
            GFloat s = std::sqrt(trace + 1.0f);
            quat.w = s / 2.0f;
            s = 0.5f / s;
            quat.v.x = (m[2][1] - m[1][2]) * s;
            quat.v.y = (m[0][2] - m[2][0]) * s;
            quat.v.z = (m[1][0] - m[0][1]) * s;
        }
        else {
            // Compute largest of $x$, $y$, or $z$, then remaining components
            const int nxt[3] = { 1, 2, 0 };
            GFloat q[3];
            int i = 0;
            if (m[1][1] > m[0][0])
                i = 1;
            if (m[2][2] > m[i][i])
                i = 2;
            int j = nxt[i];
            int k = nxt[j];
            GFloat s = SafeSqrt((m[i][i] - (m[j][j] + m[k][k])) + 1.0f);
            q[i] = s * 0.5f;
            if (s != 0.f)
                s = 0.5f / s;
            quat.w = (m[k][j] - m[j][k]) * s;
            q[j] = (m[j][i] + m[i][j]) * s;
            q[k] = (m[k][i] + m[i][k]) * s;
            quat.v.x = q[0];
            quat.v.y = q[1];
            quat.v.z = q[2];
        }
        return quat;
    }


    G_HOST_DEVICE void GTransform::Decompose(GVector3f* T, GSquareMatrix<4>* R, GSquareMatrix<4>* S) const {
        // Extract translation _T_ from transformation matrix
        T->x = m[0][3];
        T->y = m[1][3];
        T->z = m[2][3];

        // Compute new transformation matrix _M_ without translation
        GSquareMatrix<4> M = m;
        for (int i = 0; i < 3; ++i)
            M[i][3] = M[3][i] = 0.f;
        M[3][3] = 1.f;

        // Extract rotation _R_ from transformation matrix
        GFloat norm;
        int count = 0;
        *R = M;
        do {
            // Compute next matrix _Rnext_ in series
            GSquareMatrix<4> Rit = InvertOrExit(Transpose(*R));
            GSquareMatrix<4> Rnext = (*R + Rit) / 2;

            // Compute norm of difference between _R_ and _Rnext_
            norm = 0;
            for (int i = 0; i < 3; ++i) {
                GFloat n = std::abs((*R)[i][0] - Rnext[i][0]) +
                    std::abs((*R)[i][1] - Rnext[i][1]) +
                    std::abs((*R)[i][2] - Rnext[i][2]);
                norm = std::max(norm, n);
            }

            *R = Rnext;
        } while (++count < 100 && norm > .0001);
        // XXX TODO FIXME deal with flip...

        // Compute scale _S_ using rotation and original matrix
        *S = InvertOrExit(*R) * M;
    }


    G_HOST_DEVICE GBounds3f GTransform::operator()(const GBounds3f & b) const {
        GBounds3f bt;
        for (int i = 0; i < 8; ++i)
            bt = Union(bt, (*this)(b.Corner(i)));
        return bt;
    }

    G_HOST_DEVICE GTransform GTransform::operator*(const GTransform& t2) const {
        return GTransform(m * t2.m, t2.mInv * mInv);
    }

    G_HOST_DEVICE GTransform &GTransform::operator*=(const GTransform& t) {
        *this = *this * t;
        return *this;
    }

    G_HOST_DEVICE GTransform Translate(GVector3f delta) {
        GSquareMatrix<4> m(1, 0, 0, delta.x,
                          0, 1, 0, delta.y,
                          0, 0, 1, delta.z,
                          0, 0, 0, 1);
        GSquareMatrix<4> minv(1, 0, 0, -delta.x,
            0, 1, 0, -delta.y,
            0, 0, 1, -delta.z,
            0, 0, 0, 1);
        return GTransform(m, minv);
    }

    G_HOST_DEVICE GTransform Scale(GFloat x, GFloat y, GFloat z) {
        GSquareMatrix<4> m(x, 0, 0, 0,
                          0, y, 0, 0,
                          0, 0, z, 0,
                          0, 0, 0, 1);
        GSquareMatrix<4> minv(1 / x, 0,      0,      0,
                             0,     1 / y,  0,      0,
                             0,     0,      1 / z,  0,
                             0,     0,      0,      1);
        return GTransform(m, minv);
    }

    /*
     * Rodrigues' rotation formula
     */
    G_HOST_DEVICE GTransform Rotate(GFloat sinTheta, GFloat cosTheta, GVector3f axis) {
        GVector3f a = Normalize(axis);
        GSquareMatrix<4> m;
        // Compute rotation of first basis vector
        m[0][0] = a.x * a.x + (1 - a.x * a.x) * cosTheta;
        m[0][1] = a.x * a.y * (1 - cosTheta) - a.z * sinTheta;
        m[0][2] = a.x * a.z * (1 - cosTheta) + a.y * sinTheta;
        m[0][3] = 0;

        // Compute rotations of second and third basis vectors
        m[1][0] = a.x * a.y * (1 - cosTheta) + a.z * sinTheta;
        m[1][1] = a.y * a.y + (1 - a.y * a.y) * cosTheta;
        m[1][2] = a.y * a.z * (1 - cosTheta) - a.x * sinTheta;
        m[1][3] = 0;

        m[2][0] = a.x * a.z * (1 - cosTheta) - a.y * sinTheta;
        m[2][1] = a.y * a.z * (1 - cosTheta) + a.x * sinTheta;
        m[2][2] = a.z * a.z + (1 - a.z * a.z) * cosTheta;
        m[2][3] = 0;

        return GTransform(m, Transpose(m));
    }

    G_HOST_DEVICE GTransform Rotate(GFloat theta, GVector3f axis) {
        GFloat sinTheta = std::sin(Radians(theta));
        GFloat cosTheta = std::cos(Radians(theta));
        return Rotate(sinTheta, cosTheta, axis);
    }

    /*
     *         pbrt的坐标系是左手坐标系
     *         左手坐标系的核心是：
     *              拇指 X轴的正方向
     *              食指 Y轴的正方向
     *              中指 Z轴的正方向
     *              +θ = 顺时针
     *          右手坐标系的核心是：
     *              拇指 X轴的正方向
     *              食指 Y轴的正方向
     *              中指 Z轴的正方向
     *              +θ = 逆时针
     *         左手坐标系:
     *              y+    z+
     *              *    *
     *              *   *
     *              *  *
     *              * *
     *              * * * * * * *  x+
     *              绕轴顺时针旋转
     *              绕x轴顺时针旋转, 从y+往z+方向旋转, Alpha是与y轴的夹角, y = cos(Alpha), z = sin(Alpha).
     *              绕y轴顺时针旋转, 从z+往x+方向旋转  Alpha是与z轴的夹角, z = cos(Alpha), x = sin(Alpha).
     *              绕z轴顺时针旋转, 从x+往y+方向旋转  Alpha是与x轴的夹角, x = cos(Alpha), y = sin(Alpha).
     *         右手坐标系:
     *              z+    y+
     *              *    *
     *              *   *
     *              *  *
     *              * *
     *              * * * * * * *  x+
     *              绕轴逆时针旋转
     *              绕x轴逆时针旋转, 从y+往z+方向旋转, Alpha是与y轴的夹角, y = cos(Alpha), z = sin(Alpha).
     *              绕y轴逆时针旋转, 从z+往y+方向旋转  Alpha是与z轴的夹角, z = cos(Alpha), x = sin(Alpha).
     *              绕z轴逆时针旋转, 从y+往x+方向旋转  Alpha是与x轴的夹角, x = cos(Alpha), y = sin(Alpha).
     *        结论:
     *          左手和右手坐标系的旋转矩阵是一样的
     */

    /*
    * y = cos(Alpha)
    * z = sin(Alpha)
    * y' = cos(Alpha + Theta)
    * z' = sin(Alpha + Theta)
    * y' = y * cos(Theta) - z * sin(Theta)
    * z' = x * sin(Theta) + z * cos(Theta)
    * x' = x
    */
    G_HOST_DEVICE GTransform RotateX(GFloat theta) {
        GFloat sinTheta = std::sin(Radians(theta));
        GFloat cosTheta = std::cos(Radians(theta));
        GSquareMatrix<4> m(
                1,          0,          0,              0,
                0,          cosTheta,   -sinTheta,      0,
                0,          sinTheta,   cosTheta,       0,
                0,          0,          0,              1);
        return GTransform(m, Transpose(m));
    }
    // clang-format on

    /*
    * x = sin(Alpha)
    * z = cos(Alpha)
    * x' = sin(Alpha + Theta)
    * z' = cos(Alpha + Theta)
    * x' =  x * cos(Theta) + z * sin(Theta)
    * z' = -x * sin(Theta) + z * cos(Theta)
    * y' = y
    */
    G_HOST_DEVICE GTransform RotateY(GFloat theta) {
        GFloat sinTheta = std::sin(Radians(theta));
        GFloat cosTheta = std::cos(Radians(theta));
        GSquareMatrix<4> m(
                cosTheta,   0,          sinTheta,    0,
                0,          1,          0,           0,
                -sinTheta,  0,          cosTheta,    0,
                0,          0,          0,           1);
        return GTransform(m, Transpose(m));
    }

    /*
    * x = cos(Alpha)
    * y = sin(Alpha)
    * x' = cos(Alpha + Theta)
    * y' = sin(Alpha + Theta)
    * x' = x * cos(Theta) - y * sin(Theta)
    * y' = x * sin(Theta) - y * cos(Theta)
    * z' = z
    */
    G_HOST_DEVICE GTransform RotateZ(GFloat theta) {
        GFloat sinTheta = std::sin(Radians(theta));
        GFloat cosTheta = std::cos(Radians(theta));
        GSquareMatrix<4> m(
                cosTheta,   -sinTheta,  0,      0,
                sinTheta,   cosTheta,   0,      0,
                0,          0,          1,      0,
                0,          0,          0,      1);
        return GTransform(m, Transpose(m));
    }
    // clang-format on

    G_HOST_DEVICE GTransform LookAt(GPoint3f pos, GPoint3f look, GVector3f up) {
        GSquareMatrix<4> worldFromCamera;
        // Initialize fourth column of viewing matrix
        worldFromCamera[0][3] = pos.x;
        worldFromCamera[1][3] = pos.y;
        worldFromCamera[2][3] = pos.z;
        worldFromCamera[3][3] = 1;

        GVector3f dir = Normalize(look - pos);
        GVector3f right = Normalize(Cross(Normalize(up), dir));
        GVector3f newUp = Cross(dir, right);
        worldFromCamera[0][0] = right.x;
        worldFromCamera[1][0] = right.y;
        worldFromCamera[2][0] = right.z;
        worldFromCamera[3][0] = 0.;
        worldFromCamera[0][1] = newUp.x;
        worldFromCamera[1][1] = newUp.y;
        worldFromCamera[2][1] = newUp.z;
        worldFromCamera[3][1] = 0.;
        worldFromCamera[0][2] = dir.x;
        worldFromCamera[1][2] = dir.y;
        worldFromCamera[2][2] = dir.z;
        worldFromCamera[3][2] = 0.;

        GSquareMatrix<4> cameraFromWorld = Inverse(worldFromCamera);
        return GTransform(cameraFromWorld, worldFromCamera);
    }

    G_HOST_DEVICE GTransform Orthographic(GFloat zNear, GFloat zFar) {
        return Scale(1, 1, 1 / (zFar - zNear)) * Translate(GVector3f(0, 0, -zNear));
    }

    G_HOST_DEVICE GTransform Perspective(GFloat fov, GFloat n, GFloat f) {
        // Perform projective divide for perspective projection
        GSquareMatrix<4> persp(1, 0, 0, 0,
                              0, 1, 0, 0,
                              0, 0, f / (f - n), -f * n / (f - n),
                              0, 0, 1, 0);

        // Scale canonical perspective view to specified field of view
        GFloat invTanAng = 1 / std::tan(Radians(fov) / 2);
        return Scale(invTanAng, invTanAng, 1) * GTransform(persp);
    }

    G_HOST_DEVICE GSurfaceInteraction GTransform::operator()(const GSurfaceInteraction& si) const {
        GSurfaceInteraction ret;
        const GTransform& t = *this;

        ret.pi = t(si.pi);
        ret.wo = Normalize(t(si.wo));

        ret.uv = si.uv;
        ret.shading.n = t(si.shading.n);
        ret.shading.dpdu = t(si.shading.dpdu);
        ret.shading.dpdv = t(si.shading.dpdv);
        ret.shading.dndu = t(si.shading.dndu);
        ret.shading.dndv = t(si.shading.dndv);

        ret.geometry.n = t(si.geometry.n);
        ret.geometry.dpdu = t(si.geometry.dpdu);
        ret.geometry.dpdv = t(si.geometry.dpdv);
        ret.geometry.dndu = t(si.geometry.dndu);
        ret.geometry.dndv = t(si.geometry.dndv);

        //ret.material = si.material;
        return ret;
    }
}