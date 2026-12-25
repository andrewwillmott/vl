/*
    File:       MatSlice.cpp

    Function:   Implements MatSlice.hpp

    Copyright:  Andrew Willmott
*/


#include "VL/MatSlice.hpp"

#include "VL/Mat.hpp"


// --- SliceMat Assignment Operators ------------------------------------------

const TSliceMat& TSliceMat::operator = (const TSliceMat& m) const
{
    VL_ASSERT_MSG(rows == m.rows || m.rows == VL_REPEAT, "(SliceMat::=) Matrix rows don't match");

    for (int i = 0; i < rows; i++)
        (*this)[i] = m[i];

    return *this;
}

const TSliceMat& TSliceMat::operator = (TConstSliceMat m) const
{
    VL_ASSERT_MSG(rows == m.rows || m.rows == VL_REPEAT, "(SliceMat::=) Matrix rows don't match");

    for (int i = 0; i < rows; i++)
        (*this)[i] = m[i];

    return *this;
}

const TSliceMat& TSliceMat::operator = (TRefMat m) const
{
    return operator=(TConstSliceMat(TConstRefMat(m)));
}

const TSliceMat& TSliceMat::operator = (TConstRefMat m) const
{
    return operator=(TConstSliceMat(m));
}

#ifdef VL_MAT2_H
const TSliceMat& TSliceMat::operator = (const TMat2& m) const
{
    return *this = gen(m);
}

const TSliceMat& TSliceMat::operator = (const TMat3& m) const
{
    return *this = gen(m);
}

const TSliceMat& TSliceMat::operator = (const TMat4& m) const
{
    return *this = gen(m);
}
#endif

// --- SliceMat In-Place Operators --------------------------------------------

const TSliceMat& TSliceMat::operator += (TConstSliceMat m) const
{
    if (m.rows == VL_REPEAT) m.rows = rows;
    if (m.cols == VL_REPEAT) m.cols = cols;

    Add(*this, m, *this);
    return *this;
}

const TSliceMat& TSliceMat::operator -= (TConstSliceMat m) const
{
    if (m.rows == VL_REPEAT) m.rows = rows;
    if (m.cols == VL_REPEAT) m.cols = cols;

    Subtract(*this, m, *this);
    return *this;
}

const TSliceMat& TSliceMat::operator *= (TConstSliceMat m) const
{
    if (m.rows == VL_REPEAT) m.rows = cols;
    if (m.cols == VL_REPEAT) m.cols = cols;

    VL_ASSERT_MSG(cols == m.rows && cols == m.cols, "(SliceMat::*=) m must be cols x cols");

    if (can_alias(*this, m))
    {
        // m overlaps us: every output depends on every input, so we need a full copy.
        TMat matTemp(rows, cols);
        Multiply(*this, m, matTemp);
        *this = matTemp;
        return *this;
    }

    TVec rowTemp(cols);  // non-aliased: row i of the result depends only on row i of *this

    for (int i = 0; i < rows; i++)
    {
        Multiply((*this)[i], m, rowTemp);
        (*this)[i] = rowTemp;
    }

    return *this;
}

const TSliceMat& TSliceMat::operator /= (TConstSliceMat m) const
{
    if (m.rows == VL_REPEAT) m.rows = rows;
    if (m.cols == VL_REPEAT) m.cols = cols;

    Divide(*this, m, *this);
    return *this;
}

const TSliceMat& TSliceMat::operator *= (TElt s) const
{
    Multiply(*this, s, *this);
    return *this;
}

const TSliceMat& TSliceMat::operator /= (TElt s) const
{
    Divide(*this, s, *this);
    return *this;
}

// --- SliceMat Matrix initialisers -------------------------------------------

void TSliceMat::MakeZero() const
{
    for (int i = 0; i < rows; i++)
        (*this)[i].MakeBlock(vl_0);
}

void TSliceMat::MakeIdentity() const
{
    for (int i = 0; i < rows; i++)
        (*this)[i].MakeUnit(i);
}

void TSliceMat::MakeDiag(TConstSliceVec d) const
{
    for (int i = 0; i < rows; i++)
        (*this)[i].MakeUnit(i, d[i]);
}

