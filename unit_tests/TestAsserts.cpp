/*
    File:       TestAsserts.cpp

    Function:   Checks that VL_DEBUG builds catch bad usage: out-of-range
                indices, size mismatches, degenerate inputs. Only built in
                debug configurations, where VLConfig.hpp routes VL asserts to
                the test framework.

                VL continues after an assert here (rather than aborting), so
                every case is arranged so that carrying on is memory-safe,
                e.g., by indexing within a larger backing array.

    Copyright:  Andrew Willmott
*/

#ifdef VL_DEBUG

#include "VLf.hpp"
#include "UnitTest.hpp"

#ifndef VL_UNIT_TEST_CONFIG_H
    // We rely on this for hooks.
    #error "Unit test VLConfig.hpp not used, make sure VL/unit_tests is first include path"
#endif

VLT_TEST(TestAssertIndex)
{
    // Vec2 out of range: elts[2] is still inside the containing Vec4
    Vec4f v4(1, 2, 3, 4);
    Vec2f& v2 = v4.AsVec2();
    float x = 0;
    VLT_CHECK_ASSERTS(x = v2[2]);
    VLT_CHECK_ASSERTS(x = v4.AsVec3()[3]);
    VLT_CHECK_ASSERTS(x = v2[-1] + v4[1]);
    (void) x;

    // Generic vectors, inside a bigger buffer
    float data[16] = { 0 };
    RefVecf r(4, data);
    VLT_CHECK_ASSERTS(r[4] = 1);
    VLT_CHECK_ASSERTS(x = r[-1 + 1] + r[10]);

    SliceVecf s(4, 2, data);
    VLT_CHECK_ASSERTS(s[4] = 2);

    // Matrices
    RefMatf m(2, 2, data);
    VLT_CHECK_ASSERTS(m(2, 0) = 1);
    VLT_CHECK_ASSERTS(m(0, 2) = 1);
    VLT_CHECK_ASSERTS(RefVecf row = m[2]; (void) row);

    Mat3f m3(vl_I);
    VLT_CHECK_ASSERTS(x = m3.AsMat2()(0, 0) + Mat4f(m3)(4 - 4, 0) + m3[3 - 3][3]);

    // Sub-ranges
    Vecf v(4, vl_0);
    VLT_CHECK_ASSERTS(RefVecf sv = sub(v, 2, 3); (void) sv);
    VLT_CHECK_ASSERTS(RefVecf fv = first(v, 5); (void) fv);
    Matf mm(3, 3, vl_I);
    VLT_CHECK_ASSERTS(SliceMatf sm = sub(SliceMatf(mm), 1, 1, 3, 1); (void) sm);
    VLT_CHECK_ASSERTS(SliceVecf cv = col(mm, 3); (void) cv);
    VLT_CHECK_ASSERTS(SliceVecf dv = diag(mm, 3); (void) dv);
}

VLT_TEST(TestAssertSizes)
{
    float aData[16] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16 };
    float bData[16] = { 0 };
    float rData[16] = { 0 };

    RefVecf a3(3, aData);
    RefVecf b4(4, bData);
    RefVecf r3(3, rData);

    VLT_CHECK_ASSERTS(Add(a3, b4, r3));
    VLT_CHECK_ASSERTS(float d = dot(a3, b4); (void) d);
    VLT_CHECK_ASSERTS(r3 = b4);
    VLT_CHECK_ASSERTS(bool eq = (a3 == b4); (void) eq);

    // MSVC 22 debug runtime will assert on the invalid heap writes these cause
    // with no way to continue. (Ignore doesn't work, Retry doesn't even break
    // into the debugger. Why are we still hitting Retry in 2026?) None of
    // the documented ways to disable the heap checks work. So just rely on
    // other platforms for these checks.
#ifndef _MSC_VER
    RefMatf m23(2, 3, aData);
    RefMatf m22(2, 2, bData);
    RefMatf r22(2, 2, rData);
    VLT_CHECK_ASSERTS(Multiply(m22, m23, r22));         // result has wrong shape
    VLT_CHECK_ASSERTS(Add(m23, m22, r22));
    VLT_CHECK_ASSERTS(r22 *= m23);

    Vecf v3(3, vl_1);
    Matf m(2, 2, vl_I);
    VLT_CHECK_ASSERTS(Vecf mv = m * RefVecf(2, aData); mv = RefMatf(2, 3, aData) * RefVecf(2, bData));

    // Solvers want square matrices
    Vecf x(2, vl_0);
    VLT_CHECK_ASSERTS(SolveOverRelax(m23, x, RefVecf(2, aData), 1e-6f, 1.0f, 0));
#endif
}

VLT_TEST(TestAssertDegenerate)
{
    VLT_CHECK_ASSERTS(Vec3f n = norm(Vec3f(vl_0)); (void) n);
    VLT_CHECK_ASSERTS(Vec2f n = norm(Vec2f(vl_0)); (void) n);
    VLT_CHECK_ASSERTS(Vec2f p = proj(Vec3f(1, 2, 0)); (void) p);
    VLT_CHECK_ASSERTS(Mat3f i = inv(Mat3f(1, 2, 3, 4, 5, 6, 7, 8, 9)); (void) i);
    VLT_CHECK_ASSERTS(Mat2f i = inv(Mat2f(1, 2, 2, 4)); (void) i);
    VLT_CHECK_ASSERTS(Vec2f u = Vec2f(vl_0).MakeUnit(2); (void) u);

    // Valid usage asserts nothing (an unexpected assert fails the test)
    Vec3f ok = norm(Vec3f(1, 2, 3));
    Mat3f okInv = inv(Mat3f(vl_I));
    (void) ok;
    (void) okInv;
}

#endif
