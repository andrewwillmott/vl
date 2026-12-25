/*
    File:       Test234.inl

    Function:   Tests for the fixed-size Vec2/3/4 and Mat2/3/4 types with a
                real element type. Included by TestReal[fd].cpp, which set up
                TElt, TVec3 etc. via VL/Begin.hpp.

    Copyright:  Andrew Willmott
*/

// --- Vec2 -------------------------------------------------------------------

VLT_TEST(VL_VS(TestVec2Construct))
{
    TVec2 a(1, 2);

    VLT_CHECK(a.x == 1);
    VLT_CHECK(a.y == 2);
    VLT_CHECK(a[0] == 1);
    VLT_CHECK(a[1] == 2);
    VLT_CHECK(a.u == 1 && a.v == 2);
    VLT_CHECK(a.r == 1 && a.g == 2);
    VLT_CHECK(a.Elts() == 2);
    VLT_CHECK(a.Ref() == &a.x);
    VLT_CHECK(a.Ref() + 1 == &a.y);

    TVec2 b(a);
    VLT_CHECK_VEC_EQUAL(b, a);

    VLT_CHECK_VEC_EQUAL(TVec2(TElt(5)), TVec2(5, 5));

    TElt data[2] = { 7, 8 };
    VLT_CHECK_VEC_EQUAL(TVec2(data), TVec2(7, 8));

    VLT_CHECK_VEC_EQUAL(TVec2(vl_0),          TVec2( 0,  0));
    VLT_CHECK_VEC_EQUAL(TVec2(vl_1),          TVec2( 1,  1));
    VLT_CHECK_VEC_EQUAL(TVec2(vl_minus_one),  TVec2(-1, -1));
    VLT_CHECK_VEC_EQUAL(TVec2(vl_x),          TVec2( 1,  0));
    VLT_CHECK_VEC_EQUAL(TVec2(vl_y),          TVec2( 0,  1));
    VLT_CHECK_VEC_EQUAL(TVec2(vl_y, 3),       TVec2( 0,  3));
    VLT_CHECK_VEC_EQUAL(TVec2(vl_minus_x),    TVec2(-1,  0));
    VLT_CHECK_VEC_EQUAL(TVec2(vl_minus_y, 2), TVec2( 0, -2));
    VLT_CHECK_VEC_EQUAL(TVec2(vl_axis(1)),    TVec2( 0,  1));
    VLT_CHECK_VEC_EQUAL(TVec2(vl_minus_axis(0)), TVec2(-1, 0));
}

VLT_TEST(VL_VS(TestVec2Assign))
{
    TVec2 a(3, 4);

    a = vl_1;
    VLT_CHECK_VEC_EQUAL(a, TVec2(1, 1));
    a = vl_0;
    VLT_CHECK_VEC_EQUAL(a, TVec2(0, 0));
    a = vl_y;
    VLT_CHECK_VEC_EQUAL(a, TVec2(0, 1));
    a = vl_minus_x;
    VLT_CHECK_VEC_EQUAL(a, TVec2(-1, 0));

    VLT_CHECK(&a.MakeZero() == &a);
    VLT_CHECK_VEC_EQUAL(a, TVec2(0, 0));
    a.MakeUnit(1, 4);
    VLT_CHECK_VEC_EQUAL(a, TVec2(0, 4));
    a.MakeUnit(0);
    VLT_CHECK_VEC_EQUAL(a, TVec2(1, 0));
    a.MakeBlock(3);
    VLT_CHECK_VEC_EQUAL(a, TVec2(3, 3));
    a.MakeBlock();
    VLT_CHECK_VEC_EQUAL(a, TVec2(1, 1));

    TVec2 b(5, 6);
    a = b;
    VLT_CHECK_VEC_EQUAL(a, b);

    TVec2& aAlias = a;
    a = aAlias;
    VLT_CHECK_VEC_EQUAL(a, b);
}

VLT_TEST(VL_VS(TestVec2Arithmetic))
{
    TVec2 a(1, 2);
    TVec2 b(4, -8);

    VLT_CHECK_VEC_EQUAL(a + b, TVec2(5, -6));
    VLT_CHECK_VEC_EQUAL(a - b, TVec2(-3, 10));
    VLT_CHECK_VEC_EQUAL(a * b, TVec2(4, -16));
    VLT_CHECK_VEC_NEAR (a / b, TVec2(0.25, -0.25), TEST_EPS);
    VLT_CHECK_VEC_EQUAL(a * TElt(2), TVec2(2, 4));
    VLT_CHECK_VEC_EQUAL(TElt(2) * a, TVec2(2, 4));
    VLT_CHECK_VEC_EQUAL(a / TElt(2), TVec2(0.5, 1));
    VLT_CHECK_VEC_EQUAL(-a, TVec2(-1, -2));
    VLT_CHECK(&(+a) == &a);

    TVec2 c(a);
    c += b;
    VLT_CHECK_VEC_EQUAL(c, a + b);
    c = a;
    c -= b;
    VLT_CHECK_VEC_EQUAL(c, a - b);
    c = a;
    c *= b;
    VLT_CHECK_VEC_EQUAL(c, a * b);
    c = a;
    c /= b;
    VLT_CHECK_VEC_NEAR(c, a / b, TEST_EPS);
    c = a;
    c *= TElt(3);
    VLT_CHECK_VEC_EQUAL(c, TVec2(3, 6));
    c /= TElt(3);
    VLT_CHECK_VEC_NEAR(c, a, TEST_EPS);

    // Compound ops return *this
    c = a;
    VLT_CHECK(&(c += b) == &c);
    VLT_CHECK(&(c *= TElt(2)) == &c);
}

VLT_TEST(VL_VS(TestVec2Compare))
{
    TVec2 a(1, 2);
    TVec2 b(2, 3);
    TVec2 c(1, 3);

    VLT_CHECK(a == a);
    VLT_CHECK(!(a == b));
    VLT_CHECK(a != b);
    VLT_CHECK(!(a != a));

    // Ordering operators are "all elements", not lexicographic
    VLT_CHECK(a < b);
    VLT_CHECK(!(c < b));        // c.y == b.y
    VLT_CHECK(c <= b);
    VLT_CHECK(b > a);
    VLT_CHECK(!(b > c));
    VLT_CHECK(b >= c);

    TVec2 d(0, 5);              // incomparable with a
    VLT_CHECK(!(a < d) && !(a > d) && !(a <= d) && !(a >= d));
}

