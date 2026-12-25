/*
    File:       TestVecN.inl

    Function:   Tests for the generic run-time sized vector types: Vec,
                ConstVec, RefVec, ConstRefVec, SliceVec, ConstSliceVec.

    Copyright:  Andrew Willmott
*/

namespace
{
    TElt Half(TElt x)
    {
        return x / 2;
    }

    TElt AddElts(TElt a, TElt b)
    {
        return a + b;
    }

    TElt MaxElt(TElt a, TElt b)
    {
        return a > b ? a : b;
    }
}

VLT_TEST(VL_VS(TestVecConstruct))
{
    TVec null;
    VLT_CHECK(null.IsNull());
    VLT_CHECK(null.Elts() == 0);

    TVec u(5);
    VLT_CHECK(!u.IsNull());
    VLT_CHECK(u.Elts() == 5);

    TVec a(4, 1.0, 2.0, 3.0, 4.0);
    VLT_CHECK(a.Elts() == 4);
    VLT_CHECK(a[0] == 1 && a[1] == 2 && a[2] == 3 && a[3] == 4);
    VLT_CHECK(a.Ref() == a.data);

    TVec ai(3, 5, 6, 7);  // int varargs
    VLT_CHECK_VEC_EQUAL(ai, TVec3(5, 6, 7));

    TVec il({ 1, 2, 3, 4 });
    VLT_CHECK_VEC_EQUAL(il, a);

    VLT_CHECK_VEC_EQUAL(TVec(3, vl_0), TVec3(0, 0, 0));
    VLT_CHECK_VEC_EQUAL(TVec(3, vl_1), TVec3(1, 1, 1));
    VLT_CHECK_VEC_EQUAL(TVec(5, vl_axis(3)), TVec({ 0, 0, 0, 1, 0 }));
    VLT_CHECK_VEC_EQUAL(TVec(5, vl_minus_axis(1)), TVec({ 0, -1, 0, 0, 0 }));
    VLT_CHECK_VEC_EQUAL(TVec(4, vl_w), TVec4(vl_w));

    // From fixed-size vectors
    TVec v3(TVec3(1, 2, 3));
    VLT_CHECK(v3.Elts() == 3);
    VLT_CHECK_VEC_EQUAL(v3, TVec3(1, 2, 3));
    VLT_CHECK_VEC_EQUAL(TVec(TVec2(8, 9)), TVec2(8, 9));

    // From refs and slices
    TElt data[3] = { 4, 5, 6 };
    VLT_CHECK_VEC_EQUAL(TVec(TConstRefVec(3, data)), TVec3(4, 5, 6));
    VLT_CHECK_VEC_EQUAL(TVec(TConstSliceVec(2, 2, data)), TVec2(4, 6));

    // Copy is deep
    TVec b(a);
    VLT_CHECK(b.data != a.data);
    VLT_CHECK_VEC_EQUAL(b, a);
    b[0] = 100;
    VLT_CHECK(a[0] == 1);
}

VLT_TEST(VL_VS(TestVecMove))
{
    TVec a(3, 1.0, 2.0, 3.0);
    TElt* p = a.data;

    TVec b(static_cast<TVec&&>(a));
    VLT_CHECK(b.data == p);
    VLT_CHECK_VEC_EQUAL(b, TVec3(1, 2, 3));
    VLT_CHECK(a.data == 0);

    TVec c(2, vl_0);
    c = static_cast<TVec&&>(b);
    VLT_CHECK(c.data == p);
    VLT_CHECK(c.Elts() == 3);
    VLT_CHECK(b.data == 0);

    // A moved-from vector should be null, and reusable
    VLT_CHECK(a.IsNull());
    VLT_CHECK(b.IsNull());
    VLT_CHECK(a.Elts() == 0);
    a.SetSize(3);
    VLT_CHECK(a.data != 0);
    a = c;
    VLT_CHECK_VEC_EQUAL(a, TVec3(1, 2, 3));

    // Function return values are moved
    TVec d = TVec(2, vl_1) + TVec(2, vl_1);
    VLT_CHECK_VEC_EQUAL(d, TVec2(2, 2));
}