void TSliceMat::MakeDiag(TElt k) const
{
    for (int i = 0; i < rows; i++)
        (*this)[i].MakeUnit(i, k);
}

void TSliceMat::MakeBlock(TElt k) const
{
    for (int i = 0; i < rows; i++)
        (*this)[i].MakeBlock(k);
}

// --- SliceMat Comparison Operators ------------------------------------------

bool operator == (TConstSliceMat m, TConstSliceMat n)
{
    VL_ASSERT_MSG(compatible(m, n), "(SliceMat::==) Matrix dimensions don't match");

    for (int i = 0, rows = repeat_rows(m, n); i < rows; i++)
        if (m[i] != n[i])
            return false;

    return true;
}

bool operator <  (TConstSliceMat a, TConstSliceMat b)
{
    VL_ASSERT_MSG(compatible(a, b), "(SliceMat::<) Matrix dimensions don't match");

    for (int i = 0, rows = repeat_rows(a, b); i < rows; i++)
        if (!(a[i] < b[i]))
            return false;

    return true;
}

bool operator >  (TConstSliceMat a, TConstSliceMat b)
{
    VL_ASSERT_MSG(compatible(a, b), "(SliceMat::>) Matrix dimensions don't match");

    for (int i = 0, rows = repeat_rows(a, b); i < rows; i++)
        if (!(a[i] > b[i]))
            return false;

    return true;
}

bool operator <= (TConstSliceMat a, TConstSliceMat b)
{
    VL_ASSERT_MSG(compatible(a, b), "(SliceMat::<=) Matrix dimensions don't match");

    for (int i = 0, rows = repeat_rows(a, b); i < rows; i++)
        if (!(a[i] <= b[i]))
            return false;

    return true;
}

bool operator >= (TConstSliceMat a, TConstSliceMat b)
{
    VL_ASSERT_MSG(compatible(a, b), "(SliceMat::>=) Matrix dimensions don't match");

    for (int i = 0, rows = repeat_rows(a, b); i < rows; i++)
        if (!(a[i] >= b[i]))
            return false;

    return true;
}

bool can_alias(TConstSliceMat a, TConstSliceMat b)
{
    if (a.IsNull() || b.IsNull())
        return false;

    int aRowExt = (a.rows - 1) * a.rspan;
    int aColExt = (a.cols - 1) * a.cspan;
    int bRowExt = (b.rows - 1) * b.rspan;
    int bColExt = (b.cols - 1) * b.cspan;

    const TElt* aStart = a.data + (aRowExt < 0 ? aRowExt : 0) + (aColExt < 0 ? aColExt : 0);
    const TElt* aEnd   = a.data + (aRowExt > 0 ? aRowExt : 0) + (aColExt > 0 ? aColExt : 0) + 1;
    const TElt* bStart = b.data + (bRowExt < 0 ? bRowExt : 0) + (bColExt < 0 ? bColExt : 0);
    const TElt* bEnd   = b.data + (bRowExt > 0 ? bRowExt : 0) + (bColExt > 0 ? bColExt : 0) + 1;

    if (aStart >= bEnd || bStart >= aEnd)
        return false;

    // The raw memory ranges overlap. Use a GCD filter to rule out interleaving:
    // any shared element requires (b.data - a.data) to be reachable as a linear
    // combination of the four strides, which is only possible if gcd of all
    // strides divides the offset.
    int strideGCD = GCD(GCD(GCD(a.rspan, a.cspan), b.rspan), b.cspan);
    if (strideGCD > 1)
    {
        int offset = (int)(b.data - a.data);

        if (offset % strideGCD != 0)
            return false;
    }

    // When |cspan|=1 for both matrices, each row is a contiguous block. The row
    // start offsets form a lattice with spacing gcd(a.rspan, b.rspan). Two rows
    // can only overlap if their start offset difference D = k * b.rspan - i *
    // a.rspan falls in [-(b.cols - 1), a.cols - 1]. If no multiple of the row
    // GCD lands in that window, no pair of rows can overlap regardless of
    // indices.
    int aColSpanAbs = a.cspan < 0 ? -a.cspan : a.cspan;
    int bColSpanAbs = b.cspan < 0 ? -b.cspan : b.cspan;

    if (aColSpanAbs == 1 && bColSpanAbs == 1)
    {
        int rowGCD = GCD(a.rspan, b.rspan);

        if (rowGCD > 1)
        {
            // d0 = difference between the "low end" of row 0 for each matrix,
            // adjusted for negative cspan (where the row extends downward from data).
            int d0 = (int)(b.data - a.data)
                   + (b.cspan < 0 ? -(b.cols - 1) : 0)
                   - (a.cspan < 0 ? -(a.cols - 1) : 0);

            // We need: does a multiple of rowGCD fall in [lo, hi]?
            // Equivalently: is the largest multiple of rowGCD <= hi also >= lo?
            int lo = -(b.cols - 1) - d0;
            int hi =  (a.cols - 1) - d0;
            int rem = ((hi % rowGCD) + rowGCD) % rowGCD;  // hi mod rowGCD, in [0, rowGCD)
            if (hi - rem < lo)
                return false;
        }
    }

    return true;
}