VLT_TEST(VL_VS(TestVec2Functions))
{
    TVec2 a(1, 2);
    TVec2 b(3, -4);

    VLT_CHECK_EQUAL(dot(a, b), -5);
    VLT_CHECK_EQUAL(dot(a, a), sqrlen(a));
    VLT_CHECK_EQUAL(sqrlen(b), 25);
    VLT_CHECK_NEAR(len(b), 5, TEST_EPS);
    VLT_CHECK_VEC_NEAR(norm(b), TVec2(0.6, -0.8), TEST_EPS);
    VLT_CHECK_NEAR(len(norm(a)), 1, TEST_EPS);
    VLT_CHECK_VEC_NEAR(norm_safe(b), TVec2(0.6, -0.8), TEST_EPS_REG);
    VLT_CHECK_VEC_EQUAL(norm_safe(TVec2(vl_0)), TVec2(vl_0));
    VLT_CHECK_VEC_NEAR(inv(TVec2(2, -4)), TVec2(0.5, -0.25), TEST_EPS);
    VLT_CHECK_VEC_EQUAL(abs(b), TVec2(3, 4));
    VLT_CHECK_EQUAL(sum(b), -1);

    // 2D "cross" is the CCW perpendicular
    VLT_CHECK_VEC_EQUAL(cross(TVec2(vl_x)), TVec2(vl_y));
    VLT_CHECK_VEC_EQUAL(cross(TVec2(vl_y)), TVec2(vl_minus_x));
    VLT_CHECK_VEC_EQUAL(cross(a), TVec2(-2, 1));
    VLT_CHECK_EQUAL(dot(a, cross(a)), 0);
    VLT_CHECK_VEC_EQUAL(cross(cross(a)), -a);
}


// --- Vec3 -------------------------------------------------------------------

VLT_TEST(VL_VS(TestVec3Construct))
{
    TVec3 a(1, 2, 3);

    VLT_CHECK(a.x == 1 && a.y == 2 && a.z == 3);
    VLT_CHECK(a[0] == 1 && a[1] == 2 && a[2] == 3);
    VLT_CHECK(a.r == 1 && a.g == 2 && a.b == 3);
    VLT_CHECK(a.u == 1 && a.v == 2 && a.s == 3);
    VLT_CHECK(a.Elts() == 3);
    VLT_CHECK(a.Ref() == &a.x);
    VLT_CHECK(a.Ref() + 2 == &a.z);

    VLT_CHECK_VEC_EQUAL(TVec3(TVec2(4, 5), 6), TVec3(4, 5, 6));
    VLT_CHECK_VEC_EQUAL(TVec3(TElt(2)), TVec3(2, 2, 2));

    TElt data[3] = { 7, 8, 9 };
    VLT_CHECK_VEC_EQUAL(TVec3(data), TVec3(7, 8, 9));

    VLT_CHECK_VEC_EQUAL(TVec3(vl_0),          TVec3( 0,  0,  0));
    VLT_CHECK_VEC_EQUAL(TVec3(vl_1),          TVec3( 1,  1,  1));
    VLT_CHECK_VEC_EQUAL(TVec3(vl_n1),         TVec3(-1, -1, -1));
    VLT_CHECK_VEC_EQUAL(TVec3(vl_x),          TVec3( 1,  0,  0));
    VLT_CHECK_VEC_EQUAL(TVec3(vl_y),          TVec3( 0,  1,  0));
    VLT_CHECK_VEC_EQUAL(TVec3(vl_z),          TVec3( 0,  0,  1));
    VLT_CHECK_VEC_EQUAL(TVec3(vl_z, 5),       TVec3( 0,  0,  5));
    VLT_CHECK_VEC_EQUAL(TVec3(vl_minus_z),    TVec3( 0,  0, -1));
    VLT_CHECK_VEC_EQUAL(TVec3(vl_nx, 2),      TVec3(-2,  0,  0));
}

VLT_TEST(VL_VS(TestVec3Assign))
{
    TVec3 a(1, 2, 3);

    a = vl_z;
    VLT_CHECK_VEC_EQUAL(a, TVec3(0, 0, 1));
    a = vl_minus_y;
    VLT_CHECK_VEC_EQUAL(a, TVec3(0, -1, 0));
    a = vl_1;
    VLT_CHECK_VEC_EQUAL(a, TVec3(1, 1, 1));
    a.MakeUnit(2, 7);
    VLT_CHECK_VEC_EQUAL(a, TVec3(0, 0, 7));
    a.MakeBlock(-2);
    VLT_CHECK_VEC_EQUAL(a, TVec3(-2, -2, -2));
    a.MakeZero();
    VLT_CHECK_VEC_EQUAL(a, TVec3(vl_0));
}

VLT_TEST(VL_VS(TestVec3Arithmetic))
{
    TVec3 a(1, 2, 3);
    TVec3 b(4, -5, 6);

    VLT_CHECK_VEC_EQUAL(a + b, TVec3(5, -3, 9));
    VLT_CHECK_VEC_EQUAL(a - b, TVec3(-3, 7, -3));
    VLT_CHECK_VEC_EQUAL(a * b, TVec3(4, -10, 18));
    VLT_CHECK_VEC_NEAR (a / b, TVec3(0.25, -0.4, 0.5), TEST_EPS);
    VLT_CHECK_VEC_EQUAL(a * TElt(2), TVec3(2, 4, 6));
    VLT_CHECK_VEC_EQUAL(TElt(2) * a, TVec3(2, 4, 6));
    VLT_CHECK_VEC_EQUAL(a / TElt(2), TVec3(0.5, 1, 1.5));
    VLT_CHECK_VEC_EQUAL(-a, TVec3(-1, -2, -3));
    VLT_CHECK(&(+a) == &a);

    TVec3 c(a);
    c += b;
    VLT_CHECK_VEC_EQUAL(c, a + b);
    c -= b;
    VLT_CHECK_VEC_EQUAL(c, a);
    c *= b;
    VLT_CHECK_VEC_EQUAL(c, a * b);
    c /= b;
    VLT_CHECK_VEC_NEAR(c, a, TEST_EPS);
    c *= TElt(4);
    VLT_CHECK_VEC_EQUAL(c, TVec3(4, 8, 12));
    c /= TElt(4);
    VLT_CHECK_VEC_EQUAL(c, a);

    VLT_CHECK(a == TVec3(1, 2, 3));
    VLT_CHECK(a != b);
    VLT_CHECK(a < TVec3(2, 3, 4));
    VLT_CHECK(!(a < TVec3(2, 3, 3)));
    VLT_CHECK(a <= TVec3(2, 3, 3));
    VLT_CHECK(TVec3(2, 3, 4) > a);
    VLT_CHECK(TVec3(1, 3, 4) >= a);
    VLT_CHECK(!(TVec3(0, 3, 4) >= a));
}