VLT_TEST(VL_VS(TestVecSize))
{
    TVec a(4, vl_1);

    a.SetSize(2);
    VLT_CHECK(a.Elts() == 2);
    a.SetSize(8);
    VLT_CHECK(a.Elts() == 8);
    a = vl_0;
    VLT_CHECK_VEC_EQUAL(a, TVec(8, vl_0));

    TVec b(3, vl_1);
    a.SetSize(b);
    VLT_CHECK(a.Elts() == 3);

    TElt data[6] = { 1, 2, 3, 4, 5, 6 };
    a.SetSize(TConstSliceVec(2, 3, data));
    VLT_CHECK(a.Elts() == 2);

    a.MakeNull();
    VLT_CHECK(a.IsNull());
    VLT_CHECK(a.Elts() == 0);
    VLT_CHECK(a.data == 0);

    // Assignment resizes a null or differently-sized vector
    TVec c;
    c = b;
    VLT_CHECK_VEC_EQUAL(c, b);
    TVec d(10, vl_0);
    d = b;
    VLT_CHECK(d.Elts() == 3);
    VLT_CHECK_VEC_EQUAL(d, b);

    // Self assignment
    TVec& dAlias = d;
    d = dAlias;
    VLT_CHECK_VEC_EQUAL(d, b);
}

VLT_TEST(VL_VS(TestVecAssign))
{
    TVec a(4);

    a = vl_1;
    VLT_CHECK_VEC_EQUAL(a, TVec4(vl_1));
    a = vl_0;
    VLT_CHECK_VEC_EQUAL(a, TVec4(vl_0));
    a = vl_z;
    VLT_CHECK_VEC_EQUAL(a, TVec4(vl_z));
    a = vl_minus_y;
    VLT_CHECK_VEC_EQUAL(a, TVec4(vl_minus_y));
    a = vl_axis(3);
    VLT_CHECK_VEC_EQUAL(a, TVec4(vl_w));

    // Documented example: assigning a constant keeps the vector's size
    TVec v8(8);
    v8 = vl_axis(6);
    VLT_CHECK(v8.Elts() == 8);
    VLT_CHECK_EQUAL(v8[6], 1);
    VLT_CHECK_EQUAL(sum(v8), 1);

    a.MakeZero();
    VLT_CHECK_VEC_EQUAL(a, TVec4(vl_0));
    a.MakeUnit(2, 5);
    VLT_CHECK_VEC_EQUAL(a, TVec4(0, 0, 5, 0));
    a.MakeBlock(3);
    VLT_CHECK_VEC_EQUAL(a, TVec4(3, 3, 3, 3));

    // From Vec234
    a = TVec4(1, 2, 3, 4);
    VLT_CHECK_VEC_EQUAL(a, TVec4(1, 2, 3, 4));

    // Vec234 from Vec
    TVec4 v4(a);
    VLT_CHECK_VEC_EQUAL(v4, TVec4(1, 2, 3, 4));
    TVec3 v3;
    v3 = TVec(3, 7.0, 8.0, 9.0);
    VLT_CHECK_VEC_EQUAL(v3, TVec3(7, 8, 9));
    TVec2 v2(TVec({ 5, 6 }));
    VLT_CHECK_VEC_EQUAL(v2, TVec2(5, 6));
}

