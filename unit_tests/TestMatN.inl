/*
    File:       TestMatN.inl

    Function:   Tests for the generic run-time sized matrix types: Mat,
                ConstMat, RefMat, ConstRefMat, SliceMat, ConstSliceMat.

    Copyright:  Andrew Willmott
*/

namespace
{
    // Naive reference product for generic matrices
    TMat RefMatMulN(TConstRefMat a, TConstRefMat b)
    {
        TMat result(a.Rows(), b.Cols(), vl_0);

        for (int i = 0; i < a.Rows(); i++)
            for (int j = 0; j < b.Cols(); j++)
                for (int k = 0; k < a.Cols(); k++)
                    result(i, j) += a(i, k) * b(k, j);

        return result;
    }

    TMat TestMat23()
    {
        return TMat(2, 3,
                    1.0, 2.0, 3.0,
                    4.0, 5.0, 6.0);
    }

    TMat TestMat33()
    {
        return TMat(3, 3,
                    2.0, 0.0, 1.0,
                    1.0, 3.0, 2.0,
                    1.0, 1.0, 2.0);
    }

    TElt Twice(TElt x)
    {
        return 2 * x;
    }

    TElt Square(TElt x)
    {
        return x * x;
    }

    TElt Plus(TElt a, TElt b)
    {
        return a + b;
    }
}

VLT_TEST(VL_VS(TestMatConstruct))
{
    TMat null;
    VLT_CHECK(null.IsNull());
    VLT_CHECK(null.Rows() == 0 && null.Cols() == 0);

    TMat m = TestMat23();
    VLT_CHECK(m.Rows() == 2 && m.Cols() == 3 && m.Elts() == 6);
    VLT_CHECK(m(0, 0) == 1 && m(0, 2) == 3 && m(1, 0) == 4 && m(1, 2) == 6);
    VLT_CHECK(m[1][1] == 5);
    VLT_CHECK_VEC_EQUAL(m[0], TVec3(1, 2, 3));

    // Row-major storage
    VLT_CHECK(m.Ref()[3] == 4);
    VLT_CHECK_VEC_EQUAL(m.AsVec(), TVec({ 1, 2, 3, 4, 5, 6 }));

    TMat mi(2, 2, 1, 2, 3, 4);     // int varargs
    VLT_CHECK_MAT_EQUAL(mi, TMat2(1, 2, 3, 4));

    TMat il({ TVec({ 1, 2, 3 }), TVec({ 4, 5, 6 }) });
    VLT_CHECK_MAT_EQUAL(il, m);

    VLT_CHECK_MAT_EQUAL(TMat(3, 3, vl_I), TMat3(vl_I));
    VLT_CHECK_MAT_EQUAL(TMat(2, 2, vl_minus_I), TMat2(vl_minus_I));
    VLT_CHECK_MAT_EQUAL(TMat(2, 3, vl_I), TMat(2, 3, 1.0, 0.0, 0.0, 0.0, 1.0, 0.0));   // non-square identity
    VLT_CHECK_MAT_EQUAL(TMat(2, 3, vl_1), TMat(2, 3, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0));
    VLT_CHECK_MAT_EQUAL(TMat(TVec({ 1, 2, 3 })), TMat3(TVec3(1, 2, 3)));

    // From fixed-size matrices
    TMat m3(TMat3(1, 2, 3, 4, 5, 6, 7, 8, 9));
    VLT_CHECK(m3.Rows() == 3 && m3.Cols() == 3);
    VLT_CHECK_MAT_EQUAL(m3, TMat3(1, 2, 3, 4, 5, 6, 7, 8, 9));
    VLT_CHECK_MAT_EQUAL(TMat(TMat4(vl_I)), TMat4(vl_I));

    // Deep copy
    TMat c(m);
    VLT_CHECK(c.data != m.data);
    VLT_CHECK_MAT_EQUAL(c, m);
    c(0, 0) = 100;
    VLT_CHECK(m(0, 0) == 1);

    // From refs and slices
    TElt data[2][2] = { { 1, 2 }, { 3, 4 } };
    VLT_CHECK_MAT_EQUAL(TMat(TConstRefMat(data)), TMat2(1, 2, 3, 4));
    VLT_CHECK_MAT_EQUAL(TMat(transpose(TSliceMat(TRefMat(data)))), TMat2(1, 3, 2, 4));
}