VLT_TEST(VL_VS(TestVec3Functions))
{
    TVec3 a(1, 2, 3);
    TVec3 b(4, -5, 6);

    VLT_CHECK_EQUAL(dot(a, b), 12);
    VLT_CHECK_EQUAL(sqrlen(a), 14);
    VLT_CHECK_NEAR(len(TVec3(2, 3, 6)), 7, TEST_EPS);
    VLT_CHECK_VEC_NEAR(norm(TVec3(2, 3, 6)), TVec3(2, 3, 6) / TElt(7), TEST_EPS);
    VLT_CHECK_NEAR(len(norm(b)), 1, TEST_EPS);
    VLT_CHECK_VEC_EQUAL(norm_safe(TVec3(vl_0)), TVec3(vl_0));
    VLT_CHECK_VEC_NEAR(norm_safe(TVec3(0, 0, 2)), TVec3(vl_z), TEST_EPS_REG);
    VLT_CHECK_VEC_NEAR(inv(TVec3(2, 4, -8)), TVec3(0.5, 0.25, -0.125), TEST_EPS);
    VLT_CHECK_VEC_EQUAL(abs(b), TVec3(4, 5, 6));
    VLT_CHECK_EQUAL(sum(b), 5);
    VLT_CHECK_VEC_NEAR(proj(TVec3(2, 4, 2)), TVec2(1, 2), TEST_EPS);
}

VLT_TEST(VL_VS(TestVec3Cross))
{
    TVec3 x(vl_x);
    TVec3 y(vl_y);
    TVec3 z(vl_z);

    // Right-handed basis
    VLT_CHECK_VEC_EQUAL(cross(x, y), z);
    VLT_CHECK_VEC_EQUAL(cross(y, z), x);
    VLT_CHECK_VEC_EQUAL(cross(z, x), y);
    VLT_CHECK_VEC_EQUAL(cross(y, x), -z);
    VLT_CHECK_VEC_EQUAL(cross(x, x), TVec3(vl_0));

    TVec3 a(1, 2, 3);
    TVec3 b(4, -5, 6);
    TVec3 c(-2, 1, 7);

    TVec3 axb = cross(a, b);
    VLT_CHECK_VEC_EQUAL(axb, TVec3(27, 6, -13));
    VLT_CHECK_VEC_EQUAL(cross(b, a), -axb);     // anti-commutative
    VLT_CHECK_EQUAL(dot(axb, a), 0);            // orthogonal to inputs
    VLT_CHECK_EQUAL(dot(axb, b), 0);

    // Lagrange identity: |a x b|^2 = |a|^2 |b|^2 - (a.b)^2
    VLT_CHECK_NEAR(sqrlen(axb), sqrlen(a) * sqrlen(b) - sqr(dot(a, b)), TEST_EPS * 1000);

    // Scalar triple product is invariant under cyclic permutation
    VLT_CHECK_NEAR(dot(a, cross(b, c)), dot(b, cross(c, a)), TEST_EPS * 100);
    VLT_CHECK_NEAR(dot(a, cross(b, c)), dot(c, cross(a, b)), TEST_EPS * 100);

    // Vector triple product: a x (b x c) = b (a.c) - c (a.b)
    VLT_CHECK_VEC_NEAR(cross(a, cross(b, c)), b * dot(a, c) - c * dot(a, b), TEST_EPS * 100);

    // Axis shortcuts
    VLT_CHECK_VEC_EQUAL(cross_x(a), cross(a, x));
    VLT_CHECK_VEC_EQUAL(cross_y(a), cross(a, y));
    VLT_CHECK_VEC_EQUAL(cross_z(a), cross(a, z));
}

VLT_TEST(VL_VS(TestVec3Subvectors))
{
    TVec3 a(1, 2, 3);

    VLT_CHECK_VEC_EQUAL(a.AsVec2(), TVec2(1, 2));
    VLT_CHECK_VEC_EQUAL(a.xy, TVec2(1, 2));
    VLT_CHECK_VEC_EQUAL(a.rg, TVec2(1, 2));
    VLT_CHECK_VEC_EQUAL(a.uv, TVec2(1, 2));

    a.AsVec2() = TVec2(7, 8);
    VLT_CHECK_VEC_EQUAL(a, TVec3(7, 8, 3));

    a.xy *= TElt(2);
    VLT_CHECK_VEC_EQUAL(a, TVec3(14, 16, 3));

    const TVec3& ca = a;
    VLT_CHECK(&ca.AsVec2().x == &a.x);

#ifndef VL_ANON_STRUCT_POD
    TVec3 b(1, 2, 3);
    VLT_CHECK_VEC_EQUAL(b.yz, TVec2(2, 3));
    VLT_CHECK_VEC_EQUAL(b.gb, TVec2(2, 3));
    VLT_CHECK_VEC_EQUAL(b.vs, TVec2(2, 3));
    b.yz = TVec2(5, 6);
    VLT_CHECK_VEC_EQUAL(b, TVec3(1, 5, 6));
#endif
}


// --- Vec4 -------------------------------------------------------------------

VLT_TEST(VL_VS(TestVec4Construct))
{
    TVec4 a(1, 2, 3, 4);

    VLT_CHECK(a.x == 1 && a.y == 2 && a.z == 3 && a.w == 4);
    VLT_CHECK(a[0] == 1 && a[1] == 2 && a[2] == 3 && a[3] == 4);
    VLT_CHECK(a.r == 1 && a.g == 2 && a.b == 3 && a.a == 4);
    VLT_CHECK(a.u == 1 && a.v == 2 && a.s == 3 && a.t == 4);
    VLT_CHECK(a.Elts() == 4);
    VLT_CHECK(a.Ref() + 3 == &a.w);

    VLT_CHECK_VEC_EQUAL(TVec4(TVec3(5, 6, 7), 8), TVec4(5, 6, 7, 8));
    VLT_CHECK_VEC_EQUAL(TVec4(TElt(3)), TVec4(3, 3, 3, 3));

    TElt data[4] = { 9, 8, 7, 6 };
    VLT_CHECK_VEC_EQUAL(TVec4(data), TVec4(9, 8, 7, 6));

    VLT_CHECK_VEC_EQUAL(TVec4(vl_0),       TVec4(0, 0, 0, 0));
    VLT_CHECK_VEC_EQUAL(TVec4(vl_1),       TVec4(1, 1, 1, 1));
    VLT_CHECK_VEC_EQUAL(TVec4(vl_w),       TVec4(0, 0, 0, 1));
    VLT_CHECK_VEC_EQUAL(TVec4(vl_z, 2),    TVec4(0, 0, 2, 0));
    VLT_CHECK_VEC_EQUAL(TVec4(vl_minus_w), TVec4(0, 0, 0, -1));

    TVec4 b;
    b = vl_y;
    VLT_CHECK_VEC_EQUAL(b, TVec4(0, 1, 0, 0));
    b = vl_minus_z;
    VLT_CHECK_VEC_EQUAL(b, TVec4(0, 0, -1, 0));
    b = vl_n1;
    VLT_CHECK_VEC_EQUAL(b, TVec4(-1, -1, -1, -1));
    b.MakeUnit(3, 2);
    VLT_CHECK_VEC_EQUAL(b, TVec4(0, 0, 0, 2));
    b.MakeBlock(5);
    VLT_CHECK_VEC_EQUAL(b, TVec4(5, 5, 5, 5));
    b.MakeZero();
    VLT_CHECK_VEC_EQUAL(b, TVec4(vl_0));
}

