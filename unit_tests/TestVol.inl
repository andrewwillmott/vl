/*
    File:       TestVol.inl

    Function:   Tests for the generic volume types: Vol, RefVol, SliceVol.
                A volume is a stack of 'slices' matrices, each rows x cols,
                stored densely with element (i, j, k) at (i * rows + j) * cols + k.

    Copyright:  Andrew Willmott
*/

namespace
{
    // 2 x 3 x 4 volume with v(i, j, k) = 100 i + 10 j + k
    TVol TestVol234()
    {
        TVol v(2, 3, 4);

        for (int i = 0; i < 2; i++)
            for (int j = 0; j < 3; j++)
                for (int k = 0; k < 4; k++)
                    v(i, j, k) = TElt(100 * i + 10 * j + k);

        return v;
    }

    TElt VolNegate(TElt x)
    {
        return -x;
    }

    TElt VolSquare(TElt x)
    {
        return x * x;
    }

    TElt VolAdd(TElt a, TElt b)
    {
        return a + b;
    }
}

VLT_TEST(VL_VS(TestVolConstruct))
{
    TVol null;
    VLT_CHECK(null.IsNull());

    TVol v = TestVol234();
    VLT_CHECK(v.Slices() == 2 && v.Rows() == 3 && v.Cols() == 4);
    VLT_CHECK(v.Elts() == 24);
    VLT_CHECK(!v.IsNull());

    // Layout
    VLT_CHECK(v.data[0] == 0);
    VLT_CHECK(v.data[1] == 1);
    VLT_CHECK(v.data[4] == 10);
    VLT_CHECK(v.data[12] == 100);
    VLT_CHECK(v.Ref()[23] == 123);
    VLT_CHECK_EQUAL(v(1, 2, 3), 123);

    // Slice indexing gives a matrix reference
    VLT_CHECK(v[1].Rows() == 3 && v[1].Cols() == 4);
    VLT_CHECK_EQUAL(v[1](2, 1), 121);
    v[0](0, 0) = -1;
    VLT_CHECK(v.data[0] == -1);
    v[1] = vl_0;
    VLT_CHECK_EQUAL(v(1, 1, 1), 0);
    VLT_CHECK_EQUAL(v(0, 1, 1), 11);

    VLT_CHECK_VOL_EQUAL(TVol(2, 2, 2, vl_1), TVol(2, 2, 2, vl_1));
    TVol ones(2, 2, 2, vl_1);
    VLT_CHECK_EQUAL(sum(ones), 8);
    VLT_CHECK_EQUAL(sum(TVol(3, 1, 2, vl_0)), 0);

    TVol il({ TMat(2, 2, vl_I), TMat(2, 2, vl_1) });
    VLT_CHECK(il.Slices() == 2 && il.Rows() == 2 && il.Cols() == 2);
    VLT_CHECK_MAT_EQUAL(il[0], TMat2(vl_I));
    VLT_CHECK_MAT_EQUAL(il[1], TMat2(vl_1));

    // Copy is deep
    TVol c(TestVol234());
    TVol d(c);
    VLT_CHECK(d.data != c.data);
    VLT_CHECK_VOL_EQUAL(d, c);
    d(0, 0, 0) = 5;
    VLT_CHECK(c(0, 0, 0) == 0);

    // Views
    VLT_CHECK_VEC_EQUAL(sub(c.AsVec(), 4, 4), TVec4(10, 11, 12, 13));
    VLT_CHECK(c.AsMat().Rows() == 6 && c.AsMat().Cols() == 4);
    VLT_CHECK_VEC_EQUAL(c.AsMat()[3], TVec4(100, 101, 102, 103));
}

VLT_TEST(VL_VS(TestVolMoveSize))
{
    TVol a = TestVol234();
    TElt* p = a.data;

    TVol b(static_cast<TVol&&>(a));
    VLT_CHECK(b.data == p);
    VLT_CHECK(a.data == 0);

    TVol c;
    c = static_cast<TVol&&>(b);
    VLT_CHECK(c.data == p);
    VLT_CHECK(c.Slices() == 2);

    // Moved-from volumes should be null, and reusable
    VLT_CHECK(a.IsNull());
    VLT_CHECK(b.IsNull());
    VLT_CHECK(a.Slices() == 0 && a.Rows() == 0 && a.Cols() == 0);
    b.SetSize(2, 3, 4);
    VLT_CHECK(b.data != 0);
    b = c;
    VLT_CHECK_VOL_EQUAL(b, c);

    TVol d;
    d.SetSize(3, 4, 5);
    VLT_CHECK(d.Slices() == 3 && d.Rows() == 4 && d.Cols() == 5);
    d.SetSize(c);
    VLT_CHECK(d.Slices() == 2 && d.Rows() == 3 && d.Cols() == 4);
    d.MakeNull();
    VLT_CHECK(d.IsNull());

    TVol e;
    e = c;
    VLT_CHECK_VOL_EQUAL(e, c);
    TVol f(1, 1, 1, vl_0);
    f = c;
    VLT_CHECK_VOL_EQUAL(f, c);
}