VLT_TEST(VL_VS(TestMatMoveSize))
{
    TMat a = TestMat23();
    TElt* p = a.data;

    TMat b(static_cast<TMat&&>(a));
    VLT_CHECK(b.data == p);
    VLT_CHECK_MAT_EQUAL(b, TestMat23());
    VLT_CHECK(a.data == 0);

    TMat c(1, 1, vl_0);
    c = static_cast<TMat&&>(b);
    VLT_CHECK(c.data == p);
    VLT_CHECK(c.Rows() == 2 && c.Cols() == 3);

    // As for Vec, a moved-from matrix should be null, and reusable
    VLT_CHECK(a.IsNull());
    VLT_CHECK(b.IsNull());
    VLT_CHECK(a.Rows() == 0 && a.Cols() == 0);
    a.SetSize(2, 3);
    VLT_CHECK(a.data != 0);
    a = c;
    VLT_CHECK_MAT_EQUAL(a, TestMat23());

    TMat d;
    d.SetSize(4, 5);
    VLT_CHECK(d.Rows() == 4 && d.Cols() == 5);
    d.SetSize(2, 2);
    VLT_CHECK(d.Rows() == 2 && d.Cols() == 2);
    d.SetSize(c);
    VLT_CHECK(d.Rows() == 2 && d.Cols() == 3);
    d.MakeNull();
    VLT_CHECK(d.IsNull());
    VLT_CHECK(d.data == 0);

    // Assignment resizes
    TMat e;
    e = c;
    VLT_CHECK_MAT_EQUAL(e, c);
    TMat f(5, 5, vl_0);
    f = c;
    VLT_CHECK(f.Rows() == 2 && f.Cols() == 3);
    VLT_CHECK_MAT_EQUAL(f, c);
    TMat& fAlias = f;
    f = fAlias;
    VLT_CHECK_MAT_EQUAL(f, c);
}

VLT_TEST(VL_VS(TestMatAssign))
{
    TMat m(3, 3);

    m = vl_I;
    VLT_CHECK_MAT_EQUAL(m, TMat3(vl_I));
    m = vl_1;
    VLT_CHECK_MAT_EQUAL(m, TMat3(vl_1));
    m = vl_0;
    VLT_CHECK_MAT_EQUAL(m, TMat3(vl_0));
    m.MakeDiag(TVec({ 1, 2, 3 }));
    VLT_CHECK_MAT_EQUAL(m, TMat3(TVec3(1, 2, 3)));
    m.MakeDiag(4);
    VLT_CHECK_MAT_EQUAL(m, TMat3(vl_I) * TElt(4));
    m.MakeBlock(5);
    VLT_CHECK_MAT_EQUAL(m, TMat3(vl_1) * TElt(5));
    m.MakeIdentity();
    VLT_CHECK_MAT_EQUAL(m, TMat3(vl_I));
    m.MakeZero();
    VLT_CHECK_MAT_EQUAL(m, TMat3(vl_0));

    m = TMat3(1, 2, 3, 4, 5, 6, 7, 8, 9);
    VLT_CHECK_MAT_EQUAL(m, TMat3(1, 2, 3, 4, 5, 6, 7, 8, 9));

    TMat3 m3;
    m3 = m;
    VLT_CHECK_MAT_EQUAL(m3, m);
    TMat2 m2(TMat(2, 2, vl_I));
    VLT_CHECK_MAT_EQUAL(m2, TMat2(vl_I));

    // Row access is writable
    m[1] = TVec3(0, 0, 0);
    VLT_CHECK_VEC_EQUAL(m[1], TVec3(vl_0));
    m(2, 2) = 42;
    VLT_CHECK(m.data[8] == 42);
}