VLT_TEST(VL_VS(TestVec4Arithmetic))
{
    TVec4 a(1, 2, 3, 4);
    TVec4 b(-1, 0, 2, 8);

    VLT_CHECK_VEC_EQUAL(a + b, TVec4(0, 2, 5, 12));
    VLT_CHECK_VEC_EQUAL(a - b, TVec4(2, 2, 1, -4));
    VLT_CHECK_VEC_EQUAL(a * b, TVec4(-1, 0, 6, 32));
    VLT_CHECK_VEC_NEAR (a / TVec4(2, 4, -1, 8), TVec4(0.5, 0.5, -3, 0.5), TEST_EPS);
    VLT_CHECK_VEC_EQUAL(a * TElt(2), TVec4(2, 4, 6, 8));
    VLT_CHECK_VEC_EQUAL(TElt(2) * a, TVec4(2, 4, 6, 8));
    VLT_CHECK_VEC_EQUAL(a / TElt(2), TVec4(0.5, 1, 1.5, 2));
    VLT_CHECK_VEC_EQUAL(-a, TVec4(-1, -2, -3, -4));
    VLT_CHECK(&(+a) == &a);

    TVec4 c(a);
    c += b;
    VLT_CHECK_VEC_EQUAL(c, a + b);
    c -= b;
    VLT_CHECK_VEC_EQUAL(c, a);
    c *= b;
    VLT_CHECK_VEC_EQUAL(c, a * b);
    c = a;
    c /= TVec4(1, 2, 3, 4);
    VLT_CHECK_VEC_NEAR(c, TVec4(vl_1), TEST_EPS);
    c *= TElt(3);
    c /= TElt(3);
    VLT_CHECK_VEC_NEAR(c, TVec4(vl_1), TEST_EPS);

    VLT_CHECK(a == TVec4(1, 2, 3, 4));
    VLT_CHECK(a != b);
    VLT_CHECK(b < a + TVec4(vl_1) * TElt(10));
    VLT_CHECK(!(b < a));
    VLT_CHECK(a > TVec4(0, 1, 2, 3));
    VLT_CHECK(a >= TVec4(1, 2, 3, 4));
    VLT_CHECK(a <= TVec4(1, 2, 3, 4));
}

VLT_TEST(VL_VS(TestVec4Functions))
{
    TVec4 a(1, 2, 3, 4);
    TVec4 b(-1, 0, 2, 5);

    VLT_CHECK_EQUAL(dot(a, b), 25);
    VLT_CHECK_EQUAL(sqrlen(a), 30);
    VLT_CHECK_NEAR(len(TVec4(1, 1, 1, 1)), 2, TEST_EPS);
    VLT_CHECK_VEC_NEAR(norm(TVec4(2, 0, 0, 0)), TVec4(vl_x), TEST_EPS);
    VLT_CHECK_NEAR(len(norm(a)), 1, TEST_EPS);
    VLT_CHECK_VEC_EQUAL(norm_safe(TVec4(vl_0)), TVec4(vl_0));
    VLT_CHECK_VEC_NEAR(inv(TVec4(1, 2, 4, -8)), TVec4(1, 0.5, 0.25, -0.125), TEST_EPS);
    VLT_CHECK_VEC_EQUAL(abs(b), TVec4(1, 0, 2, 5));
    VLT_CHECK_EQUAL(sum(b), 6);
    VLT_CHECK_VEC_NEAR(proj(TVec4(2, 4, 6, 2)), TVec3(1, 2, 3), TEST_EPS);
}

VLT_TEST(VL_VS(TestVec4Cross))
{
    TVec4 x(vl_x);
    TVec4 y(vl_y);
    TVec4 z(vl_z);
    TVec4 w(vl_w);

    // VL's 4D cross product: cross(y, z, w) = x, so det[a; b; c; d] = dot(a, cross(b, c, d))
    VLT_CHECK_VEC_EQUAL(cross(y, z, w), x);
    VLT_CHECK_VEC_EQUAL(cross(x, y, z), -w);
    VLT_CHECK_VEC_EQUAL(cross(x, x, y), TVec4(vl_0));

    TVec4 a(1, 2, 3, 4);
    TVec4 b(-1, 0, 2, 5);
    TVec4 c(3, -2, 1, 0);
    TVec4 r = cross(a, b, c);

    VLT_CHECK_NEAR(dot(r, a), 0, TEST_EPS * 100);
    VLT_CHECK_NEAR(dot(r, b), 0, TEST_EPS * 100);
    VLT_CHECK_NEAR(dot(r, c), 0, TEST_EPS * 100);

    // Swapping two arguments negates
    VLT_CHECK_VEC_NEAR(cross(b, a, c), -r, TEST_EPS * 100);
}

VLT_TEST(VL_VS(TestVec4Subvectors))
{
    TVec4 a(1, 2, 3, 4);

    VLT_CHECK_VEC_EQUAL(a.AsVec2(), TVec2(1, 2));
    VLT_CHECK_VEC_EQUAL(a.AsVec3(), TVec3(1, 2, 3));
    VLT_CHECK_VEC_EQUAL(a.xy,  TVec2(1, 2));
    VLT_CHECK_VEC_EQUAL(a.xyz, TVec3(1, 2, 3));
    VLT_CHECK_VEC_EQUAL(a.rgb, TVec3(1, 2, 3));
    VLT_CHECK_VEC_EQUAL(a.uvs, TVec3(1, 2, 3));

    a.AsVec3() = TVec3(7, 8, 9);
    VLT_CHECK_VEC_EQUAL(a, TVec4(7, 8, 9, 4));
    a.AsVec2() = TVec2(0, 1);
    VLT_CHECK_VEC_EQUAL(a, TVec4(0, 1, 9, 4));

#ifndef VL_ANON_STRUCT_POD
    TVec4 b(1, 2, 3, 4);
    VLT_CHECK_VEC_EQUAL(b.yzw, TVec3(2, 3, 4));
    VLT_CHECK_VEC_EQUAL(b.zw,  TVec2(3, 4));
    VLT_CHECK_VEC_EQUAL(b.yz,  TVec2(2, 3));
    VLT_CHECK_VEC_EQUAL(b.ba,  TVec2(3, 4));
    b.zw = TVec2(0, 0);
    VLT_CHECK_VEC_EQUAL(b, TVec4(1, 2, 0, 0));
#endif
}