VLT_TEST(VL_VS(TestVecArithmetic))
{
    TVec a({ 1, 2, 3, 4, 5 });
    TVec b({ 2, -1, 4, 0.5, 10 });

    VLT_CHECK_VEC_EQUAL(a + b, TVec({ 3, 1, 7, 4.5, 15 }));
    VLT_CHECK_VEC_EQUAL(a - b, TVec({ -1, 3, -1, 3.5, -5 }));
    VLT_CHECK_VEC_EQUAL(a * b, TVec({ 2, -2, 12, 2, 50 }));
    VLT_CHECK_VEC_NEAR (a / b, TVec({ 0.5, -2, 0.75, 8, 0.5 }), TEST_EPS);
    VLT_CHECK_VEC_EQUAL(-a, TVec({ -1, -2, -3, -4, -5 }));
    VLT_CHECK_VEC_EQUAL(a * TElt(2), TVec({ 2, 4, 6, 8, 10 }));
    VLT_CHECK_VEC_EQUAL(TElt(2) * a, TVec({ 2, 4, 6, 8, 10 }));
    VLT_CHECK_VEC_EQUAL(a / TElt(2), TVec({ 0.5, 1, 1.5, 2, 2.5 }));
    VLT_CHECK_VEC_EQUAL(+a, a);

    TVec c(a);
    c += b;
    VLT_CHECK_VEC_EQUAL(c, a + b);
    c -= b;
    VLT_CHECK_VEC_EQUAL(c, a);
    c *= b;
    VLT_CHECK_VEC_EQUAL(c, a * b);
    c /= b;
    VLT_CHECK_VEC_NEAR(c, a, TEST_EPS);
    c *= TElt(4);
    VLT_CHECK_VEC_EQUAL(c, a * TElt(4));
    c /= TElt(4);
    VLT_CHECK_VEC_EQUAL(c, a);

    // In-place with self aliasing
    c += c;
    VLT_CHECK_VEC_EQUAL(c, a * TElt(2));
    c -= c;
    VLT_CHECK_VEC_EQUAL(c, TVec(5, vl_0));

    // Mixed with Vec234
    TVec d(3, vl_1);
    VLT_CHECK_VEC_EQUAL(d + TVec3(1, 2, 3), TVec3(2, 3, 4));
}

VLT_TEST(VL_VS(TestVecFunctions))
{
    TVec a({ 1, 2, 3, 4, 5 });
    TVec b({ 2, -1, 4, 0.5, 10 });

    VLT_CHECK_EQUAL(dot(a, b), 2 - 2 + 12 + 2 + 50);
    VLT_CHECK_EQUAL(sqrlen(a), 55);
    VLT_CHECK_NEAR(len(a), std::sqrt(TElt(55)), TEST_EPS);
    VLT_CHECK_EQUAL(sum(a), 15);
    VLT_CHECK_VEC_NEAR(norm(a), a / len(a), TEST_EPS);
    VLT_CHECK_NEAR(len(norm(b)), 1, TEST_EPS);
    VLT_CHECK_VEC_EQUAL(norm_safe(TVec(3, vl_0)), TVec(3, vl_0));
    VLT_CHECK_VEC_EQUAL(abs(-a), a);
    VLT_CHECK_VEC_EQUAL(clamped(TVec({ 1e-9, -1, -1e-9, 0.5 })), TVec({ 0, -1, 0, 0.5 }));
    VLT_CHECK_VEC_EQUAL(clamped(TVec({ 0.1, -0.2, 0.3 }), TElt(0.25)), TVec({ 0, 0, 0.3 }));

    // Element-wise application and reduction
    VLT_CHECK_VEC_EQUAL(transformed(a, Half), a / TElt(2));
    TVec c(a);
    transform(c, Half);
    VLT_CHECK_VEC_EQUAL(c, a / TElt(2));
    VLT_CHECK_EQUAL(reduced(a, AddElts), 15);
    VLT_CHECK_EQUAL(reduced(b, MaxElt), 10);

    // Standard math wrappers
    TVec sq({ 1, 4, 9 });
    VLT_CHECK_VEC_NEAR(sqrt(sq), TVec({ 1, 2, 3 }), TEST_EPS);
    VLT_CHECK_VEC_EQUAL(floor(TVec({ 1.5, -1.5, 2 })), TVec({ 1, -2, 2 }));
    VLT_CHECK_VEC_EQUAL(ceil (TVec({ 1.5, -1.5, 2 })), TVec({ 2, -1, 2 }));
    VLT_CHECK_VEC_EQUAL(round(TVec({ 1.4, -1.6, 2.5 })), TVec({ 1, -2, 3 }));
    VLT_CHECK_VEC_NEAR(exp(TVec({ 0, 1 })), TVec2(1, std::exp(TElt(1))), TEST_EPS);
    VLT_CHECK_VEC_NEAR(log(TVec({ 1, std::exp(TElt(2)) })), TVec2(0, 2), TEST_EPS);
    VLT_CHECK_VEC_NEAR(sin(TVec({ 0, VL_CS(halfPi) })), TVec2(0, 1), TEST_EPS);
    VLT_CHECK_VEC_NEAR(cos(TVec({ 0, VL_CS(pi) })), TVec2(1, -1), TEST_EPS);
    VLT_CHECK_VEC_NEAR(tan(TVec({ 0, VL_CS(quarterPi) })), TVec2(0, 1), TEST_EPS);
    VLT_CHECK_VEC_NEAR(asin(TVec({ 0, 1 })), TVec2(0, VL_CS(halfPi)), TEST_EPS);
    VLT_CHECK_VEC_NEAR(acos(TVec({ 1, 0 })), TVec2(0, VL_CS(halfPi)), TEST_EPS);
    VLT_CHECK_VEC_NEAR(atan(TVec({ 0, 1 })), TVec2(0, VL_CS(quarterPi)), TEST_EPS);
    VLT_CHECK_EQUAL(vl_min(b), -1);
    VLT_CHECK_EQUAL(vl_max(b), 10);
}