VLT_TEST(VL_VS(TestMatArithmetic))
{
    TMat a = TestMat23();
    TMat b(2, 3, 6.0, 5.0, 4.0, 3.0, 2.0, 1.0);

    VLT_CHECK_MAT_EQUAL(a + b, TMat(2, 3, vl_1) * TElt(7));
    VLT_CHECK_MAT_EQUAL(a - b, TMat(2, 3, -5.0, -3.0, -1.0, 1.0, 3.0, 5.0));
    VLT_CHECK_MAT_EQUAL(-a, a * TElt(-1));
    VLT_CHECK_MAT_EQUAL(TElt(2) * a, a + a);
    VLT_CHECK_MAT_EQUAL(a / TElt(2), a * TElt(0.5));
    VLT_CHECK_MAT_EQUAL(+a, a);

    // '/' between matrices is element-wise; '*' is the matrix product
    VLT_CHECK_MAT_NEAR(a / b, TMat(2, 3, 1.0 / 6, 0.4, 0.75, 4.0 / 3, 2.5, 6.0), TEST_EPS);

    TMat bt = trans(b);
    TMat ab = a * bt;
    VLT_CHECK(ab.Rows() == 2 && ab.Cols() == 2);
    VLT_CHECK_MAT_EQUAL(ab, RefMatMulN(a, bt));
    VLT_CHECK_MAT_EQUAL(ab, TMat2(28, 10, 73, 28));
    TMat ba = bt * a;
    VLT_CHECK(ba.Rows() == 3 && ba.Cols() == 3);
    VLT_CHECK_MAT_EQUAL(ba, RefMatMulN(bt, a));

    TMat sq = TestMat33();
    VLT_CHECK_MAT_EQUAL(sq * TMat(3, 3, vl_I), sq);
    VLT_CHECK_MAT_EQUAL(sq * sq, TMat3(TestMat33()) * TMat3(TestMat33()));

    TMat c(a);
    c += b;
    VLT_CHECK_MAT_EQUAL(c, a + b);
    c -= b;
    VLT_CHECK_MAT_EQUAL(c, a);
    c /= b;
    VLT_CHECK_MAT_NEAR(c, a / b, TEST_EPS);
    c = a;
    c *= TElt(3);
    VLT_CHECK_MAT_EQUAL(c, a * TElt(3));
    c /= TElt(3);
    VLT_CHECK_MAT_NEAR(c, a, TEST_EPS);

    // *= with a matrix is right-multiplication, and must handle aliasing
    TMat d(sq);
    d *= TestMat33();
    VLT_CHECK_MAT_EQUAL(d, sq * sq);
    d = sq;
    d *= d;
    VLT_CHECK_MAT_EQUAL(d, sq * sq);

    // Matrix-vector
    TVec v3({ 1, -1, 2 });
    TVec v2({ 2, 1 });
    VLT_CHECK_VEC_EQUAL(a * v3, TVec2(5, 11));
    VLT_CHECK_VEC_EQUAL(v2 * a, TVec3(6, 9, 12));
    VLT_CHECK_VEC_EQUAL(v2 * a, trans(a) * v2);

    TVec w(v3);
    w *= sq;
    VLT_CHECK_VEC_EQUAL(w, v3 * sq);
    VLT_CHECK_VEC_EQUAL(sq * v3, TMat3(TestMat33()) * TVec3(1, -1, 2));
}

VLT_TEST(VL_VS(TestMatFunctions))
{
    TMat a = TestMat23();
    TMat sq = TestMat33();

    TMat at = trans(a);
    VLT_CHECK(at.Rows() == 3 && at.Cols() == 2);
    VLT_CHECK_MAT_EQUAL(at, TMat(3, 2, 1.0, 4.0, 2.0, 5.0, 3.0, 6.0));
    VLT_CHECK_MAT_EQUAL(trans(at), a);

    VLT_CHECK_EQUAL(trace(sq), 7);
    VLT_CHECK_EQUAL(sum(a), 21);
    VLT_CHECK_EQUAL(sumsqr(a), 91);
    VLT_CHECK_NEAR(frob(a), std::sqrt(TElt(91)), TEST_EPS);

    VLT_CHECK_MAT_EQUAL(abs(-a), a);
    VLT_CHECK_MAT_EQUAL(clamped(TMat(1, 3, 1e-9, -2.0, -1e-9)), TMat(1, 3, 0.0, -2.0, 0.0));
    VLT_CHECK_MAT_EQUAL(hprod(a, a), TMat(2, 3, 1.0, 4.0, 9.0, 16.0, 25.0, 36.0));

    TMat op = oprod(TVec({ 1, 2 }), TVec({ 3, 4, 5 }));
    VLT_CHECK(op.Rows() == 2 && op.Cols() == 3);
    VLT_CHECK_MAT_EQUAL(op, TMat(2, 3, 3.0, 4.0, 5.0, 6.0, 8.0, 10.0));

    VLT_CHECK_MAT_EQUAL(transformed(a, Twice), a * TElt(2));
    TMat t(a);
    transform(t, Square);
    VLT_CHECK_MAT_EQUAL(t, hprod(a, a));
    VLT_CHECK_EQUAL(reduced(a, Plus), 21);
    VLT_CHECK_EQUAL(reduced(a, Plus, Square), 91);

    VLT_CHECK_MAT_NEAR(sqrt(hprod(a, a)), a, TEST_EPS);
    VLT_CHECK_MAT_EQUAL(floor(a / TElt(2)), TMat(2, 3, 0.0, 1.0, 1.0, 2.0, 2.0, 3.0));
    VLT_CHECK_EQUAL(vl_max(a), 6);
    VLT_CHECK_EQUAL(vl_min(a), 1);

    VLT_CHECK(is_square(sq));
    VLT_CHECK(!is_square(a));
    VLT_CHECK(same_size(a, a * TElt(2)));
    VLT_CHECK(!same_size(a, at));
}