VLT_TEST(VL_VS(TestVolArithmetic))
{
    TVol a = TestVol234();
    TVol b(2, 3, 4, vl_1);

    TVol s = a + b;
    VLT_CHECK_EQUAL(s(1, 2, 3), 124);
    VLT_CHECK_VOL_EQUAL(s - b, a);
    VLT_CHECK_VOL_EQUAL(a * b, a);                      // component-wise
    VLT_CHECK_VOL_EQUAL((a + b) / (a + b), b);
    VLT_CHECK_VOL_EQUAL(-a + a, TVol(2, 3, 4, vl_0));
    VLT_CHECK_VOL_EQUAL(a * TElt(2), a + a);
    VLT_CHECK_VOL_EQUAL(TElt(2) * a, a + a);
    VLT_CHECK_VOL_EQUAL(a / TElt(2), a * TElt(0.5));
    VLT_CHECK_VOL_EQUAL(hprod(a, b * TElt(3)), a * TElt(3));
    VLT_CHECK_VOL_EQUAL(abs(-a), a);
    VLT_CHECK_VOL_EQUAL(transformed(a, VolNegate), -a);

    TVol c(a);
    c += b;
    VLT_CHECK_VOL_EQUAL(c, a + b);
    c -= b;
    VLT_CHECK_VOL_EQUAL(c, a);
    c *= b * TElt(2);
    VLT_CHECK_VOL_EQUAL(c, a * TElt(2));
    c /= b * TElt(2);
    VLT_CHECK_VOL_EQUAL(c, a);
    c *= TElt(4);
    c /= TElt(4);
    VLT_CHECK_VOL_EQUAL(c, a);

    transform(c, VolSquare);
    VLT_CHECK_VOL_EQUAL(c, hprod(a, a));

    TVol small(1, 2, 2, vl_0);
    small(0, 0, 1) = TElt(1e-9);
    small(0, 1, 0) = 2;
    TVol sc = clamped(small);
    VLT_CHECK_EQUAL(sc(0, 0, 1), 0);
    VLT_CHECK_EQUAL(sc(0, 1, 0), 2);

    TElt total = 0;
    TElt totalSqr = 0;
    for (int i = 0; i < a.Elts(); i++)
    {
        total += a.data[i];
        totalSqr += a.data[i] * a.data[i];
    }
    VLT_CHECK_EQUAL(sum(a), total);
    VLT_CHECK_EQUAL(sumsqr(a), totalSqr);
    VLT_CHECK_NEAR(frob(a), std::sqrt(totalSqr), TEST_EPS * 1000);
    VLT_CHECK_EQUAL(reduced(a, VolAdd), total);
    VLT_CHECK_EQUAL(reduced(a, VolAdd, VolSquare), totalSqr);
    VLT_CHECK_EQUAL(vl_max(a), 123);
    VLT_CHECK_EQUAL(vl_min(a), 0);

    VLT_CHECK(a == TestVol234());
    VLT_CHECK(a != b);
    VLT_CHECK(a < a + b);
    VLT_CHECK(a + b > a);
    VLT_CHECK(a <= a && a >= a);
    VLT_CHECK(!(a < a));
    VLT_CHECK(Compare(a, a) == 0);
    VLT_CHECK(Compare(a, a + b) == -1);
    VLT_CHECK(Compare(a + b, a) == 1);
}

VLT_TEST(VL_VS(TestVolOuterProduct))
{
    TVec a({ 1, 2 });
    TVec b({ 1, 0, -1 });
    TVec c({ 2, 3, 5, 7 });

    TVol v = oprod(a, b, c);
    VLT_CHECK(v.Slices() == 2 && v.Rows() == 3 && v.Cols() == 4);

    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 3; j++)
            for (int k = 0; k < 4; k++)
                VLT_CHECK_EQUAL(v(i, j, k), a[i] * b[j] * c[k]);

    TVol r(2, 3, 4);
    OuterProduct(a, b, c, r);
    VLT_CHECK_VOL_EQUAL(r, v);
}