VLT_TEST(VL_VS(TestVecCompare))
{
    TVec a({ 1, 2, 3 });
    TVec b({ 2, 3, 4 });
    TVec c({ 1, 2, 4 });

    VLT_CHECK(a == TVec({ 1, 2, 3 }));
    VLT_CHECK(a != c);
    VLT_CHECK(!(a != a));
    VLT_CHECK(a < b);
    VLT_CHECK(!(a < c));
    VLT_CHECK(a <= c);
    VLT_CHECK(b > a);
    VLT_CHECK(!(c > a));
    VLT_CHECK(c >= a);

    // Lexicographic compare, e.g., for sorting
    VLT_CHECK(Compare(a, a) == 0);
    VLT_CHECK(Compare(a, c) == -1);
    VLT_CHECK(Compare(c, a) == 1);
    VLT_CHECK(Compare(TVec({ 1, 5, 0 }), c) == 1);
    VLT_CHECK(Compare(TVec({ 0, 9, 9 }), a) == -1);
}

VLT_TEST(VL_VS(TestVecLowLevel))
{
    TVec a({ 1, 2, 3, 4 });
    TVec b({ 4, 3, -2, 1 });
    TVec r(4);

    Add(a, b, r);
    VLT_CHECK_VEC_EQUAL(r, a + b);
    Subtract(a, b, r);
    VLT_CHECK_VEC_EQUAL(r, a - b);
    Multiply(a, b, r);
    VLT_CHECK_VEC_EQUAL(r, a * b);
    Divide(a, b, r);
    VLT_CHECK_VEC_NEAR(r, a / b, TEST_EPS);
    Negate(a, r);
    VLT_CHECK_VEC_EQUAL(r, -a);
    Multiply(a, TElt(3), r);
    VLT_CHECK_VEC_EQUAL(r, a * TElt(3));
    Divide(a, TElt(2), r);
    VLT_CHECK_VEC_EQUAL(r, a / TElt(2));
    r = b;
    MultiplyAccum(a, TElt(2), r);
    VLT_CHECK_VEC_EQUAL(r, b + a * TElt(2));
    VLT_CHECK_EQUAL(Sum(a), 10);
    VLT_CHECK_EQUAL(InnerProduct(a, b), dot(a, b));
    Normalize(a, r);
    VLT_CHECK_VEC_NEAR(r, norm(a), TEST_EPS);
    NormalizeSafe(TVec(4, vl_0), r);
    VLT_CHECK_VEC_EQUAL(r, TVec(4, vl_0));
    Absolute(TVec({ -1, 2, -3, 0 }), r);
    VLT_CHECK_VEC_EQUAL(r, TVec({ 1, 2, 3, 0 }));

    r = TVec({ 1e-9, 1, -1e-9, -1 });
    Clamp(r);
    VLT_CHECK_VEC_EQUAL(r, TVec({ 0, 1, 0, -1 }));

    // Output may alias the inputs exactly
    r = a;
    Add(r, b, r);
    VLT_CHECK_VEC_EQUAL(r, a + b);
    r = a;
    Multiply(r, r, r);
    VLT_CHECK_VEC_EQUAL(r, a * a);
    r = a;
    Normalize(r, r);
    VLT_CHECK_VEC_NEAR(r, norm(a), TEST_EPS);
}