// --- SliceMat Arithmetic Operators ------------------------------------------

TSliceVec operator *= (TSliceVec v, TConstSliceMat m)
{
    TVec result(m.cols);

    Multiply(v, m, result);
    v = result;

    return v;
}

void transform(TSliceMat m, TElt f(TElt))
{
    for (int i = 0; i < m.rows; i++)
        transform(m[i], f);
}

TElt reduced(TConstSliceMat m, TElt f(TElt, TElt))
{
    if (m.rows == 0)
        return TElt(vl_0);

    TElt result = reduced(m[0], f);

    for (int i = 1; i < m.rows; i++)
        result = f(result, reduced(m[i], f));

    return result;
}

TElt reduced(TConstSliceMat m, TElt f(TElt, TElt), TElt pre(TElt))
{
    if (m.rows == 0)
        return TElt(vl_0);

    TElt result = reduced(m[0], f, pre);

    for (int i = 1; i < m.rows; i++)
        result = f(result, reduced(m[i], f, pre));

    return result;
}


// --- Sub functions: SliceMat ------------------------------------------------

// TConstSliceMat

TConstSliceMat sub(TConstSliceMat m, int i, int j, int rows, int cols)
{
    VL_ASSERT_MSG(j >= 0 && cols >= 0 && j + cols <= m.cols, "(sub(SliceMat)) illegal subset of matrix");
    VL_ASSERT_MSG(i >= 0 && rows >= 0 && i + rows <= m.rows, "(sub(SliceMat)) illegal subset of matrix");

    return TConstSliceMat(rows, cols, m.rspan, m.cspan, m.data + i * m.rspan + j * m.cspan);
}

TConstSliceMat first(TConstSliceMat m, int rows, int cols)
{
    VL_ASSERT_MSG(cols >= 0 && rows >= 0 && rows <= m.rows && cols <= m.cols, "(first(SliceMat)) illegal subset of matrix");

    return TConstSliceMat(rows, cols, m.rspan, m.cspan, m.data);
}

TConstSliceMat last(TConstSliceMat m, int rows, int cols)
{
    VL_ASSERT_MSG(cols >= 0 && rows >= 0 && rows <= m.rows && cols <= m.cols, "(last(SliceMat)) illegal subset of matrix");

    return TConstSliceMat(rows, cols, m.rspan, m.cspan, m.data
            + (m.rows - rows) * m.rspan + (m.cols - cols) * m.cspan);
}

TConstSliceVec col(TConstSliceMat m, int j)
{
    VL_RANGE_MSG(j, 0, m.cols, "(col(SliceMat)) illegal column index");

    return TConstSliceVec(m.rows, m.rspan, m.data + j * m.cspan);
}

TConstSliceVec row(TConstSliceMat m, int i)
{
    VL_RANGE_MSG(i, 0, m.rows, "(row(SliceMat)) illegal row index");

    return TConstSliceVec(m.cols, m.cspan, m.data + i * m.rspan);
}

TConstSliceVec diag(TConstSliceMat m, int i)
{
    VL_RANGE_MSG(i, 1 - m.rows, m.cols, "(row(SliceMat)) illegal row index");

    if (i < 0)
        return TConstSliceVec(vl_min<int>(m.rows + i, m.cols), m.rspan + m.cspan, m.data - i * m.rspan);
    else
        return TConstSliceVec(vl_min<int>(m.cols - i, m.rows), m.rspan + m.cspan, m.data + i * m.cspan);
}

