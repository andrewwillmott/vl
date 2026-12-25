/*
    File:       TestMixed.cpp

    Function:   Tests for the mixed float/double variant (VLfd.hpp), where
                double-precision matrices transform float vectors.

    Copyright:  Andrew Willmott
*/

#include "VLfd.hpp"
#include "UnitTest.hpp"

namespace
{
    const double kEps = 1e-5;   // results are float vectors
}

VLT_TEST(TestMixed234)
{
    Mat2d m2(1, 2, 3, 4);
    Mat3d m3(2, 0, 1,
             1, 3, 2,
             1, 1, 2);
    Mat4d m4(vl_I);
    m4(0, 3) = 5;

    Vec2f v2(1, -1);
    Vec3f v3(1, -1, 2);
    Vec4f v4(1, 2, 3, 1);

    VLT_CHECK_VEC_NEAR(m2 * v2, Vec2f(-1, -1), kEps);
    VLT_CHECK_VEC_NEAR(v2 * m2, Vec2f(-2, -2), kEps);
    VLT_CHECK_VEC_NEAR(m3 * v3, Vec3f(4, 2, 4), kEps);
    VLT_CHECK_VEC_NEAR(v3 * m3, Vec3f(3, -1, 3), kEps);
    VLT_CHECK_VEC_NEAR(m4 * v4, Vec4f(6, 2, 3, 1), kEps);
    VLT_CHECK_VEC_NEAR(v4 * trans(m4), Vec4f(6, 2, 3, 1), kEps);

    Vec2f u2(v2);
    u2 *= m2;
    VLT_CHECK_VEC_NEAR(u2, v2 * m2, kEps);
    Vec3f u3(v3);
    u3 *= m3;
    VLT_CHECK_VEC_NEAR(u3, v3 * m3, kEps);
    Vec4f u4(v4);
    u4 *= m4;
    VLT_CHECK_VEC_NEAR(u4, v4 * m4, kEps);

    // Double matrix precision is retained through the transform
    Mat3d rot = CRot3d(Vec3d(0, 0, 1), 1e-4);
    Vec3f p(1, 0, 0);
    for (int i = 0; i < 10; i++)
        p = rot * p;
    VLT_CHECK_NEAR(p.y, sin(1e-3), 1e-6);
}

VLT_TEST(TestMixedN)
{
    Matd m(2, 3, 1.0, 2.0, 3.0, 4.0, 5.0, 6.0);
    Vecf v3({ 1, 0, -1 });
    Vecf v2({ 2, 1 });

    VLT_CHECK_VEC_NEAR(m * v3, Vec2f(-2, -2), kEps);
    VLT_CHECK_VEC_NEAR(v2 * m, Vec3f(6, 9, 12), kEps);

    Vecf r(2);
    Multiply(m, v3, r);
    VLT_CHECK_VEC_NEAR(r, Vec2f(-2, -2), kEps);
    Vecf r3(3);
    Multiply(v2, m, r3);
    VLT_CHECK_VEC_NEAR(r3, Vec3f(6, 9, 12), kEps);

    Vecd vd({ 1.0, 2.0, 3.0 });
    VLT_CHECK_NEAR(dot(vd, Vecf({ 1, 1, 1 })), 6, kEps);

    Vecf acc({ 1, 1, 1 });
    MultiplyAccum(vd, 2.0f, acc);
    VLT_CHECK_VEC_NEAR(acc, Vec3f(3, 5, 7), kEps);

    Matf o(2, 3);
    OuterProduct(v2, v3, o);
    VLT_CHECK_MAT_NEAR(o, Matf(2, 3, 2.0, 0.0, -2.0, 1.0, 0.0, -1.0), kEps);

    Matd sq(3, 3, 2.0, 0.0, 1.0, 1.0, 3.0, 2.0, 1.0, 1.0, 2.0);
    Vecf w(v3);
    w *= sq;
    VLT_CHECK_VEC_NEAR(w, v3 * sq, kEps);

    // Slices
    VLT_CHECK_VEC_NEAR(transpose(sq) * col(sq, 0), trans(sq) * Vecd(col(sq, 0)), kEps);
}

VLT_TEST(TestMixedSolve)
{
    Matd A(4, 4,
           29.0,  2.0,  3.0,  0.0,
            2.0, 29.0,  0.0,  5.0,
            3.0,  0.0, 29.0,  6.0,
            0.0,  5.0,  6.0, 29.0);
    Vecf xTrue({ 1, 2, 3, 4 });
    Vecf b = A * xTrue;

    Vecf x(b);
    SolveOverRelax(A, x, b, 1e-8, 1.1);
    VLT_CHECK_VEC_NEAR(x, xTrue, 1e-4);

    x = b;
    int steps = 100;
    SolveConjGrad(A, x, b, 1e-8f, &steps);
    VLT_CHECK_VEC_NEAR(x, xTrue, 1e-4);
}