VLT_TEST(VL_VS(TestSwizzle))
{
    TVec3 a(1, 2, 3);
    TVec4 b(1, 2, 3, 4);

    VLT_CHECK_VEC_EQUAL(xy(a), TVec2(1, 2));
    VLT_CHECK_VEC_EQUAL(yz(a), TVec2(2, 3));
    VLT_CHECK_VEC_EQUAL(xz(a), TVec2(1, 3));

    VLT_CHECK_VEC_EQUAL(xy(b),  TVec2(1, 2));
    VLT_CHECK_VEC_EQUAL(yz(b),  TVec2(2, 3));
    VLT_CHECK_VEC_EQUAL(zw(b),  TVec2(3, 4));
    VLT_CHECK_VEC_EQUAL(xw(b),  TVec2(1, 4));
    VLT_CHECK_VEC_EQUAL(yw(b),  TVec2(2, 4));
    VLT_CHECK_VEC_EQUAL(xyz(b), TVec3(1, 2, 3));
    VLT_CHECK_VEC_EQUAL(xyw(b), TVec3(1, 2, 4));
    VLT_CHECK_VEC_EQUAL(yzw(b), TVec3(2, 3, 4));
    VLT_CHECK_VEC_EQUAL(xzw(b), TVec3(1, 3, 4));

    VLT_CHECK_VEC_EQUAL(reverse(TVec2(1, 2)), TVec2(2, 1));
    VLT_CHECK_VEC_EQUAL(reverse(a), TVec3(3, 2, 1));
    VLT_CHECK_VEC_EQUAL(reverse(b), TVec4(4, 3, 2, 1));

    // Non-const xy/xyz return writable references
    xy(a) = TVec2(9, 8);
    VLT_CHECK_VEC_EQUAL(a, TVec3(9, 8, 3));
    xyz(b) = TVec3(0, 0, 0);
    VLT_CHECK_VEC_EQUAL(b, TVec4(0, 0, 0, 4));
    xy(b) = TVec2(5, 6);
    VLT_CHECK_VEC_EQUAL(b, TVec4(5, 6, 0, 4));
}


// --- Mat2 -------------------------------------------------------------------

VLT_TEST(VL_VS(TestMat2Construct))
{
    TMat2 m(1, 2, 3, 4);

    VLT_CHECK(m.Rows() == 2 && m.Cols() == 2 && m.Elts() == 4);
    VLT_CHECK(m(0, 0) == 1 && m(0, 1) == 2 && m(1, 0) == 3 && m(1, 1) == 4);
    VLT_CHECK(m[1][0] == 3);
    VLT_CHECK_VEC_EQUAL(m.x, TVec2(1, 2));
    VLT_CHECK_VEC_EQUAL(m.y, TVec2(3, 4));
    VLT_CHECK_VEC_EQUAL(m[0], TVec2(1, 2));

    // Row-major storage
    const TElt* p = m.Ref();
    VLT_CHECK(p[0] == 1 && p[1] == 2 && p[2] == 3 && p[3] == 4);

    VLT_CHECK_MAT_EQUAL(TMat2(TVec2(1, 2), TVec2(3, 4)), m);
    VLT_CHECK_MAT_EQUAL(TMat2(m), m);

    TElt data[4] = { 1, 2, 3, 4 };
    VLT_CHECK_MAT_EQUAL(TMat2(data), m);

    VLT_CHECK_MAT_EQUAL(TMat2(vl_I),       TMat2(1, 0, 0, 1));
    VLT_CHECK_MAT_EQUAL(TMat2(vl_minus_I), TMat2(-1, 0, 0, -1));
    VLT_CHECK_MAT_EQUAL(TMat2(vl_0),       TMat2(0, 0, 0, 0));
    VLT_CHECK_MAT_EQUAL(TMat2(vl_1),       TMat2(1, 1, 1, 1));
    VLT_CHECK_MAT_EQUAL(TMat2(TVec2(2, 3)), TMat2(2, 0, 0, 3));

    m(0, 1) = 7;
    VLT_CHECK(m.x.y == 7);
    m[1] = TVec2(5, 6);
    VLT_CHECK_MAT_EQUAL(m, TMat2(1, 7, 5, 6));
}

VLT_TEST(VL_VS(TestMat2Initialise))
{
    TMat2 m(1, 2, 3, 4);

    m = vl_I;
    VLT_CHECK_MAT_EQUAL(m, TMat2(1, 0, 0, 1));
    m = vl_1;
    VLT_CHECK_MAT_EQUAL(m, TMat2(1, 1, 1, 1));
    m = vl_0;
    VLT_CHECK_MAT_EQUAL(m, TMat2(0, 0, 0, 0));

    m.MakeIdentity();
    VLT_CHECK_MAT_EQUAL(m, TMat2(vl_I));
    m.MakeBlock(3);
    VLT_CHECK_MAT_EQUAL(m, TMat2(3, 3, 3, 3));
    m.MakeDiag(5);
    VLT_CHECK_MAT_EQUAL(m, TMat2(5, 0, 0, 5));
    m.MakeDiag(TVec2(1, 2));
    VLT_CHECK_MAT_EQUAL(m, TMat2(1, 0, 0, 2));
    m.MakeZero();
    VLT_CHECK_MAT_EQUAL(m, TMat2(vl_0));
}

