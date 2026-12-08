#pragma once
#include <GMath/Types/BasicTypes.h>
#include <GCore/Container/GSpan.h>
#include <string>

namespace GMath {
    // SquareMatrix Definition
    template <int N>
    class SquareMatrix {
    public:
        // SquareMatrix Public Methods
        static SquareMatrix Zero() {
            SquareMatrix m;
            for (int i = 0; i < N; ++i)
                for (int j = 0; j < N; ++j)
                    m.m[i][j] = 0.f;
            return m;
        }


        SquareMatrix() {
            for (int i = 0; i < N; ++i)
                for (int j = 0; j < N; ++j)
                    m[i][j] = (i == j) ? 1.f : 0.f;
        }
        
        SquareMatrix(const GFloat mat[N][N]) {
            for (int i = 0; i < N; ++i)
                for (int j = 0; j < N; ++j)
                    m[i][j] = mat[i][j];
        }

        SquareMatrix(GCore::Span<const GFloat> t);

        template <typename... Args>
        SquareMatrix(GFloat v, Args... args) {
            static_assert(1 + sizeof...(Args) == N * N,
                "Incorrect number of values provided to SquareMatrix constructor");
            Init<N>(m, 0, 0, v, args...);
        }
        template <typename... Args>
        static SquareMatrix Diag(GFloat v, Args... args) {
            static_assert(1 + sizeof...(Args) == N,
                "Incorrect number of values provided to SquareMatrix::Diag");
            SquareMatrix m;
            InitDiag<N>(m.m, 0, v, args...);
            return m;
        }

        bool IsIdentity() const;

        SquareMatrix operator+(const SquareMatrix& m) const {
            SquareMatrix r = *this;
            for (int i = 0; i < N; ++i)
                for (int j = 0; j < N; ++j)
                    r.m[i][j] += m.m[i][j];
            return r;
        }

        SquareMatrix operator*(GFloat s) const {
            SquareMatrix r = *this;
            for (int i = 0; i < N; ++i)
                for (int j = 0; j < N; ++j)
                    r.m[i][j] *= s;
            return r;
        }

        SquareMatrix operator/(GFloat s) const {
            SquareMatrix r = *this;
            for (int i = 0; i < N; ++i)
                for (int j = 0; j < N; ++j)
                    r.m[i][j] /= s;
            return r;
        }

        bool operator==(const SquareMatrix<N>& m2) const {
            for (int i = 0; i < N; ++i)
                for (int j = 0; j < N; ++j)
                    if (m[i][j] != m2.m[i][j])
                        return false;
            return true;
        }

        bool operator!=(const SquareMatrix<N>& m2) const {
            for (int i = 0; i < N; ++i)
                for (int j = 0; j < N; ++j)
                    if (m[i][j] != m2.m[i][j])
                        return true;
            return false;
        }

        bool operator<(const SquareMatrix<N>& m2) const {
            for (int i = 0; i < N; ++i)
                for (int j = 0; j < N; ++j) {
                    if (m[i][j] < m2.m[i][j])
                        return true;
                    if (m[i][j] > m2.m[i][j])
                        return false;
                }
            return false;
        }

        GCore::Span<const GFloat> operator[](int i) const { return m[i]; }
        
        GCore::Span<GFloat> operator[](int i) { return GCore::Span<GFloat>(m[i]); }
    private:
        GFloat m[N][N];
    };
    
    template <int N>
    inline bool SquareMatrix<N>::IsIdentity() const {
        for (int i = 0; i < N; ++i)
            for (int j = 0; j < N; ++j) {
                if (i == j) {
                    if (m[i][j] != 1)
                        return false;
                }
                else if (m[i][j] != 0)
                    return false;
            }
        return true;
    }

    template <int N>
    inline SquareMatrix<N> Transpose(const SquareMatrix<N>& m) {
        SquareMatrix<N> r;
        for (int i = 0; i < N; ++i)
            for (int j = 0; j < N; ++j)
                r[i][j] = m[j][i];
        return r;
    }
    