VLT_TEST(VL_VS(TestRefVec))
{
    TElt data[5] = { 1, 2, 3, 4, 5 };
    TRefVec r(data);    // C array wrapper

    VLT_CHECK(r.Elts() == 5);
    VLT_CHECK(r.Ref() == data);
    VLT_CHECK(!r.IsNull());
    VLT_CHECK(TRefVec().IsNull());

    r[2] = 30;
    VLT_CHECK(data[2] == 30);

    // Assignment copies values; it doesn't rebind
    TElt other[5] = { 9, 9, 9, 9, 9 };
    TRefVec r2(5, other);
    r = r2;
    VLT_CHECK(r.data == data);
    VLT_CHECK(data[0] == 9 && data[4] == 9);

    r = vl_0;
    VLT_CHECK(data[3] == 0);
    r = vl_axis(1);
    VLT_CHECK_VEC_EQUAL(r, TVec({ 0, 1, 0, 0, 0 }));
    r.MakeBlock(2);
    VLT_CHECK_VEC_EQUAL(r, TVec(5, vl_1) * TElt(2));
    r *= TElt(2);
    VLT_CHECK(data[0] == 4);
    r += r2;
    VLT_CHECK(data[0] == 13);

    // ReferTo rebinds
    r.ReferTo(r2);
    VLT_CHECK(r.data == other);

    // Sub-vectors reference the original data
    TVec v({ 0, 1, 2, 3, 4, 5 });
    VLT_CHECK_VEC_EQUAL(sub(v, 2, 3), TVec3(2, 3, 4));
    VLT_CHECK_VEC_EQUAL(first(v, 2), TVec2(0, 1));
    VLT_CHECK_VEC_EQUAL(last(v, 2), TVec2(4, 5));

    sub(v, 1, 2) = vl_0;
    VLT_CHECK_VEC_EQUAL(v, TVec({ 0, 0, 0, 3, 4, 5 }));
    last(v, 3) *= TElt(10);
    VLT_CHECK_VEC_EQUAL(v, TVec({ 0, 0, 0, 30, 40, 50 }));
    first(v, 3) = TVec3(7, 8, 9);
    VLT_CHECK_VEC_EQUAL(v, TVec({ 7, 8, 9, 30, 40, 50 }));
    VLT_CHECK(sub(v, 1, 3).data == v.data + 1);

    // Const refs
    const TElt cdata[3] = { 1, 2, 3 };
    TConstRefVec cr(cdata);
    VLT_CHECK(cr.Elts() == 3);
    VLT_CHECK_EQUAL(sum(cr), 6);
    VLT_CHECK_VEC_EQUAL(first(cr, 2), TVec2(1, 2));
    TConstRefVec cr2(3, cdata);
    VLT_CHECK(cr2 == cr);
    TConstRefVec cr3;
    VLT_CHECK(cr3.IsNull());
    cr3.ReferTo(cr);
    VLT_CHECK(cr3.data == cdata);

    // Vec234 interop
    TVec3 v3(1, 2, 3);
    TRefVec r3(v3);
    r3[1] = 20;
    VLT_CHECK(v3.y == 20);
    r3 = TVec3(4, 5, 6);
    VLT_CHECK_VEC_EQUAL(v3, TVec3(4, 5, 6));
    TConstRefVec cr4(TVec4(1, 2, 3, 4));
    VLT_CHECK(cr4.Elts() == 4);
}