VLT_TEST(VL_VS(TestMat2Arithmetic))
{
    TMat2 m(1, 2, 3, 4);
    TMat2 n(5, 6, 7, 8);

    VLT_CHECK_MAT_EQUAL(m + n, TMat2(6, 8, 10, 12));
    VLT_CHECK_MAT_EQUAL(n - m, TMat2(4, 4, 4, 4));
    VLT_CHECK_MAT_EQUAL(-m, TMat2(-1, -2, -3, -4));
    VLT_CHECK(&(+m) == &m);
    VLT_CHECK_MAT_EQUAL(m * TElt(2), TMat2(2, 4, 6, 8));
    VLT_CHECK_MAT_EQUAL(TElt(2) * m, TMat2(2, 4, 6, 8));
    VLT_CHECK_MAT_EQUAL(m / TElt(2), TMat2(0.5, 1, 1.5, 2));

    // Matrix product
    VLT_CHECK_MAT_EQUAL(m * n, TMat2(19, 22, 43, 50));
    VLT_CHECK_MAT_EQUAL(n * m, TMat2(23, 34, 31, 46));
    VLT_CHECK_MAT_EQUAL(m * n, RefMatMul(m, n));
    VLT_CHECK_MAT_EQUAL(m * TMat2(vl_I), m);

    TMat2 c(m);
    c += n;
    VLT_CHECK_MAT_EQUAL(c, m + n);
    c -= n;
    VLT_CHECK_MAT_EQUAL(c, m);
    c *= n;
    VLT_CHECK_MAT_EQUAL(c, m * n);  // c = c * n
    c = m;
    c *= TElt(3);
    VLT_CHECK_MAT_EQUAL(c, m * TElt(3));
    c /= TElt(3);
    VLT_CHECK_MAT_NEAR(c, m, TEST_EPS);

    // Matrix/vector: m * v treats v as a column, v * m as a row
    TVec2 v(1, -1);
    VLT_CHECK_VEC_EQUAL(m * v, TVec2(-1, -1));
    VLT_CHECK_VEC_EQUAL(v * m, TVec2(-2, -2));
    VLT_CHECK_VEC_EQUAL(v * m, trans(m) * v);
    TVec2 u(v);
    u *= m;
    VLT_CHECK_VEC_EQUAL(u, v * m);

    VLT_CHECK(m == TMat2(1, 2, 3, 4));
    VLT_CHECK(m != n);
    VLT_CHECK(m < n);
    VLT_CHECK(n > m);
    VLT_CHECK(m <= TMat2(1, 2, 3, 5));
    VLT_CHECK(!(m < TMat2(1, 3, 4, 5)));
    VLT_CHECK(m >= m);
}

VLT_TEST(VL_VS(TestMat2Functions))
{
    TMat2 m(1, 2, 3, 4);

    VLT_CHECK_VEC_EQUAL(row(m, 1), TVec2(3, 4));
    VLT_CHECK_VEC_EQUAL(col(m, 1), TVec2(2, 4));

    TMat2 c(m);
    set_col(c, 0, TVec2(9, 8));
    VLT_CHECK_MAT_EQUAL(c, TMat2(9, 2, 8, 4));
    set_row(c, 1, TVec2(0, 1));
    VLT_CHECK_MAT_EQUAL(c, TMat2(9, 2, 0, 1));

    VLT_CHECK_MAT_EQUAL(trans(m), TMat2(1, 3, 2, 4));
    VLT_CHECK_MAT_EQUAL(trans(trans(m)), m);
    VLT_CHECK_EQUAL(trace(m), 5);
    VLT_CHECK_EQUAL(det(m), -2);
    VLT_CHECK_EQUAL(det(TMat2(vl_I)), 1);
    VLT_CHECK_MAT_EQUAL(abs(-m), m);
    VLT_CHECK_MAT_EQUAL(oprod(TVec2(1, 2), TVec2(3, 4)), TMat2(3, 4, 6, 8));

    VLT_CHECK_MAT_NEAR(inv(m), TMat2(-2, 1, 1.5, -0.5), TEST_EPS);
    VLT_CHECK_MAT_NEAR(m * inv(m), TMat2(vl_I), TEST_EPS);
    VLT_CHECK_MAT_NEAR(inv(m) * m, TMat2(vl_I), TEST_EPS);

    // adj() is the cofactor matrix: m adj(m)^T = det(m) I
    VLT_CHECK_MAT_EQUAL(adj(m), TMat2(4, -3, -2, 1));
    VLT_CHECK_MAT_NEAR(m * trans(adj(m)), det(m) * TMat2(vl_I), TEST_EPS);

    TMat2 n(2, -1, 0.5, 3);
    VLT_CHECK_NEAR(det(m * n), det(m) * det(n), TEST_EPS * 10);
}


// --- Mat3 -------------------------------------------------------------------

namespace
{
    TMat3 TestMat3()
    {
        return TMat3(2, 0, 1,
                     1, 3, 2,
                     1, 1, 2);     // det = 6
    }
}

VLT_TEST(VL_VS(TestMat3Construct))
{
    TMat3 m(1, 2, 3,
            4, 5, 6,
            7, 8, 9);

    VLT_CHECK(m.Rows() == 3 && m.Cols() == 3 && m.Elts() == 9);
    VLT_CHECK(m(0, 2) == 3 && m(2, 0) == 7 && m(1, 1) == 5);
    VLT_CHECK(m[2][1] == 8);
    VLT_CHECK_VEC_EQUAL(m.x, TVec3(1, 2, 3));
    VLT_CHECK_VEC_EQUAL(m.z, TVec3(7, 8, 9));

    const TElt* p = m.Ref();
    VLT_CHECK(p[3] == 4 && p[8] == 9);

    VLT_CHECK_MAT_EQUAL(TMat3(TVec3(1, 2, 3), TVec3(4, 5, 6), TVec3(7, 8, 9)), m);

    TElt data[9] = { 1, 2, 3, 4, 5, 6, 7, 8, 9 };
    VLT_CHECK_MAT_EQUAL(TMat3(data), m);

    VLT_CHECK_MAT_EQUAL(TMat3(vl_I), TMat3(1, 0, 0, 0, 1, 0, 0, 0, 1));
    VLT_CHECK_MAT_EQUAL(TMat3(vl_1), TMat3(1, 1, 1, 1, 1, 1, 1, 1, 1));
    VLT_CHECK_MAT_EQUAL(TMat3(vl_0), TMat3(0, 0, 0, 0, 0, 0, 0, 0, 0));
    VLT_CHECK_MAT_EQUAL(TMat3(TVec3(1, 2, 3)), TMat3(1, 0, 0, 0, 2, 0, 0, 0, 3));

    // Embedding a Mat2 and extracting it again
    TMat2 m2(1, 2, 3, 4);
    VLT_CHECK_MAT_EQUAL(TMat3(m2), TMat3(1, 2, 0, 3, 4, 0, 0, 0, 1));
    VLT_CHECK_MAT_EQUAL(TMat3(m2, 5), TMat3(1, 2, 0, 3, 4, 0, 0, 0, 5));
    VLT_CHECK_MAT_EQUAL(m.AsMat2(), TMat2(1, 2, 4, 5));

#ifndef VL_ANON_STRUCT_POD
    VLT_CHECK_VEC_EQUAL(m.g, TVec3(4, 5, 6));
    VLT_CHECK_VEC_EQUAL(m.row[2], TVec3(7, 8, 9));
#endif

    TMat3 n;
    n = vl_I;
    n.MakeDiag(TVec3(4, 5, 6));
    VLT_CHECK_MAT_EQUAL(n, TMat3(4, 0, 0, 0, 5, 0, 0, 0, 6));
    n.MakeDiag(2);
    VLT_CHECK_MAT_EQUAL(n, TMat3(vl_I) * TElt(2));
    n.MakeBlock(-1);
    VLT_CHECK_MAT_EQUAL(n, TMat3(vl_n1));
    n.MakeIdentity();
    VLT_CHECK_MAT_EQUAL(n, TMat3(vl_I));
    n.MakeZero();
    VLT_CHECK_MAT_EQUAL(n, TMat3(vl_0));
}

