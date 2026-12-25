/*
    File:       TestInt.cpp

    Function:   Tests for the integer variant of VL (VLi.hpp): Vec[234]i,
                Mat[234]i, Veci, Mati, Voli. Integer results are exact, so
                these use exact comparisons throughout.

    Copyright:  Andrew Willmott
*/

#include "VLi.hpp"
#include "UnitTest.hpp"
#include "TestHelpers.hpp"

#include <string.h>

VLT_TEST(TestVec234i)
{
    Vec2i a2(1, 2);
    Vec3i a3(1, 2, 3);
    Vec4i a4(1, 2, 3, 4);

    VLT_CHECK_VEC_EQUAL(a2 + Vec2i(3, 4), Vec2i(4, 6));
    VLT_CHECK_VEC_EQUAL(a3 * 3, Vec3i(3, 6, 9));
    VLT_CHECK_VEC_EQUAL(3 * a3, Vec3i(3, 6, 9));
    VLT_CHECK_VEC_EQUAL(a4 - Vec4i(vl_1), Vec4i(0, 1, 2, 3));
    VLT_CHECK_VEC_EQUAL(-a4, Vec4i(-1, -2, -3, -4));

    // Integer division truncates
    VLT_CHECK_VEC_EQUAL(Vec3i(7, -7, 8) / 2, Vec3i(3, -3, 4));
    VLT_CHECK_VEC_EQUAL(Vec2i(7, 9) / Vec2i(2, 4), Vec2i(3, 2));

    VLT_CHECK_EQUAL(dot(a3, Vec3i(4, -5, 6)), 12);
    VLT_CHECK_EQUAL(sqrlen(a4), 30);
    VLT_CHECK_EQUAL(sum(a4), 10);
    VLT_CHECK_VEC_EQUAL(abs(Vec3i(-1, 2, -3)), Vec3i(1, 2, 3));
    VLT_CHECK_VEC_EQUAL(cross(Vec2i(vl_x)), Vec2i(vl_y));
    VLT_CHECK_VEC_EQUAL(cross(a3, Vec3i(4, -5, 6)), Vec3i(27, 6, -13));
    VLT_CHECK_VEC_EQUAL(cross(Vec4i(vl_y), Vec4i(vl_z), Vec4i(vl_w)), Vec4i(vl_x));

    VLT_CHECK(a3 == Vec3i(1, 2, 3));
    VLT_CHECK(a3 != Vec3i(1, 2, 4));
    VLT_CHECK(a3 < Vec3i(2, 3, 4));
    VLT_CHECK(a3 <= Vec3i(1, 2, 3));

    Vec3i c(a3);
    c += Vec3i(vl_1);
    c *= 2;
    c -= Vec3i(2, 2, 2);
    c /= 2;
    VLT_CHECK_VEC_EQUAL(c, a3);

    VLT_CHECK_VEC_EQUAL(Vec3i(vl_z), Vec3i(0, 0, 1));
    VLT_CHECK_VEC_EQUAL(Vec4i(a3, 9), Vec4i(1, 2, 3, 9));
    VLT_CHECK_VEC_EQUAL(a4.AsVec3(), a3);
    VLT_CHECK_VEC_EQUAL(xyz(a4), a3);
    VLT_CHECK_VEC_EQUAL(reverse(a3), Vec3i(3, 2, 1));
}