TConstSliceMat rev_rows(TConstSliceMat m)
{
    return TConstSliceMat(m.rows, m.cols, m.rspan, -m.cspan, m.data + (m.cols - 1) * m.cspan);
}

TConstSliceMat rev_cols(TConstSliceMat m)
{
    return TConstSliceMat(m.rows, m.cols, -m.rspan, m.cspan, m.data + (m.rows - 1) * m.rspan);
}

TConstSliceMat transpose(TConstSliceMat m)
{
    return TConstSliceMat(m.cols, m.rows, m.cspan, m.rspan, m.data);
}

TConstSliceMat repeat(const TElt& elt, int rows, int cols)
{
    return TConstSliceMat(rows, cols, 0, 0, &elt);
}

TConstSliceMat repeat(TConstSliceVec v, int rows)
{
    return TConstSliceMat(rows, v.elts, 0, v.span, v.data);
}


// TSliceMat

TSliceMat sub(TSliceMat m, int i, int j, int rows, int cols)
{
    VL_ASSERT_MSG(j >= 0 && cols >= 0 && j + cols <= m.cols, "(sub(SliceMat)) illegal subset of matrix");
    VL_ASSERT_MSG(i >= 0 && rows >= 0 && i + rows <= m.rows, "(sub(SliceMat)) illegal subset of matrix");

    return TSliceMat(rows, cols, m.rspan, m.cspan, m.data + i * m.rspan + j * m.cspan);
}

TSliceMat first(TSliceMat m, int rows, int cols)
{
    VL_ASSERT_MSG(cols >= 0 && rows >= 0 && rows <= m.rows && cols <= m.cols, "(first(SliceMat)) illegal subset of matrix");

    return TSliceMat(rows, cols, m.rspan, m.cspan, m.data);
}

TSliceMat last(TSliceMat m, int rows, int cols)
{
    VL_ASSERT_MSG(cols >= 0 && rows >= 0 && rows <= m.rows && cols <= m.cols, "(last(SliceMat)) illegal subset of matrix");

    return TSliceMat(rows, cols, m.rspan, m.cspan, m.data
            + (m.rows - rows) * m.rspan + (m.cols - cols) * m.cspan);
}

TSliceVec col(TSliceMat m, int j)
{
    VL_RANGE_MSG(j, 0, m.cols, "(col(SliceMat)) illegal column index");

    return TSliceVec(m.rows, m.rspan, m.data + j * m.cspan);
}

TSliceVec row(TSliceMat m, int i)
{
    VL_RANGE_MSG(i, 0, m.rows, "(row(SliceMat)) illegal row index");

    return TSliceVec(m.cols, m.cspan, m.data + i * m.rspan);
}

TSliceVec diag(TSliceMat m, int i)
{
    VL_RANGE_MSG(i, 1 - m.rows, m.cols, "(row(SliceMat)) illegal row index");

    if (i < 0)
        return TSliceVec(vl_min<int>(m.rows + i, m.cols), m.rspan + m.cspan, m.data - i * m.rspan);
    else
        return TSliceVec(vl_min<int>(m.cols - i, m.rows), m.rspan + m.cspan, m.data + i * m.cspan);
}

TSliceMat rev_rows(TSliceMat m)
{
    return TSliceMat(m.rows, m.cols, m.rspan, -m.cspan, m.data + (m.cols - 1) * m.cspan);
}

TSliceMat rev_cols(TSliceMat m)
{
    return TSliceMat(m.rows, m.cols, -m.rspan, m.cspan, m.data + (m.rows - 1) * m.rspan);
}

TSliceMat transpose(TSliceMat m)
{
    return TSliceMat(m.cols, m.rows, m.cspan, m.rspan, m.data);
}

TConstSliceMat repeat(TSliceVec v, int rows)
{
    return TConstSliceMat(rows, v.elts, 0, v.span, v.data);
}

// --- SliceMat Functions -----------------------------------------------------