VLT_TEST(VL_VS(TestMatInverse))
{
    TConstMat sq = TestMat33();

    TMat si = inv(sq);
    VLT_CHECK_MAT_NEAR(sq * si, TMat(3, 3, vl_I), TEST_EPS);
    VLT_CHECK_MAT_NEAR(si, inv(TMat3(TestMat33())), TEST_EPS);

    TMat result;
    TElt determinant = 0;
    VLT_CHECK(Invert(sq, result, &determinant));
    VLT_CHECK_NEAR(determinant, 6, TEST_EPS * 10);
    VLT_CHECK_MAT_NEAR(result, si, TEST_EPS);

    // Larger, needing pivoting (zero leading element)
    TConstMat m(5, 5,
           0.0, 2.0, 1.0, 0.0, 3.0,
           1.0, 1.0, 0.0, 2.0, 0.0,
           4.0, 0.0, 1.0, 1.0, 1.0,
           0.0, 3.0, 2.0, 1.0, 0.0,
           2.0, 1.0, 0.0, 0.0, 5.0);
    TMat mi = inv(m);
    VLT_CHECK_MAT_NEAR(m * mi, TMat(5, 5, vl_I), TEST_EPS_LOOSE);
    VLT_CHECK_MAT_NEAR(mi * m, TMat(5, 5, vl_I), TEST_EPS_LOOSE);

    // Into a pre-sized ref, and the destructive variant
    TMat r(5, 5);
    VLT_CHECK(Invert(m, r));
    VLT_CHECK_MAT_NEAR(r, mi, TEST_EPS_LOOSE);

    TMat scratch(m);
    TMat r2(5, 5);
    VLT_CHECK(Invert(scratch, r2));
    VLT_CHECK_MAT_NEAR(r2, mi, TEST_EPS_LOOSE);

    // Singular matrices are reported
    TConstMat singular(3, 3, 1.0, 2.0, 3.0, 2.0, 4.0, 6.0, 1.0, 0.0, 1.0);
    TMat sr;
    VLT_CHECK(!Invert(singular, sr, 0, TElt(1e-6)));
}