VLT_TEST(VL_VS(TestMat3Arithmetic))
{
    TMat3 m = TestMat3();
    TMat3 n(1, -1, 2,
            0,  4, 1,
            3,  2, 0);

    VLT_CHECK_MAT_EQUAL(m + n, TMat3(3, -1, 3, 1, 7, 3, 4, 3, 2));
    VLT_CHECK_MAT_EQUAL(m - n, TMat3(1, 1, -1, 1, -1, 1, -2, -1, 2));
    VLT_CHECK_MAT_EQUAL(-m, m * TElt(-1));
    VLT_CHECK_MAT_EQUAL(TElt(2) * m, m + m);
    VLT_CHECK_MAT_NEAR(m / TElt(2), m * TElt(0.5), TEST_EPS);
    VLT_CHECK(&(+m) == &m);

    VLT_CHECK_MAT_EQUAL(m * n, RefMatMul(m, n));
    VLT_CHECK_MAT_EQUAL(n * m, RefMatMul(n, m));
    VLT_CHECK(m * n != n * m);
    VLT_CHECK_MAT_NEAR((m * n) * m, m * (n * m), TEST_EPS * 100);
    VLT_CHECK_MAT_EQUAL(m * TMat3(vl_I), m);

    TMat3 c(m);
    c *= n;
    VLT_CHECK_MAT_EQUAL(c, m * n);
    c = m;
    c += n;
    c -= n;
    VLT_CHECK_MAT_EQUAL(c, m);
    c *= TElt(2);
    c /= TElt(2);
    VLT_CHECK_MAT_NEAR(c, m, TEST_EPS);

    TVec3 v(1, -2, 3);
    VLT_CHECK_VEC_EQUAL(m * v, RefMatVecMul(m, v));
    VLT_CHECK_VEC_EQUAL(v * m, trans(m) * v);
    TVec3 u(v);
    u *= m;
    VLT_CHECK_VEC_EQUAL(u, v * m);

    VLT_CHECK(m == TestMat3());
    VLT_CHECK(m != n);
    VLT_CHECK(m < m + TMat3(vl_1));
    VLT_CHECK(m + TMat3(vl_1) > m);
    VLT_CHECK(m <= m && m >= m);
    VLT_CHECK(!(m < m));
}

VLT_TEST(VL_VS(TestMat3Functions))
{
    TMat3 m = TestMat3();

    VLT_CHECK_VEC_EQUAL(row(m, 1), TVec3(1, 3, 2));
    VLT_CHECK_VEC_EQUAL(col(m, 2), TVec3(1, 2, 2));

    TMat3 c(m);
    set_col(c, 1, TVec3(7, 8, 9));
    VLT_CHECK_VEC_EQUAL(col(c, 1), TVec3(7, 8, 9));
    set_row(c, 0, TVec3(vl_0));
    VLT_CHECK_VEC_EQUAL(c[0], TVec3(vl_0));

    TMat3 mt = trans(m);
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            VLT_CHECK(mt(i, j) == m(j, i));

    VLT_CHECK_EQUAL(trace(m), 7);
    VLT_CHECK_EQUAL(det(m), 6);
    VLT_CHECK_EQUAL(det(TMat3(vl_I)), 1);
    VLT_CHECK_EQUAL(det(TMat3(1, 2, 3, 4, 5, 6, 7, 8, 9)), 0);   // singular
    VLT_CHECK_EQUAL(det(TMat3(2, 7, -1, 0, 3, 5, 0, 0, 4)), 24); // triangular: product of diagonal
    VLT_CHECK_EQUAL(det(trans(m)), det(m));
    VLT_CHECK_NEAR(det(m * TElt(2)), 8 * det(m), TEST_EPS * 10);

    // Swapping two rows negates the determinant
    VLT_CHECK_EQUAL(det(TMat3(m.y, m.x, m.z)), -det(m));

    TMat3 n(1, -1, 2, 0, 4, 1, 3, 2, 0);
    VLT_CHECK_NEAR(det(m * n), det(m) * det(n), TEST_EPS * 100);

    VLT_CHECK_MAT_NEAR(m * inv(m), TMat3(vl_I), TEST_EPS);
    VLT_CHECK_MAT_NEAR(inv(m) * m, TMat3(vl_I), TEST_EPS);
    VLT_CHECK_MAT_NEAR(inv(inv(m)), m, TEST_EPS * 10);
    VLT_CHECK_NEAR(det(inv(m)), 1 / det(m), TEST_EPS);

    VLT_CHECK_MAT_NEAR(m * trans(adj(m)), det(m) * TMat3(vl_I), TEST_EPS * 10);

    VLT_CHECK_MAT_EQUAL(abs(TMat3(-1, 2, -3, 4, -5, 6, -7, 8, -9)), TMat3(1, 2, 3, 4, 5, 6, 7, 8, 9));

    TMat3 op = oprod(TVec3(1, 2, 3), TVec3(4, 5, 6));
    VLT_CHECK_MAT_EQUAL(op, TMat3(4, 5, 6, 8, 10, 12, 12, 15, 18));
    VLT_CHECK_EQUAL(det(op), 0);    // rank one
}


// --- Mat4 -------------------------------------------------------------------

namespace
{
    TMat4 TestMat4()
    {
        return TMat4(4, 1, 0, 2,
                     1, 5, 1, 0,
                     0, 1, 6, 1,
                     2, 0, 1, 7);
    }
}