void Add(TConstSliceMat a, TConstSliceMat b, TSliceMat r)
{
    VL_ASSERT_MSG(same_size(a, b), "(SliceMat::+) Matrix dimensions don't match");
    VL_ASSERT_MSG(same_size(a, r), "(SliceMat::+) Matrix dimensions don't match");

    for (int i = 0, n = r.rows; i < n; i++)
        Add(a[i], b[i], r[i]);
}

void Subtract(TConstSliceMat a, TConstSliceMat b, TSliceMat r)
{
    VL_ASSERT_MSG(same_size(a, b), "(SliceMat::-) Matrix dimensions don't match");
    VL_ASSERT_MSG(same_size(a, r), "(SliceMat::-) Matrix dimensions don't match");

    for (int i = 0, n = r.rows; i < n; i++)
        Subtract(a[i], b[i], r[i]);
}

void Multiply(TConstSliceMat a, TConstSliceMat b, TSliceMat r)
{
    VL_ASSERT_MSG(a.cols == b.rows, "(SliceMat::*m) Matrix dimensions don't match");
    VL_ASSERT_MSG(r.cols == b.cols, "(SliceMat::*m) Matrix dimensions don't match");
    VL_ASSERT_MSG(r.rows == a.rows, "(SliceMat::*m) Matrix dimensions don't match");

    for (int i = 0, n = r.rows; i < n; i++)
        Multiply(a[i], b, r[i]);
}

void Divide(TConstSliceMat a, TConstSliceMat b, TSliceMat r)
{
    VL_ASSERT_MSG(same_size(a, b), "(SliceMat::/) Matrix dimensions don't match");
    VL_ASSERT_MSG(same_size(a, r), "(SliceMat::/) Matrix dimensions don't match");

    for (int i = 0, n = r.rows; i < n; i++)
        Divide(a[i], b[i], r[i]);
}

void Negate(TConstSliceMat m, TSliceMat r)
{
    VL_ASSERT_MSG(same_size(m, r), "(SliceMat::-) Matrix dimensions don't match");

    for (int i = 0, n = r.rows; i < n; i++)
        Negate(m[i], r[i]);
}

void Multiply(TConstSliceMat m, TElt s, TSliceMat r)
{
    VL_ASSERT_MSG(same_size(m, r), "(SliceMat::*s) Matrix dimensions don't match");

    for (int i = 0, n = r.rows; i < n; i++)
        Multiply(m[i], s, r[i]);
}

void MultiplyAccum(TConstSliceMat m, TElt s, TSliceMat r)
{
    VL_ASSERT_MSG(same_size(m, r), "(SliceMat::*s) Matrix dimensions don't match");

    for (int i = 0, n = r.rows; i < n; i++)
        MultiplyAccum(m[i], s, r[i]);
}

void Divide(TConstSliceMat m, TElt s, TSliceMat r)
{
    VL_ASSERT_MSG(same_size(m, r), "(SliceMat::/s) Matrix dimensions don't match");

    for (int i = 0, n = r.rows; i < n; i++)
        Divide(m[i], s, r[i]);
}

void Multiply(TConstSliceMat m, TConstSliceVec v, TSliceVec r)
{
    VL_ASSERT_MSG(v.elts == m.cols, "(SliceMat::*v) Matrix/Vector dimensions don't match");
    VL_ASSERT_MSG(r.elts == m.rows, "(SliceMat::*v) Matrix/Vector dimensions don't match");
    // r is written while v and m are still being read, so it must not overlap either
    VL_ASSERT_MSG(!can_alias(r, v), "(SliceMat::*v) result overlaps input vector");
    VL_ASSERT_MSG(!can_alias(repeat(r, 1), m), "(SliceMat::*v) result overlaps input matrix");

    for (int i = 0, n = m.rows; i < n; i++)
        r[i] = InnerProduct(m[i], v);
}