    template <int N>
    inline GFloat Determinant(const SquareMatrix<N>& m) {
        SquareMatrix<N - 1> sub;
        GFloat det = 0;
        // Inefficient, but we don't currently use N>4 anyway..
        for (int i = 0; i < N; ++i) {
            // Sub-matrix without row 0 and column i
            for (int j = 0; j < N - 1; ++j)
                for (int k = 0; k < N - 1; ++k)
                    sub[j][k] = m[j + 1][k < i ? k : k + 1];

            GFloat sign = (i & 1) ? -1 : 1;
            det += sign * m[0][i] * Determinant(sub);
        }
        return det;
    }

    // 1������ʽ��ֵ
    template <>
    inline GFloat Determinant(const SquareMatrix<1>& m) {
        return m[0][0];
    }

    // 2������ʽ��ֵ
    template <>
    inline GFloat Determinant(const SquareMatrix<2>& m) {
        return DifferenceOfProducts(m[0][0], m[1][1], m[0][1], m[1][0]);
    }

    // 3������ʽ��ֵ
    template <>
    inline GFloat Determinant(const SquareMatrix<3>& m) {
        GFloat minor12 = DifferenceOfProducts(m[1][1], m[2][2], m[1][2], m[2][1]);
        GFloat minor02 = DifferenceOfProducts(m[1][0], m[2][2], m[1][2], m[2][0]);
        GFloat minor01 = DifferenceOfProducts(m[1][0], m[2][1], m[1][1], m[2][0]);
        return FMA(m[0][2], minor01,
            DifferenceOfProducts(m[0][0], minor12, m[0][1], minor02));
    }

    // 4������ʽ��ֵ
    template <>
    inline GFloat Determinant(const SquareMatrix<4>& m) {
        GFloat s0 = DifferenceOfProducts(m[0][0], m[1][1], m[1][0], m[0][1]);
        GFloat s1 = DifferenceOfProducts(m[0][0], m[1][2], m[1][0], m[0][2]);
        GFloat s2 = DifferenceOfProducts(m[0][0], m[1][3], m[1][0], m[0][3]);

        GFloat s3 = DifferenceOfProducts(m[0][1], m[1][2], m[1][1], m[0][2]);
        GFloat s4 = DifferenceOfProducts(m[0][1], m[1][3], m[1][1], m[0][3]);
        GFloat s5 = DifferenceOfProducts(m[0][2], m[1][3], m[1][2], m[0][3]);

        GFloat c0 = DifferenceOfProducts(m[2][0], m[3][1], m[3][0], m[2][1]);
        GFloat c1 = DifferenceOfProducts(m[2][0], m[3][2], m[3][0], m[2][2]);
        GFloat c2 = DifferenceOfProducts(m[2][0], m[3][3], m[3][0], m[2][3]);

        GFloat c3 = DifferenceOfProducts(m[2][1], m[3][2], m[3][1], m[2][2]);
        GFloat c4 = DifferenceOfProducts(m[2][1], m[3][3], m[3][1], m[2][3]);
        GFloat c5 = DifferenceOfProducts(m[2][2], m[3][3], m[3][2], m[2][3]);

        return (DifferenceOfProducts(s0, c5, s1, c4) + DifferenceOfProducts(s2, c3, -s3, c2) +
            DifferenceOfProducts(s5, c0, s4, c1));
    }