VLT_TEST(VL_VS(TestRefVecAliasing))
{
    TElt data[8] = { 0, 1, 2, 3, 4, 5, 6, 7 };
    TRefVec all(data);
    TRefVec lo(4, data);
    TRefVec hi(4, data + 4);
    TRefVec mid(4, data + 2);

    VLT_CHECK(same_size(lo, hi));
    VLT_CHECK(!same_size(lo, all));

    VLT_CHECK(!can_alias(lo, hi));
    VLT_CHECK(can_alias(lo, mid));
    VLT_CHECK(can_alias(all, hi));
    VLT_CHECK(can_alias(lo, lo));
    VLT_CHECK(!can_alias(lo, TRefVec()));

    VLT_CHECK(same_or_disjoint(lo, lo));
    VLT_CHECK(same_or_disjoint(lo, hi));
    VLT_CHECK(!same_or_disjoint(lo, mid));
}

VLT_TEST(VL_VS(TestSliceVec))
{
    TElt data[9] = { 0, 1, 2, 3, 4, 5, 6, 7, 8 };
    TSliceVec s(3, 3, data);   // elements 0, 3, 6

    VLT_CHECK(s.Elts() == 3);
    VLT_CHECK(!s.IsNull());
    VLT_CHECK(TSliceVec().IsNull());
    VLT_CHECK_VEC_EQUAL(s, TVec3(0, 3, 6));

    s[1] = 30;
    VLT_CHECK(data[3] == 30);

    s = vl_1;
    VLT_CHECK(data[0] == 1 && data[3] == 1 && data[6] == 1);
    VLT_CHECK(data[1] == 1 && data[2] == 2);    // untouched
    s = vl_z;
    VLT_CHECK_VEC_EQUAL(s, TVec3(vl_z));
    s = vl_minus_x;
    VLT_CHECK_VEC_EQUAL(s, TVec3(vl_minus_x));
    s = TVec3(4, 5, 6);
    VLT_CHECK_VEC_EQUAL(s, TVec3(4, 5, 6));
    s.MakeUnit(1, 2);
    VLT_CHECK_VEC_EQUAL(s, TVec3(0, 2, 0));
    s.MakeBlock(3);
    VLT_CHECK_VEC_EQUAL(s, TVec3(3, 3, 3));
    s.MakeZero();
    VLT_CHECK_VEC_EQUAL(s, TVec3(vl_0));

    // Arithmetic
    s = TVec3(1, 2, 3);
    TSliceVec t(3, 3, data + 1);
    t = TVec3(10, 20, 30);
    VLT_CHECK_VEC_EQUAL(s + t, TVec3(11, 22, 33));
    VLT_CHECK_VEC_EQUAL(t - s, TVec3(9, 18, 27));
    VLT_CHECK_VEC_EQUAL(s * t, TVec3(10, 40, 90));
    VLT_CHECK_VEC_EQUAL(t / s, TVec3(10, 10, 10));
    VLT_CHECK_VEC_EQUAL(-s, TVec3(-1, -2, -3));
    VLT_CHECK_VEC_EQUAL(s * TElt(2), TVec3(2, 4, 6));
    VLT_CHECK_VEC_EQUAL(TElt(2) * s, TVec3(2, 4, 6));
    VLT_CHECK_VEC_EQUAL(t / TElt(10), TVec3(1, 2, 3));
    VLT_CHECK_EQUAL(dot(s, t), 140);
    VLT_CHECK_EQUAL(sqrlen(s), 14);
    VLT_CHECK_NEAR(len(s), std::sqrt(TElt(14)), TEST_EPS);
    VLT_CHECK_EQUAL(sum(t), 60);
    VLT_CHECK_VEC_NEAR(norm(s), norm(TVec3(1, 2, 3)), TEST_EPS);
    VLT_CHECK_VEC_EQUAL(abs(-s), s);
    VLT_CHECK_EQUAL(reduced(s, MaxElt), 3);

    t += s;
    VLT_CHECK_VEC_EQUAL(t, TVec3(11, 22, 33));
    t -= s;
    t *= s;
    VLT_CHECK_VEC_EQUAL(t, TVec3(10, 40, 90));
    t /= s;
    t *= TElt(0.5);
    VLT_CHECK_VEC_EQUAL(t, TVec3(5, 10, 15));
    t /= TElt(5);
    VLT_CHECK_VEC_EQUAL(t, TVec3(1, 2, 3));

    VLT_CHECK(s == t);
    VLT_CHECK(!(s != t));
    t[2] = 4;
    VLT_CHECK(s != t);
    VLT_CHECK(s <= t);
    VLT_CHECK(!(s < t));
    VLT_CHECK(Compare(s, t) == -1);

    // Mixing slices and refs
    TVec v({ 1, 1, 1 });
    VLT_CHECK_VEC_EQUAL(s + v, TVec3(2, 3, 4));
    VLT_CHECK_VEC_EQUAL(v * s, TVec3(1, 2, 3));
}