void Multiply(TConstSliceVec v, TConstSliceMat m, TSliceVec r)
{
    VL_ASSERT_MSG(v.elts == m.rows, "(SliceMat::v*) Vector/Matrix dimensions don't match");
    VL_ASSERT_MSG(r.elts == m.cols, "(SliceMat::v*) Vector/Matrix dimensions don't match");
    // r is written while v and m are still being read, so it must not overlap either
    VL_ASSERT_MSG(!can_alias(r, v), "(SliceMat::v*) result overlaps input vector");
    VL_ASSERT_MSG(!can_alias(repeat(r, 1), m), "(SliceMat::v*) result overlaps input matrix");

    if (m.rows == 0)
    {
        r.MakeZero();
        return;
    }

    Multiply(m[0], v[0], r);

    for (int i = 1; i < m.rows; i++)
        MultiplyAccum(m[i], v[i], r);
}

TElt Sum(TConstSliceMat m)
{
    VL_ASSERT_MSG(m.rows != VL_REPEAT, "(SliceMat::sum) rows have no row count");

    TElt result = vl_0;

    for (int i = 0, n = m.rows; i < n; i++)
        result += Sum(m[i]);

    return result;
}

TElt InnerProduct(TConstSliceMat a, TConstSliceMat b)
{
    VL_ASSERT_MSG(same_size(a, b), "(SliceMat::iprod) Matrix dimensions don't match");

    TElt result = vl_0;

    for (int i = 0, n = a.rows; i < n; i++)
        result += InnerProduct(a[i], b[i]);

    return result;
}

void OuterProduct(TConstSliceVec a, TConstSliceVec b, TSliceMat r)
{
    VL_ASSERT_MSG(r.rows == a.elts, "(SliceMat::oprod) Matrix dimensions don't match");
    VL_ASSERT_MSG(r.cols == b.elts, "(SliceMat::oprod) Matrix dimensions don't match");

    for (int i = 0, n = a.elts; i < n; i++)
        Multiply(b, a[i], r[i]);
}

void HadamardProduct(TConstSliceMat a, TConstSliceMat b, TSliceMat r)
{
    VL_ASSERT_MSG(same_size(a, b), "(SliceMat::hprod) Matrix dimensions don't match");
    VL_ASSERT_MSG(same_size(a, r), "(SliceMat::hprod) Matrix dimensions don't match");

    for (int i = 0, n = r.rows; i < n; i++)
        Multiply(a[i], b[i], r[i]);
}

#ifndef VL_NO_REAL
// TODO: avoid malloc
bool Invert(TConstSliceMat m, TRefMat B, TElt* determinant, TElt epsilon)
{
    TMat A(m);
    return Invert(TRefMat(A), B, determinant, epsilon);
}

bool Invert(TConstSliceMat m, TSliceMat B, TElt* determinant, TElt epsilon)
{
    TMat A(m);

    if (B.rspan == 1 && B.cspan == 1)  // is dense
    {
        TRefMat refB(B.rows, B.cols, B.data);
        return Invert(A, refB, determinant, epsilon);
    }

    // Currently assuming it's not worth doing a specific path for this.
    TMat denseB;
    denseB.SetSize(A);
    bool result = Invert(TRefMat(A), TRefMat(denseB), determinant, epsilon);
    B = denseB;
    return result;
}

#endif

void Transpose(TConstSliceMat m, TSliceMat r)
{
    VL_ASSERT_MSG(r.cols == m.rows, "(SliceMat::trans) Matrix dimensions don't match");
    VL_ASSERT_MSG(r.rows == m.cols, "(SliceMat::trans) Matrix dimensions don't match");

    TConstSliceMat mtrans(transpose(m));

    for (int i = 0, n = r.rows; i < n; i++)
        r[i] = mtrans[i];
}

void Absolute(TConstSliceMat m, TSliceMat r)
{
    VL_ASSERT_MSG(same_size(m, r), "(SliceMat::abs) Matrix dimensions don't match");

    for (int i = 0, n = r.rows; i < n; i++)
        Absolute(m[i], r[i]);
}

void Clamp(TSliceMat m, TElt fuzz)
{
    for (int i = 0, n = m.rows; i < n; i++)
        Clamp(m[i], fuzz);
}

int Compare(TConstSliceMat a, TConstSliceMat b)
{
    VL_ASSERT_MSG(compatible(a, b), "(SliceMat::Compare) Matrix dimensions don't match");

    for (int i = 0, rows = repeat_rows(a, b); i < rows; i++)
    {
        int c = Compare(a[i], b[i]);
        if (c != 0)
            return c;
    }

    return 0;
}