VLT_TEST(VL_VS(TestMatLowLevel))
{
    TMat a = TestMat23();
    TMat b(2, 3, 6.0, 5.0, 4.0, 3.0, 2.0, 1.0);
    TMat r(2, 3);

    Add(a, b, r);
    VLT_CHECK_MAT_EQUAL(r, a + b);
    Subtract(a, b, r);
    VLT_CHECK_MAT_EQUAL(r, a - b);
    Divide(a, b, r);
    VLT_CHECK_MAT_NEAR(r, a / b, TEST_EPS);
    Negate(a, r);
    VLT_CHECK_MAT_EQUAL(r, -a);
    Multiply(a, TElt(2), r);
    VLT_CHECK_MAT_EQUAL(r, a * TElt(2));
    MultiplyAccum(b, TElt(1), r);
    VLT_CHECK_MAT_EQUAL(r, a * TElt(2) + b);
    Divide(a, TElt(4), r);
    VLT_CHECK_MAT_EQUAL(r, a * TElt(0.25));
    HadamardProduct(a, b, r);
    VLT_CHECK_MAT_EQUAL(r, hprod(a, b));
    Absolute(-a, r);
    VLT_CHECK_MAT_EQUAL(r, a);

    VLT_CHECK_EQUAL(Sum(a), 21);
    VLT_CHECK_EQUAL(InnerProduct(a, b), 6 + 10 + 12 + 12 + 10 + 6);

    TMat p(2, 2);
    Multiply(a, trans(b), p);
    VLT_CHECK_MAT_EQUAL(p, a * trans(b));

    TMat t(3, 2);
    Transpose(a, t);
    VLT_CHECK_MAT_EQUAL(t, trans(a));

    TVec mv(2);
    Multiply(a, TVec({ 1, 0, -1 }), mv);
    VLT_CHECK_VEC_EQUAL(mv, TVec2(-2, -2));
    TVec vm(3);
    Multiply(TVec({ 1, 1 }), a, vm);
    VLT_CHECK_VEC_EQUAL(vm, TVec3(5, 7, 9));

    TMat o(2, 3);
    OuterProduct(TVec({ 1, 2 }), TVec({ 1, 0, -1 }), o);
    VLT_CHECK_MAT_EQUAL(o, TMat(2, 3, 1.0, 0.0, -1.0, 2.0, 0.0, -2.0));

    r = TMat(2, 3, 1e-9, 1.0, -1e-9, 0.0, -1.0, 1e-3);
    Clamp(r, TElt(1e-2));
    VLT_CHECK_MAT_EQUAL(r, TMat(2, 3, 0.0, 1.0, 0.0, 0.0, -1.0, 0.0));

    VLT_CHECK(Compare(a, a) == 0);
    VLT_CHECK(Compare(a, b) == -1);
    VLT_CHECK(Compare(b, a) == 1);

    VLT_CHECK(a == TestMat23());
    VLT_CHECK(a != b);
    VLT_CHECK(a < a + TMat(2, 3, vl_1));
    VLT_CHECK(!(a < b));
    VLT_CHECK(a + TMat(2, 3, vl_1) > a);
    VLT_CHECK(a <= a && a >= a);
}

VLT_TEST(VL_VS(TestRefMat))
{
    TElt data[2][3] = { { 1, 2, 3 }, { 4, 5, 6 } };
    TRefMat r(data);

    VLT_CHECK(r.Rows() == 2 && r.Cols() == 3 && r.Elts() == 6);
    VLT_CHECK(r.Ref() == &data[0][0]);
    VLT_CHECK(!r.IsNull());
    VLT_CHECK(TRefMat().IsNull());
    VLT_CHECK_MAT_EQUAL(r, TestMat23());

    r(1, 2) = 60;
    VLT_CHECK(data[1][2] == 60);
    r[0] = TVec3(7, 8, 9);
    VLT_CHECK(data[0][1] == 8);
    r.AsVec()[5] = 6;
    VLT_CHECK(data[1][2] == 6);

    // Assignment copies, doesn't rebind
    TMat m = TestMat23();
    r = m;
    VLT_CHECK(r.data == &data[0][0]);
    VLT_CHECK_MAT_EQUAL(r, m);

    r = vl_1;
    VLT_CHECK(data[1][1] == 1);
    r = vl_I;
    VLT_CHECK_MAT_EQUAL(r, TMat(2, 3, vl_I));
    r += m;
    r -= TMat(2, 3, vl_I);
    VLT_CHECK_MAT_EQUAL(r, m);
    r *= TElt(2);
    r /= TElt(2);
    VLT_CHECK_MAT_EQUAL(r, m);

    // Row sub-ranges reference the original
    TMat big(4, 2, 1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0);
    VLT_CHECK_MAT_EQUAL(first(big, 1), TMat(1, 2, 1.0, 2.0));
    VLT_CHECK_MAT_EQUAL(last(big, 2), TMat(2, 2, 5.0, 6.0, 7.0, 8.0));
    VLT_CHECK_MAT_EQUAL(sub(big, 1, 2), TMat(2, 2, 3.0, 4.0, 5.0, 6.0));
    sub(big, 1, 2) = vl_0;
    VLT_CHECK_MAT_EQUAL(big, TMat(4, 2, 1.0, 2.0, 0.0, 0.0, 0.0, 0.0, 7.0, 8.0));

    // Mat234 interop
    TMat3 m3(vl_I);
    TRefMat r3(m3);
    r3(0, 1) = 5;
    VLT_CHECK(m3.x.y == 5);
    r3 = TMat3(vl_1);
    VLT_CHECK_MAT_EQUAL(m3, TMat3(vl_1));

    TMat2 m2(1, 2, 3, 4);
    TConstRefMat cr(m2);
    VLT_CHECK(cr.Rows() == 2);
    const TElt cdata[2][2] = { { 1, 2 }, { 3, 4 } };
    TConstRefMat cr2(cdata);
    VLT_CHECK(cr2 == TConstRefMat(TMat2(1, 2, 3, 4)));
    VLT_CHECK_EQUAL(trace(cr2), 5);
    TConstRefMat cr3;
    VLT_CHECK(cr3.IsNull());
    cr3.ReferTo(cr2);
    VLT_CHECK(cr3.data == &cdata[0][0]);

    TElt overlap[12];
    VLT_CHECK(can_alias(TRefMat(2, 3, overlap), TRefMat(2, 3, overlap + 3)));
    VLT_CHECK(!can_alias(TRefMat(2, 3, overlap), TRefMat(2, 3, overlap + 6)));
}