VLT_TEST(VL_VS(TestMat4Construct))
{
    TMat4 m( 1,  2,  3,  4,
             5,  6,  7,  8,
             9, 10, 11, 12,
            13, 14, 15, 16);

    VLT_CHECK(m.Rows() == 4 && m.Cols() == 4 && m.Elts() == 16);
    VLT_CHECK(m(0, 3) == 4 && m(3, 0) == 13 && m(2, 2) == 11);
    VLT_CHECK(m[3][3] == 16);
    VLT_CHECK_VEC_EQUAL(m.w, TVec4(13, 14, 15, 16));

    const TElt* p = m.Ref();
    VLT_CHECK(p[4] == 5 && p[15] == 16);

    VLT_CHECK_MAT_EQUAL(TMat4(TVec4(1, 2, 3, 4), TVec4(5, 6, 7, 8), TVec4(9, 10, 11, 12), TVec4(13, 14, 15, 16)), m);

    TElt data[16];
    for (int i = 0; i < 16; i++)
        data[i] = TElt(i + 1);
    VLT_CHECK_MAT_EQUAL(TMat4(data), m);

    VLT_CHECK_MAT_EQUAL(TMat4(vl_I), TMat4(TVec4(1, 1, 1, 1)));
    VLT_CHECK_MAT_EQUAL(TMat4(TVec4(1, 2, 3, 4)), TMat4(1, 0, 0, 0, 0, 2, 0, 0, 0, 0, 3, 0, 0, 0, 0, 4));
    VLT_CHECK_MAT_EQUAL(TMat4(vl_1) - TMat4(vl_1), TMat4(vl_0));

    TMat3 m3(1, 2, 3, 4, 5, 6, 7, 8, 9);
    VLT_CHECK_MAT_EQUAL(TMat4(m3), TMat4(1, 2, 3, 0, 4, 5, 6, 0, 7, 8, 9, 0, 0, 0, 0, 1));
    VLT_CHECK_MAT_EQUAL(TMat4(m3, 2), TMat4(1, 2, 3, 0, 4, 5, 6, 0, 7, 8, 9, 0, 0, 0, 0, 2));
    VLT_CHECK_MAT_EQUAL(m.AsMat3(), TMat3(1, 2, 3, 5, 6, 7, 9, 10, 11));

    TMat4 n;
    n.MakeDiag(TVec4(1, 2, 3, 4));
    VLT_CHECK_MAT_EQUAL(n, TMat4(TVec4(1, 2, 3, 4)));
    n.MakeBlock(2);
    VLT_CHECK_MAT_EQUAL(n, TMat4(vl_1) * TElt(2));
    n = vl_I;
    VLT_CHECK_MAT_EQUAL(n, TMat4(vl_I));
}

VLT_TEST(VL_VS(TestMat4Arithmetic))
{
    TMat4 m = TestMat4();
    TMat4 n(1, 2, 0, -1,
            0, 1, 3,  0,
            2, 0, 1,  1,
           -1, 1, 0,  2);

    VLT_CHECK_MAT_EQUAL(m * n, RefMatMul(m, n));
    VLT_CHECK_MAT_EQUAL(n * m, RefMatMul(n, m));
    VLT_CHECK_MAT_NEAR((m * n) * m, m * (n * m), TEST_EPS * 1000);
    VLT_CHECK_MAT_EQUAL(m + n - n, m);
    VLT_CHECK_MAT_EQUAL(-m + m, TMat4(vl_0));
    VLT_CHECK_MAT_EQUAL(TElt(3) * m, m * TElt(3));
    VLT_CHECK_MAT_NEAR(m / TElt(4), m * TElt(0.25), TEST_EPS);
    VLT_CHECK(&(+m) == &m);

    TMat4 c(m);
    c *= n;
    VLT_CHECK_MAT_EQUAL(c, m * n);
    c = m;
    c += n;
    VLT_CHECK_MAT_EQUAL(c, m + n);
    c -= n;
    c *= TElt(2);
    c /= TElt(2);
    VLT_CHECK_MAT_NEAR(c, m, TEST_EPS);

    TVec4 v(1, -1, 2, 0.5);
    VLT_CHECK_VEC_EQUAL(m * v, RefMatVecMul(m, v));
    VLT_CHECK_VEC_EQUAL(v * m, trans(m) * v);
    TVec4 u(v);
    u *= m;
    VLT_CHECK_VEC_EQUAL(u, v * m);

    VLT_CHECK(m == TestMat4());
    VLT_CHECK(m != n);
    VLT_CHECK(n < m + TMat4(vl_1) * TElt(10));
    VLT_CHECK(m >= m);
}

VLT_TEST(VL_VS(TestMat4Functions))
{
    TMat4 m = TestMat4();

    VLT_CHECK_VEC_EQUAL(row(m, 3), TVec4(2, 0, 1, 7));
    VLT_CHECK_VEC_EQUAL(col(m, 0), TVec4(4, 1, 0, 2));

    TMat4 c(m);
    set_col(c, 3, TVec4(vl_1));
    VLT_CHECK_VEC_EQUAL(col(c, 3), TVec4(vl_1));
    set_row(c, 2, TVec4(vl_0));
    VLT_CHECK_VEC_EQUAL(row(c, 2), TVec4(vl_0));

    VLT_CHECK_MAT_EQUAL(trans(trans(m)), m);
    VLT_CHECK_EQUAL(trans(m)(1, 3), m(3, 1));
    VLT_CHECK_EQUAL(trace(m), 22);
    VLT_CHECK_EQUAL(det(TMat4(vl_I)), 1);
    VLT_CHECK_EQUAL(det(TMat4(2, 1, 3, 4, 0, 3, 5, 6, 0, 0, 4, 7, 0, 0, 0, 5)), 120);  // triangular
    VLT_CHECK_EQUAL(det(TMat4(m.y, m.x, m.z, m.w)), -det(m));
    VLT_CHECK_NEAR(det(trans(m)), det(m), TEST_EPS * 100);
    VLT_CHECK_NEAR(det(m * TElt(2)), 16 * det(m), TEST_EPS * 1000);

    TMat4 n(1, 2, 0, -1, 0, 1, 3, 0, 2, 0, 1, 1, -1, 1, 0, 2);
    VLT_CHECK_NEAR(det(m * n) / (det(m) * det(n)), 1, TEST_EPS * 10);

    VLT_CHECK_MAT_NEAR(m * inv(m), TMat4(vl_I), TEST_EPS);
    VLT_CHECK_MAT_NEAR(inv(m) * m, TMat4(vl_I), TEST_EPS);
    VLT_CHECK_MAT_NEAR(inv(inv(m)), m, TEST_EPS * 100);
    VLT_CHECK_MAT_NEAR(m * trans(adj(m)), det(m) * TMat4(vl_I), TEST_EPS * 1000);

    VLT_CHECK_MAT_EQUAL(abs(-m), m);
    TMat4 op = oprod(TVec4(1, 2, 3, 4), TVec4(1, 0, -1, 2));
    VLT_CHECK_VEC_EQUAL(op[2], TVec4(3, 0, -3, 6));
    VLT_CHECK_VEC_EQUAL(col(op, 3), TVec4(2, 4, 6, 8));
}