VLT_TEST(TestMat234i)
{
    Mat2i m2(1, 2, 3, 4);
    Mat3i m3(2, 0, 1,
             1, 3, 2,
             1, 1, 2);
    Mat4i m4(1, 2, 0, 1,
             0, 1, 3, 0,
             2, 0, 1, 1,
             1, 1, 0, 2);

    VLT_CHECK_EQUAL(det(m2), -2);
    VLT_CHECK_EQUAL(det(m3), 6);
    VLT_CHECK_EQUAL(trace(m4), 5);
    VLT_CHECK_MAT_EQUAL(m2 * Mat2i(5, 6, 7, 8), Mat2i(19, 22, 43, 50));
    VLT_CHECK_MAT_EQUAL(m3 * m3, RefMatMul(m3, m3));
    VLT_CHECK_MAT_EQUAL(m4 * m4, RefMatMul(m4, m4));
    VLT_CHECK_MAT_EQUAL(trans(trans(m4)), m4);
    VLT_CHECK_MAT_EQUAL(m3 * trans(adj(m3)), det(m3) * Mat3i(vl_I));
    VLT_CHECK_MAT_EQUAL(m4 * trans(adj(m4)), det(m4) * Mat4i(vl_I));
    VLT_CHECK_EQUAL(det(m4 * m4), det(m4) * det(m4));
    VLT_CHECK_MAT_EQUAL(abs(-m3), m3);
    VLT_CHECK_MAT_EQUAL(oprod(Vec2i(1, 2), Vec2i(3, 4)), Mat2i(3, 4, 6, 8));

    Vec3i v(1, -1, 2);
    VLT_CHECK_VEC_EQUAL(m3 * v, RefMatVecMul(m3, v));
    VLT_CHECK_VEC_EQUAL(v * m3, trans(m3) * v);
    VLT_CHECK_VEC_EQUAL(col(m3, 2), Vec3i(1, 2, 2));
    VLT_CHECK_VEC_EQUAL(row(m4, 1), Vec4i(0, 1, 3, 0));
    VLT_CHECK_MAT_EQUAL(Mat4i(m3).AsMat3(), m3);
    VLT_CHECK_MAT_EQUAL(m3.AsMat2(), Mat2i(2, 0, 1, 3));

    VLT_CHECK(m3 == m3);
    VLT_CHECK(m3 != trans(m3));
}

VLT_TEST(TestVecMatNi)
{
    Veci a({ 1, 2, 3, 4 });
    Veci b(4, 4, 3, 2, 1);

    VLT_CHECK_VEC_EQUAL(a + b, Veci(4, vl_1) * 5);
    VLT_CHECK_VEC_EQUAL(a * b, Veci({ 4, 6, 6, 4 }));
    VLT_CHECK_EQUAL(dot(a, b), 20);
    VLT_CHECK_EQUAL(sum(a), 10);
    VLT_CHECK_EQUAL(sqrlen(a), 30);
    VLT_CHECK_VEC_EQUAL(abs(-a), a);
    VLT_CHECK_VEC_EQUAL(sub(a, 1, 2), Vec2i(2, 3));
    VLT_CHECK(Compare(a, b) == -1);

    Mati m(2, 3, 1, 2, 3, 4, 5, 6);
    Mati mt = trans(m);
    VLT_CHECK_MAT_EQUAL(m * mt, Mat2i(14, 32, 32, 77));
    VLT_CHECK_VEC_EQUAL(m * Veci({ 1, 0, -1 }), Vec2i(-2, -2));
    VLT_CHECK_VEC_EQUAL(diag(m), Vec2i(1, 5));
    VLT_CHECK_VEC_EQUAL(col(m, 2), Vec2i(3, 6));
    VLT_CHECK_EQUAL(sum(m), 21);
    VLT_CHECK_EQUAL(trace(Mati(3, 3, vl_I)), 3);
    VLT_CHECK_MAT_EQUAL(hprod(m, m), Mati(2, 3, 1, 4, 9, 16, 25, 36));
    VLT_CHECK_MAT_EQUAL(oprod(Veci({ 1, 2 }), Veci({ 1, 2, 3 })), Mati(2, 3, 1, 2, 3, 2, 4, 6));

    transpose(m)(2, 0) = 30;
    VLT_CHECK(m(0, 2) == 30);

    Voli v(2, 2, 2, vl_1);
    VLT_CHECK_EQUAL(sum(v), 8);
    VLT_CHECK_EQUAL(sum(v * 3), 24);
    VLT_CHECK_EQUAL(oprod(Veci({ 1, 2 }), Veci({ 3, 4 }), Veci({ 5, 6 }))(1, 1, 1), 2 * 4 * 6);
}

VLT_TEST(TestPrintInt)
{
    char buffer[128];

    vl_snprintf(buffer, sizeof(buffer), VL_FMT_VI, Vec3i(1, -2, 3));
    VLT_CHECK(strcmp(buffer, "[1 -2 3]") == 0);
    vl_snprintf(buffer, sizeof(buffer), VL_FMT_VI, Vec3i(1, -2, 3), 3);
    VLT_CHECK(strcmp(buffer, "[  1  -2   3]") == 0);
    vl_snprintf(buffer, sizeof(buffer), VL_FMT_MI_INLINE, Mat2i(vl_I));
    VLT_CHECK(strcmp(buffer, "[[1 0] [0 1]]") == 0);
    vl_snprintf(buffer, sizeof(buffer), VL_FMT_VI_C, Veci({ 4, 5 }));
    VLT_CHECK(strcmp(buffer, "{ 4, 5 }") == 0);
}