VLT_TEST(VL_VS(TestSliceMat))
{
    TMat m(4, 4, 0.0, 1.0, 2.0, 3.0,
                 4.0, 5.0, 6.0, 7.0,
                 8.0, 9.0, 10.0, 11.0,
                 12.0, 13.0, 14.0, 15.0);

    TSliceMat s = sub(TSliceMat(m), 1, 1, 2, 3);
    VLT_CHECK(s.Rows() == 2 && s.Cols() == 3 && s.Elts() == 6);
    VLT_CHECK_MAT_EQUAL(s, TMat(2, 3, 5.0, 6.0, 7.0, 9.0, 10.0, 11.0));
    VLT_CHECK_VEC_EQUAL(s[1], TVec3(9, 10, 11));
    VLT_CHECK(s(0, 2) == 7);

    VLT_CHECK_MAT_EQUAL(first(TSliceMat(m), 2, 2), TMat2(0, 1, 4, 5));
    VLT_CHECK_MAT_EQUAL(last(TSliceMat(m), 2, 2), TMat2(10, 11, 14, 15));

    VLT_CHECK_VEC_EQUAL(row(m, 2), TVec4(8, 9, 10, 11));
    VLT_CHECK_VEC_EQUAL(col(m, 1), TVec4(1, 5, 9, 13));
    VLT_CHECK_VEC_EQUAL(diag(m), TVec4(0, 5, 10, 15));
    VLT_CHECK_VEC_EQUAL(diag(m, 1), TVec3(1, 6, 11));
    VLT_CHECK_VEC_EQUAL(diag(m, -2), TVec2(8, 13));
    VLT_CHECK_VEC_EQUAL(diag(m, 3), TVec({ TElt(3) }));

    TMat wide(2, 4, vl_0);
    VLT_CHECK(diag(wide).Elts() == 2);
    VLT_CHECK(diag(wide, 1).Elts() == 2);
    VLT_CHECK(diag(wide, 3).Elts() == 1);
    VLT_CHECK(diag(wide, -1).Elts() == 1);

    // Zero-copy views
    VLT_CHECK_MAT_EQUAL(transpose(m), trans(m));
    VLT_CHECK_MAT_EQUAL(transpose(transpose(m)), m);
    VLT_CHECK_VEC_EQUAL(rev_rows(m)[0], TVec4(3, 2, 1, 0));
    VLT_CHECK_VEC_EQUAL(rev_cols(m)[0], TVec4(12, 13, 14, 15));
    VLT_CHECK_MAT_EQUAL(rev_rows(rev_cols(m)), transpose(transpose(rev_cols(rev_rows(m)))));

    // Writes through views modify the original
    diag(m) *= TElt(2);
    VLT_CHECK(m(1, 1) == 10 && m(3, 3) == 30 && m(0, 1) == 1);
    col(m, 0) = vl_0;
    VLT_CHECK(m(2, 0) == 0);
    row(m, 3) = TVec4(1, 2, 3, 4);
    VLT_CHECK_VEC_EQUAL(m[3], TVec4(1, 2, 3, 4));
    transpose(m)(0, 3) = 99;
    VLT_CHECK(m(3, 0) == 99);
    sub(TSliceMat(m), 0, 2, 2, 2) = vl_I;
    VLT_CHECK_MAT_EQUAL(sub(TSliceMat(m), 0, 2, 2, 2), TMat2(vl_I));
    rev_rows(m)[0] = TVec4(4, 3, 2, 1);
    VLT_CHECK_VEC_EQUAL(m[0], TVec4(1, 2, 3, 4));

    // Slice assignment, init, and arithmetic
    TMat n(3, 3, vl_0);
    TSliceMat ns = sub(TSliceMat(n), 1, 1, 2, 2);
    ns = TMat2(1, 2, 3, 4);
    VLT_CHECK_MAT_EQUAL(n, TMat3(0, 0, 0, 0, 1, 2, 0, 3, 4));
    ns += TMat2(vl_1);
    VLT_CHECK_MAT_EQUAL(ns, TMat2(2, 3, 4, 5));
    ns -= TMat2(vl_1);
    // As with RefMat, *= by a matrix is a matrix product, /= is element-wise
    ns *= TMat2(0, 1, 1, 0);
    VLT_CHECK_MAT_EQUAL(ns, TMat2(2, 1, 4, 3));
    ns *= TMat2(0, 1, 1, 0);
    ns /= TMat2(1, 2, 3, 4);
    VLT_CHECK_MAT_EQUAL(ns, TMat2(vl_1));
    ns = TMat2(1, 2, 3, 4);
    ns *= TElt(3);
    ns /= TElt(3);
    VLT_CHECK_MAT_EQUAL(ns, TMat2(1, 2, 3, 4));
    ns.MakeIdentity();
    VLT_CHECK_MAT_EQUAL(ns, TMat2(vl_I));
    ns.MakeDiag(5);
    VLT_CHECK_MAT_EQUAL(ns, TMat2(5, 0, 0, 5));
    ns.MakeBlock(2);
    VLT_CHECK_MAT_EQUAL(ns, TMat2(2, 2, 2, 2));
    ns = vl_I;
    VLT_CHECK_MAT_EQUAL(ns, TMat2(vl_I));
    ns.MakeZero();
    VLT_CHECK_MAT_EQUAL(n, TMat3(vl_0));

    // Functions on slices
    TMat q = TestMat33();
    TSliceMat qs(q);
    VLT_CHECK_EQUAL(trace(qs), 7);
    VLT_CHECK_EQUAL(sum(transpose(q)), sum(q));
    VLT_CHECK_EQUAL(sumsqr(transpose(q)), sumsqr(q));
    VLT_CHECK_NEAR(frob(transpose(q)), frob(q), TEST_EPS);
    VLT_CHECK_MAT_EQUAL(transpose(q) + transpose(q), trans(q) * TElt(2));
    VLT_CHECK_MAT_EQUAL(transpose(q) * transpose(q), trans(q * q));
    VLT_CHECK_MAT_NEAR(inv(transpose(q)), trans(inv(q)), TEST_EPS);
    VLT_CHECK_VEC_EQUAL(transpose(q) * TVec({ 1, 2, 3 }), trans(q) * TVec({ 1, 2, 3 }));
    VLT_CHECK_VEC_EQUAL(TVec({ 1, 2, 3 }) * transpose(q), TVec({ 1, 2, 3 }) * trans(q));
    VLT_CHECK_MAT_EQUAL(abs(-transpose(q)), trans(q));
    VLT_CHECK_MAT_EQUAL(hprod(transpose(q), transpose(q)), trans(hprod(q, q)));
    VLT_CHECK(is_square(transpose(TestMat23())) == false);
    VLT_CHECK(Compare(transpose(q), TSliceMat(q)) != 0);
}