    // N���������
    template <int N>
    //inline Optional<SquareMatrix<N>> Inverse(const SquareMatrix<N>& m)
    inline SquareMatrix<N> Inverse(const SquareMatrix<N>& m) {
        int indxc[N], indxr[N];
        int ipiv[N] = { 0 };
        GFloat minv[N][N];
        for (int i = 0; i < N; ++i)
            for (int j = 0; j < N; ++j)
                minv[i][j] = m[i][j];
        for (int i = 0; i < N; i++) {
            int irow = 0, icol = 0;
            GFloat big = 0.f;
            // Choose pivot
            for (int j = 0; j < N; j++) {
                if (ipiv[j] != 1) {
                    for (int k = 0; k < N; k++) {
                        if (ipiv[k] == 0) {
                            if (std::abs(minv[j][k]) >= big) {
                                big = std::abs(minv[j][k]);
                                irow = j;
                                icol = k;
                            }
                        }
                        else if (ipiv[k] > 1)
                            return {};  // singular
                    }
                }
            }
            ++ipiv[icol];
            // Swap rows _irow_ and _icol_ for pivot
            if (irow != icol) {
                for (int k = 0; k < N; ++k)
                    Swap(minv[irow][k], minv[icol][k]);
            }
            indxr[i] = irow;
            indxc[i] = icol;
            if (minv[icol][icol] == 0.f)
                return {};  // singular

            // Set $m[icol][icol]$ to one by scaling row _icol_ appropriately
            GFloat pivinv = 1. / minv[icol][icol];
            minv[icol][icol] = 1.;
            for (int j = 0; j < N; j++)
                minv[icol][j] *= pivinv;

            // Subtract this row from others to zero out their columns
            for (int j = 0; j < N; j++) {
                if (j != icol) {
                    GFloat save = minv[j][icol];
                    minv[j][icol] = 0;
                    for (int k = 0; k < N; k++)
                        minv[j][k] = FMA(-minv[icol][k], save, minv[j][k]);
                }
            }
        }
        // Swap columns to reflect permutation
        for (int j = N - 1; j >= 0; j--) {
            if (indxr[j] != indxc[j]) {
                for (int k = 0; k < N; k++)
                    Swap(minv[k][indxr[j]], minv[k][indxc[j]]);
            }
        }
        return SquareMatrix<N>(minv);
    }

    template <int N>
    SquareMatrix<N> InvertOrExit(const SquareMatrix<N>& m) {
        Optional<SquareMatrix<N>> inv = Inverse(m);
        return *inv;
    }

    // 3���������
    template <>
    //inline Optional<SquareMatrix<3>> Inverse(const SquareMatrix<3>& m)
    inline SquareMatrix<3> Inverse(const SquareMatrix<3>& m) {
        GFloat det = Determinant(m);
        if (det == 0)
            return {};
        GFloat invDet = 1 / det;

        SquareMatrix<3> r;

        r[0][0] = invDet * DifferenceOfProducts(m[1][1], m[2][2], m[1][2], m[2][1]);
        r[1][0] = invDet * DifferenceOfProducts(m[1][2], m[2][0], m[1][0], m[2][2]);
        r[2][0] = invDet * DifferenceOfProducts(m[1][0], m[2][1], m[1][1], m[2][0]);
        r[0][1] = invDet * DifferenceOfProducts(m[0][2], m[2][1], m[0][1], m[2][2]);
        r[1][1] = invDet * DifferenceOfProducts(m[0][0], m[2][2], m[0][2], m[2][0]);
        r[2][1] = invDet * DifferenceOfProducts(m[0][1], m[2][0], m[0][0], m[2][1]);
        r[0][2] = invDet * DifferenceOfProducts(m[0][1], m[1][2], m[0][2], m[1][1]);
        r[1][2] = invDet * DifferenceOfProducts(m[0][2], m[1][0], m[0][0], m[1][2]);
        r[2][2] = invDet * DifferenceOfProducts(m[0][0], m[1][1], m[0][1], m[1][0]);

        return r;
    }