VLT_TEST(VL_VS(TestSliceVecSub))
{
    TElt data[10] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9 };
    TSliceVec evens(5, 2, data);

    VLT_CHECK_VEC_EQUAL(evens, TVec({ 0, 2, 4, 6, 8 }));
    VLT_CHECK_VEC_EQUAL(sub(evens, 1, 3), TVec3(2, 4, 6));
    VLT_CHECK_VEC_EQUAL(first(evens, 2), TVec2(0, 2));
    VLT_CHECK_VEC_EQUAL(last(evens, 2), TVec2(6, 8));
    VLT_CHECK_VEC_EQUAL(reverse(evens), TVec({ 8, 6, 4, 2, 0 }));
    VLT_CHECK_VEC_EQUAL(reverse(reverse(evens)), evens);

    reverse(evens) = TVec({ 1, 2, 3, 4, 5 });
    VLT_CHECK(data[0] == 5 && data[8] == 1);

    // Reverse of a dense vector
    TVec v({ 1, 2, 3 });
    TSliceVec sv = v;
    VLT_CHECK_VEC_EQUAL(reverse(sv), TVec3(3, 2, 1));

    // Iteration
    TSliceVec odds(5, 2, data + 1);
    TElt total = 0;
    for (TElt& e : odds)
    {
        total += e;
        e = 0;
    }
    VLT_CHECK_EQUAL(total, 1 + 3 + 5 + 7 + 9);
    VLT_CHECK(data[1] == 0 && data[9] == 0);

    TElt count = 0;
    for (const TElt& e : TConstSliceVec(odds))
        count += 1 + e;
    VLT_CHECK_EQUAL(count, 5);
}

VLT_TEST(VL_VS(TestSliceVecRepeat))
{
    TElt data[4] = { 1, 2, 3, 4 };
    TSliceVec s(4, 1, data);
    TElt two = 2;

    TConstSliceVec r = repeat(two, 4);
    VLT_CHECK(r.Elts() == 4);
    VLT_CHECK_VEC_EQUAL(r, TVec4(2, 2, 2, 2));

    // A size-less repeat adopts the size of what it's combined with
    TConstSliceVec rr = repeat(two);
    VLT_CHECK(rr.Elts() == VL_REPEAT);
    VLT_CHECK(compatible(s, rr));
    VLT_CHECK(compatible(rr, s));
    VLT_CHECK(!compatible(rr, rr));
    VLT_CHECK(repeat_elts(s, rr) == 4);

    VLT_CHECK_EQUAL(dot(s, rr), 20);
    s += rr;
    VLT_CHECK_VEC_EQUAL(s, TVec4(3, 4, 5, 6));
    s -= rr;
    s *= rr;
    VLT_CHECK_VEC_EQUAL(s, TVec4(2, 4, 6, 8));
    s /= rr;
    VLT_CHECK_VEC_EQUAL(s, TVec4(1, 2, 3, 4));
    VLT_CHECK(TVec4(2, 2, 2, 2) == TVec4(repeat(two, 4)));

    s = rr;
    VLT_CHECK_VEC_EQUAL(s, TVec4(2, 2, 2, 2));
    VLT_CHECK(s == rr);
    VLT_CHECK(s <= rr && s >= rr);
    VLT_CHECK(!(s < rr) && !(s > rr));

    // Slice interop with Vec234
    TVec3 v3(repeat(two, 3));
    VLT_CHECK_VEC_EQUAL(v3, TVec3(2, 2, 2));
}

