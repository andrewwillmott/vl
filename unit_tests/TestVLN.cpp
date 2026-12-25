/*
    File:       TestVLN.cpp

    Function:   Checks the generic-only master headers (VLNf.hpp, VLNd.hpp),
                which provide Vec/Mat/Vol without the 2/3/4 types.
                This is mostly a compile check, so it's kept in its own TU.

    Copyright:  Andrew Willmott
*/

#include "VLNf.hpp"
#include "VLNd.hpp"
#include "UnitTest.hpp"

VLT_TEST(TestVLNf)
{
    Vecf a(3, vl_1);
    Matf m(3, 3, vl_I);
    m(0, 2) = 2;

    VLT_CHECK_VEC_EQUAL(m * a, Vecf({ 3, 1, 1 }));
    a = vl_axis(2);
    VLT_CHECK_VEC_EQUAL(a, Vecf({ 0, 0, 1 }));
    VLT_CHECK_EQUAL(sum(m), 5);

    Volf v(2, 2, 2, vl_1);
    VLT_CHECK_EQUAL(sum(v), 8);

    Matf mi = inv(m);
    VLT_CHECK_MAT_NEAR(m * mi, Matf(3, 3, vl_I), 1e-6);
}

VLT_TEST(TestVLNd)
{
    Vecd a({ 1.0, 2.0, 3.0 });
    Matd m(3, 3, vl_I);
    m *= 2.0;

    VLT_CHECK_VEC_EQUAL(m * a, 2.0 * a);
    VLT_CHECK_EQUAL(dot(a, a), 14);
    a = vl_0;
    VLT_CHECK_EQUAL(sqrlen(a), 0);

    Vecd x(3, vl_0);
    Vecd b({ 2.0, 4.0, 6.0 });
    SolveConjGrad(m, x, b, 1e-20);
    VLT_CHECK_VEC_NEAR(x, Vecd({ 1.0, 2.0, 3.0 }), 1e-12);
}