    // 4���������
    template <>
   // inline Optional<SquareMatrix<4>> Inverse(const SquareMatrix<4>& m) {
    inline SquareMatrix<4> Inverse(const SquareMatrix<4>&m) {
        // Via: https://github.com/google/ion/blob/master/ion/math/matrixutils.cc,
        // (c) Google, Apache license.

        // For 4x4 do not compute the adjugate as the transpose of the cofactor
        // matrix, because this results in extra work. Several calculations can be
        // shared across the sub-determinants.
        //
        // This approach is explained in David Eberly's Geometric Tools book,
        // excerpted here:
        //   http://www.geometrictools.com/Documentation/LaplaceExpansionTheorem.pdf
        GFloat s0 = DifferenceOfProducts(m[0][0], m[1][1], m[1][0], m[0][1]);
        GFloat s1 = DifferenceOfProducts(m[0][0], m[1][2], m[1][0], m[0][2]);
        GFloat s2 = DifferenceOfProducts(m[0][0], m[1][3], m[1][0], m[0][3]);

        GFloat s3 = DifferenceOfProducts(m[0][1], m[1][2], m[1][1], m[0][2]);
        GFloat s4 = DifferenceOfProducts(m[0][1], m[1][3], m[1][1], m[0][3]);
        GFloat s5 = DifferenceOfProducts(m[0][2], m[1][3], m[1][2], m[0][3]);

        GFloat c0 = DifferenceOfProducts(m[2][0], m[3][1], m[3][0], m[2][1]);
        GFloat c1 = DifferenceOfProducts(m[2][0], m[3][2], m[3][0], m[2][2]);
        GFloat c2 = DifferenceOfProducts(m[2][0], m[3][3], m[3][0], m[2][3]);

        GFloat c3 = DifferenceOfProducts(m[2][1], m[3][2], m[3][1], m[2][2]);
        GFloat c4 = DifferenceOfProducts(m[2][1], m[3][3], m[3][1], m[2][3]);
        GFloat c5 = DifferenceOfProducts(m[2][2], m[3][3], m[3][2], m[2][3]);

        GFloat determinant = InnerProduct(s0, c5, -s1, c4, s2, c3, s3, c2, s5, c0, -s4, c1);
        if (determinant == 0)
            return {};
        GFloat s = 1 / determinant;

        GFloat inv[4][4] = { {s * InnerProduct(m[1][1], c5, m[1][3], c3, -m[1][2], c4),
                            s * InnerProduct(-m[0][1], c5, m[0][2], c4, -m[0][3], c3),
                            s * InnerProduct(m[3][1], s5, m[3][3], s3, -m[3][2], s4),
                            s * InnerProduct(-m[2][1], s5, m[2][2], s4, -m[2][3], s3)},

                           {s * InnerProduct(-m[1][0], c5, m[1][2], c2, -m[1][3], c1),
                            s * InnerProduct(m[0][0], c5, m[0][3], c1, -m[0][2], c2),
                            s * InnerProduct(-m[3][0], s5, m[3][2], s2, -m[3][3], s1),
                            s * InnerProduct(m[2][0], s5, m[2][3], s1, -m[2][2], s2)},

                           {s * InnerProduct(m[1][0], c4, m[1][3], c0, -m[1][1], c2),
                            s * InnerProduct(-m[0][0], c4, m[0][1], c2, -m[0][3], c0),
                            s * InnerProduct(m[3][0], s4, m[3][3], s0, -m[3][1], s2),
                            s * InnerProduct(-m[2][0], s4, m[2][1], s2, -m[2][3], s0)},

                           {s * InnerProduct(-m[1][0], c3, m[1][1], c1, -m[1][2], c0),
                            s * InnerProduct(m[0][0], c3, m[0][2], c0, -m[0][1], c1),
                            s * InnerProduct(-m[3][0], s3, m[3][1], s1, -m[3][2], s0),
                            s * InnerProduct(m[2][0], s3, m[2][2], s0, -m[2][1], s1)} };

        return SquareMatrix<4>(inv);
    }

    template <int N>
    inline SquareMatrix<N> operator*(const SquareMatrix<N>& m1,
        const SquareMatrix<N>& m2) {
        SquareMatrix<N> r;
        for (int i = 0; i < N; ++i)
            for (int j = 0; j < N; ++j) {
                r[i][j] = 0;
                for (int k = 0; k < N; ++k)
                    r[i][j] = FMA(m1[i][k], m2[k][j], r[i][j]);
            }
        return r;
    }

    template <>
    inline SquareMatrix<4> operator*(const SquareMatrix<4>& m1,
        const SquareMatrix<4>& m2) {
        SquareMatrix<4> r;
        for (int i = 0; i < 4; ++i)
            for (int j = 0; j < 4; ++j)
                r[i][j] = InnerProduct(m1[i][0], m2[0][j], m1[i][1], m2[1][j], m1[i][2],
                    m2[2][j], m1[i][3], m2[3][j]);
        return r;
    }

    // 3�׾���˷�
    template <>
    inline SquareMatrix<3> operator*(const SquareMatrix<3>& m1,
        const SquareMatrix<3>& m2) {
        SquareMatrix<3> r;
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j)
                r[i][j] =
                InnerProduct(m1[i][0], m2[0][j], m1[i][1], m2[1][j], m1[i][2], m2[2][j]);
        return r;
    }

    template <int N>
    inline SquareMatrix<N>::SquareMatrix(GCore::Span<const GFloat> t) {
        for (int i = 0; i < N * N; ++i)
            m[i / N][i % N] = t[i];
    }
}