VLT_TEST(VL_VS(TestSliceVecLowLevel))
{
    TElt aData[6] = { 1, 0, 2, 0, 3, 0 };
    TElt bData[3] = { 4, 5, 6 };
    TElt rData[6] = { 0, -1, 0, -1, 0, -1 };

    TConstSliceVec a(3, 2, aData);
    TConstSliceVec b(3, 1, bData);
    TSliceVec r(3, 2, rData);

    Add(a, b, r);
    VLT_CHECK_VEC_EQUAL(r, TVec3(5, 7, 9));
    VLT_CHECK(rData[1] == -1 && rData[3] == -1);    // gaps untouched
    Subtract(a, b, r);
    VLT_CHECK_VEC_EQUAL(r, TVec3(-3, -3, -3));
    Multiply(a, b, r);
    VLT_CHECK_VEC_EQUAL(r, TVec3(4, 10, 18));
    Divide(b, a, r);
    VLT_CHECK_VEC_EQUAL(r, TVec3(4, 2.5, 2));
    Negate(a, r);
    VLT_CHECK_VEC_EQUAL(r, TVec3(-1, -2, -3));
    Multiply(a, TElt(2), r);
    VLT_CHECK_VEC_EQUAL(r, TVec3(2, 4, 6));
    MultiplyAccum(a, TElt(1), r);
    VLT_CHECK_VEC_EQUAL(r, TVec3(3, 6, 9));
    Divide(a, TElt(2), r);
    VLT_CHECK_VEC_EQUAL(r, TVec3(0.5, 1, 1.5));
    VLT_CHECK_EQUAL(Sum(a), 6);
    VLT_CHECK_EQUAL(InnerProduct(a, b), 32);
    Normalize(a, r);
    VLT_CHECK_VEC_NEAR(r, norm(TVec3(1, 2, 3)), TEST_EPS);
    NormalizeSafe(a, r);
    VLT_CHECK_VEC_NEAR(r, norm(TVec3(1, 2, 3)), TEST_EPS_REG);
    Absolute(TConstSliceVec(3, 1, bData), r);
    VLT_CHECK_VEC_EQUAL(r, TVec3(4, 5, 6));
    r = TVec3(1e-9, -1e-9, 1);
    Clamp(r);
    VLT_CHECK_VEC_EQUAL(r, TVec3(0, 0, 1));

    TSliceVec r2(3, 2, rData);
    transform(r2, Half);
    VLT_CHECK_VEC_EQUAL(r, TVec3(0, 0, 0.5));
    VLT_CHECK_VEC_EQUAL(transformed(b, Half), TVec3(2, 2.5, 3));
    VLT_CHECK_VEC_EQUAL(clamped(TConstSliceVec(3, 1, bData), TElt(4.5)), TVec3(0, 5, 6));

    VLT_CHECK(same_size(a, b));
    VLT_CHECK(can_alias(r, r2));
    VLT_CHECK(!can_alias(a, b));
}

VLT_TEST(VL_VS(TestConstVec))
{
    TConstVec a(3, 1.0, 2.0, 3.0);
    VLT_CHECK(a.Elts() == 3);
    VLT_CHECK_VEC_EQUAL(a, TVec3(1, 2, 3));

    TConstVec b({ 4, 5, 6 });
    VLT_CHECK_VEC_EQUAL(a + b, TVec3(5, 7, 9));
    VLT_CHECK_EQUAL(dot(a, b), 32);

    TConstVec c(b);
    VLT_CHECK(c.data != b.data);
    VLT_CHECK_VEC_EQUAL(c, b);
}
