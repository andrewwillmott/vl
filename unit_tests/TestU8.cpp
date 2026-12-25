/*
    File:       TestU8.cpp

    Function:   Tests for the uint8_t variant of VL (VLu8.hpp), mostly
                checking that the types instantiate and behave with
                unsigned 8-bit semantics.

    Copyright:  Andrew Willmott
*/

#include "VLu8.hpp"
#include "UnitTest.hpp"

VLT_TEST(TestVecu8)
{
    Vec3u8 a(1, 2, 3);
    Vec3u8 b(10, 20, 30);

    VLT_CHECK_VEC_EQUAL(a + b, Vec3u8(11, 22, 33));
    VLT_CHECK_VEC_EQUAL(b - a, Vec3u8(9, 18, 27));
    VLT_CHECK_VEC_EQUAL(a * uint8_t(2), Vec3u8(2, 4, 6));
    VLT_CHECK_VEC_EQUAL(b / uint8_t(10), a);
    VLT_CHECK_EQUAL(sum(a), 6);
    VLT_CHECK_EQUAL(dot(a, a), 14);

    // Wraps modulo 256
    VLT_CHECK_VEC_EQUAL(Vec3u8(250, 0, 128) + Vec3u8(10, 0, 128), Vec3u8(4, 0, 0));

    Vec4u8 c(vl_1);
    VLT_CHECK_VEC_EQUAL(c, Vec4u8(1, 1, 1, 1));
    VLT_CHECK_VEC_EQUAL(Vec4u8(a, 4), Vec4u8(1, 2, 3, 4));

    Vecu8 v(5, vl_1);
    VLT_CHECK(v.Elts() == 5);
    VLT_CHECK_EQUAL(sum(v), 5);
    v[2] = 200;
    VLT_CHECK_EQUAL(v[2], 200);

    Matu8 m(2, 2, vl_I);
    VLT_CHECK_EQUAL(trace(m), 2);
    VLT_CHECK_MAT_EQUAL(m * m, m);

    Mat2u8 m2(1, 2, 3, 4);
    VLT_CHECK_VEC_EQUAL(m2 * Vec2u8(1, 1), Vec2u8(3, 7));
}