VLT_TEST(VL_VS(TestVolLowLevel))
{
    TVol a = TestVol234();
    TVol b(2, 3, 4, vl_1);
    TVol r(2, 3, 4);

    Add(a, b, r);
    VLT_CHECK_VOL_EQUAL(r, a + b);
    Subtract(a, b, r);
    VLT_CHECK_VOL_EQUAL(r, a - b);
    Multiply(a, b, r);
    VLT_CHECK_VOL_EQUAL(r, a);
    Divide(a, b * TElt(2), r);
    VLT_CHECK_VOL_EQUAL(r, a * TElt(0.5));
    Negate(a, r);
    VLT_CHECK_VOL_EQUAL(r, -a);
    Multiply(a, TElt(3), r);
    VLT_CHECK_VOL_EQUAL(r, a * TElt(3));
    MultiplyAccum(a, TElt(-2), r);
    VLT_CHECK_VOL_EQUAL(r, a);
    Divide(a, TElt(2), r);
    VLT_CHECK_VOL_EQUAL(r, a / TElt(2));
    HadamardProduct(a, a, r);
    VLT_CHECK_VOL_EQUAL(r, hprod(a, a));
    Absolute(-a, r);
    VLT_CHECK_VOL_EQUAL(r, a);
    VLT_CHECK_EQUAL(Sum(a), sum(a));
    VLT_CHECK_EQUAL(InnerProduct(a, a), sumsqr(a));
    VLT_CHECK_EQUAL(InnerProduct(a, b), sum(a));

    r = vl_0;
    r(1, 1, 1) = TElt(1e-9);
    r(0, 0, 0) = TElt(0.5);
    Clamp(r);
    VLT_CHECK_EQUAL(r(1, 1, 1), 0);
    VLT_CHECK_EQUAL(r(0, 0, 0), 0.5);

    VLT_CHECK(is_cubic(TVol(3, 3, 3, vl_0)));
    VLT_CHECK(!is_cubic(a));
    VLT_CHECK(same_size(a, b));
    VLT_CHECK(!same_size(a, TVol(2, 4, 3, vl_0)));
}

VLT_TEST(VL_VS(TestRefVol))
{
    TElt data[2][2][3] =
    {
        { { 1, 2, 3 }, { 4, 5, 6 } },
        { { 7, 8, 9 }, { 10, 11, 12 } }
    };

    TRefVol r(data);
    VLT_CHECK(r.Slices() == 2 && r.Rows() == 2 && r.Cols() == 3);
    VLT_CHECK(r.Ref() == &data[0][0][0]);
    VLT_CHECK_EQUAL(r(1, 0, 2), 9);

    r(0, 1, 1) = 50;
    VLT_CHECK(data[0][1][1] == 50);

    // Assignment copies
    TVol v(2, 2, 3, vl_1);
    r = v;
    VLT_CHECK(r.data == &data[0][0][0]);
    VLT_CHECK(data[1][1][2] == 1);
    r = vl_0;
    VLT_CHECK(data[1][0][0] == 0);
    r.MakeBlock(2);
    VLT_CHECK_EQUAL(sum(r), 24);
    r.MakeZero();
    VLT_CHECK_EQUAL(sum(r), 0);
    r += v;
    r *= TElt(3);
    VLT_CHECK_VOL_EQUAL(r, v * TElt(3));
    r -= v;
    r /= TElt(2);
    VLT_CHECK_VOL_EQUAL(r, v);
    r *= v;
    r /= v;
    VLT_CHECK_VOL_EQUAL(r, v);

    // Slice sub-ranges
    TVol big = TestVol234();
    VLT_CHECK(first(big, 1).Slices() == 1);
    VLT_CHECK_EQUAL(first(big, 1)(0, 2, 3), 23);
    VLT_CHECK_EQUAL(last(big, 1)(0, 2, 3), 123);
    VLT_CHECK_EQUAL(sub(big, 1, 1)(0, 0, 0), 100);
    last(big, 1) = vl_0;
    VLT_CHECK_EQUAL(big(1, 2, 3), 0);
    VLT_CHECK_EQUAL(big(0, 2, 3), 23);

    const TElt cdata[1][1][2] = { { { 3, 4 } } };
    TConstRefVol cr(cdata);
    VLT_CHECK_EQUAL(sum(cr), 7);
    VLT_CHECK(TConstRefVol().IsNull());

    TElt buffer[16];
    VLT_CHECK(can_alias(TRefVol(2, 2, 2, buffer), TRefVol(2, 2, 2, buffer + 4)));
    VLT_CHECK(!can_alias(TRefVol(1, 2, 2, buffer), TRefVol(1, 2, 2, buffer + 4)));
}