VLT_TEST(VL_VS(TestSliceMatRepeat))
{
    TElt one = 1;
    TConstSliceMat ones = repeat(one, 2, 3);
    VLT_CHECK(ones.Rows() == 2 && ones.Cols() == 3);
    VLT_CHECK_MAT_EQUAL(ones, TMat(2, 3, vl_1));

    TVec v({ 1, 2, 3 });
    TConstSliceMat rows = repeat(TSliceVec(v), 2);
    VLT_CHECK_MAT_EQUAL(rows, TMat(2, 3, 1.0, 2.0, 3.0, 1.0, 2.0, 3.0));

    // Adding a row vector to every row of a matrix
    TMat m = TestMat23();
    TSliceMat ms(m);
    ms += repeat(TSliceVec(v));
    VLT_CHECK_MAT_EQUAL(m, TMat(2, 3, 2.0, 4.0, 6.0, 5.0, 7.0, 9.0));
    VLT_CHECK(compatible(ms, repeat(TSliceVec(v))));
    VLT_CHECK(repeat_rows(ms, repeat(TSliceVec(v))) == 2);
}

VLT_TEST(VL_VS(TestSliceMatLowLevel))
{
    TMat a = TestMat33();
    TMat b(3, 3, vl_1);
    TMat r(3, 3, vl_0);

    TConstSliceMat at = transpose(a);
    TSliceMat bs(b);
    TSliceMat rs(r);

    Add(at, bs, rs);
    VLT_CHECK_MAT_EQUAL(r, trans(a) + b);
    Subtract(at, bs, rs);
    VLT_CHECK_MAT_EQUAL(r, trans(a) - b);
    Multiply(at, bs, rs);
    VLT_CHECK_MAT_EQUAL(r, trans(a) * b);
    Negate(at, rs);
    VLT_CHECK_MAT_EQUAL(r, -trans(a));
    Multiply(at, TElt(2), rs);
    VLT_CHECK_MAT_EQUAL(r, trans(a) * TElt(2));
    MultiplyAccum(at, TElt(-1), rs);
    VLT_CHECK_MAT_EQUAL(r, trans(a));
    Divide(at, TElt(2), rs);
    VLT_CHECK_MAT_EQUAL(r, trans(a) * TElt(0.5));

    TVec e0(3, vl_x);
    TVec mv(3);
    TSliceVec e0s(e0);
    TSliceVec mvs(mv);
    Multiply(at, e0s, mvs);
    VLT_CHECK_VEC_EQUAL(mv, col(trans(a), 0));

    transform(rs, Twice);
    VLT_CHECK_MAT_EQUAL(r, trans(a));
    VLT_CHECK_EQUAL(reduced(at, Plus), sum(a));
    VLT_CHECK_EQUAL(reduced(at, Plus, Square), sumsqr(a));
    VLT_CHECK_MAT_EQUAL(transformed(at, Twice), trans(a) * TElt(2));
    VLT_CHECK_MAT_EQUAL(clamped(at, TElt(1.5)), TMat(3, 3, 2.0, 0.0, 0.0, 0.0, 3.0, 0.0, 0.0, 2.0, 2.0));

    rs = TMat(3, 3, 1e-9, 1.0, 0.0, 0.0, -1e-9, 0.0, 0.0, 0.0, 1.0);
    Clamp(rs);
    VLT_CHECK_MAT_EQUAL(r, TMat(3, 3, 0.0, 1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 1.0));
}

VLT_TEST(VL_VS(TestConstMat))
{
    TConstMat a(2, 2, 1.0, 2.0, 3.0, 4.0);
    VLT_CHECK(a.Rows() == 2 && a.Cols() == 2);
    VLT_CHECK_MAT_EQUAL(a, TMat2(1, 2, 3, 4));
    VLT_CHECK(a[1][0] == 3);
    VLT_CHECK(a(0, 1) == 2);

    TConstMat i(3, 3, vl_I);
    VLT_CHECK_MAT_EQUAL(i, TMat3(vl_I));
    TConstMat d(TVec({ 1, 2 }));
    VLT_CHECK_MAT_EQUAL(d, TMat2(1, 0, 0, 2));
    TConstMat c(a);
    VLT_CHECK(c.data != a.data);
    VLT_CHECK_MAT_EQUAL(a * c, TMat2(1, 2, 3, 4) * TMat2(1, 2, 3, 4));
}