VLT_TEST(VL_VS(TestSliceVol))
{
    TVol v = TestVol234();
    TSliceVol sv(v);

    // Sub-block
    TSliceVol b = sub(sv, 1, 1, 2, 1, 2, 2);
    VLT_CHECK(b.Slices() == 1 && b.Rows() == 2 && b.Cols() == 2);
    VLT_CHECK_EQUAL(b(0, 0, 0), 112);
    VLT_CHECK_EQUAL(b(0, 1, 1), 123);
    VLT_CHECK_EQUAL(first(sv, 1, 2, 2)(0, 1, 1), 11);
    VLT_CHECK_EQUAL(last(sv, 1, 1, 1)(0, 0, 0), 123);

    // 1D lines through the volume
    VLT_CHECK_VEC_EQUAL(slice(sv, 2, 1), TVec2(21, 121));          // across slices
    VLT_CHECK_VEC_EQUAL(row(sv, 1, 2), TVec4(120, 121, 122, 123)); // along cols
    VLT_CHECK_VEC_EQUAL(col(sv, 0, 3), TVec3(3, 13, 23));          // along rows

    // 2D planes
    TSliceMat sz = slice_z(sv, 1);      // rows x cols at slice 1
    VLT_CHECK(sz.Rows() == 3 && sz.Cols() == 4);
    VLT_CHECK_EQUAL(sz(2, 3), 123);
    TSliceMat sy = slice_y(sv, 1);      // cols x slices at row 1
    VLT_CHECK(sy.Rows() == 4 && sy.Cols() == 2);
    VLT_CHECK_EQUAL(sy(3, 1), 113);
    TSliceMat sx = slice_x(sv, 2);      // rows x slices at col 2
    VLT_CHECK(sx.Rows() == 3 && sx.Cols() == 2);
    VLT_CHECK_EQUAL(sx(1, 1), 112);

    // Writes go through to the volume
    slice(sv, 0, 0) = vl_1;
    VLT_CHECK_EQUAL(v(0, 0, 0), 1);
    VLT_CHECK_EQUAL(v(1, 0, 0), 1);
    slice_z(sv, 0) = vl_0;
    VLT_CHECK_EQUAL(sum(v[0]), 0);
    b = vl_1;
    VLT_CHECK_EQUAL(v(1, 1, 2), 1);
    VLT_CHECK_EQUAL(v(1, 1, 1), 111);

    // Slice volume arithmetic
    TVol w = TestVol234();
    TSliceVol ws(w);
    TSliceVol inner = sub(ws, 0, 1, 1, 2, 2, 2);
    TVol innerCopy(inner);
    VLT_CHECK(innerCopy.Slices() == 2 && innerCopy.Rows() == 2 && innerCopy.Cols() == 2);
    VLT_CHECK_EQUAL(innerCopy(1, 1, 1), 122);
    VLT_CHECK_VOL_EQUAL(inner + inner, innerCopy * TElt(2));
    VLT_CHECK_VOL_EQUAL(inner * TElt(2), innerCopy * TElt(2));
    VLT_CHECK_VOL_EQUAL(-inner, -innerCopy);
    VLT_CHECK_VOL_EQUAL(abs(inner), innerCopy);
    VLT_CHECK_EQUAL(sum(inner), sum(innerCopy));
    VLT_CHECK_EQUAL(sumsqr(inner), sumsqr(innerCopy));

    inner *= TElt(2);
    VLT_CHECK_EQUAL(w(1, 2, 2), 244);
    VLT_CHECK_EQUAL(w(1, 0, 0), 100);  // outside the block
    inner /= TElt(2);
    inner += inner;
    VLT_CHECK_EQUAL(w(0, 1, 1), 22);
}

VLT_TEST(VL_VS(TestSliceVolRepeat))
{
    TElt two = 2;
    TConstSliceVol r = repeat(two, 2, 3, 4);
    VLT_CHECK(r.Slices() == 2 && r.Rows() == 3 && r.Cols() == 4);
    VLT_CHECK_VOL_EQUAL(TVol(r), TVol(2, 3, 4, vl_1) * TElt(2));

    TVec line({ 1, 2, 3, 4 });
    TConstSliceVol rl = repeat(TSliceVec(line), 2, 3);
    VLT_CHECK(rl.Slices() == 2 && rl.Rows() == 3 && rl.Cols() == 4);
    VLT_CHECK_EQUAL(rl(1, 2, 3), 4);
    VLT_CHECK_EQUAL(rl(0, 1, 0), 1);

    TMat plane(2, 2, 1.0, 2.0, 3.0, 4.0);
    TConstSliceVol rp = repeat(TSliceMat(plane), 3);
    VLT_CHECK(rp.Slices() == 3);
    VLT_CHECK_EQUAL(rp(2, 1, 0), 3);

    // Adding a plane to every slice
    TVol v(3, 2, 2, vl_0);
    TSliceVol vs(v);
    vs += repeat(TSliceMat(plane));
    VLT_CHECK_MAT_EQUAL(v[2], TMat2(1, 2, 3, 4));
}
