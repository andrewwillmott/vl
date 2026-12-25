/*
    File:       MatRef.cpp

    Function:   Implements MatRef.hpp

    Copyright:  Andrew Willmott
*/

#include "VL/MatRef.hpp"


// --- RefMat Assignment Operators --------------------------------------------

const TRefMat& TRefMat::operator = (const TRefMat& m) const
{
    VL_ASSERT_MSG(same_size(*this, m), "(RefMat::=) Matrix dimensions don't match");

    for (int i = 0, n = Elts(); i < n; i++)
        data[i] = m.data[i];

    return *this;
}

const TRefMat& TRefMat::operator = (TConstRefMat m) const
{
    VL_ASSERT_MSG(same_size(*this, m), "(RefMat::=) Matrix dimensions don't match");

    for (int i = 0, n = Elts(); i < n; i++)
        data[i] = m.data[i];

    return *this;
}

const TRefMat& TRefMat::operator = (TConstSliceMat m) const
{
    VL_ASSERT_MSG(m.Rows() == rows || m.Rows() == VL_REPEAT, "(RefMat::=) Matrix rows don't match");

    for (int i = 0; i < rows; i++)
        (*this)[i] = m[i];

    return *this;
}

// --- RefMat In-Place Operators ----------------------------------------------

const TRefMat& TRefMat::operator += (TConstRefMat m) const
{
    Add(*this, m, *this);
    return *this;
}

const TRefMat& TRefMat::operator -= (TConstRefMat m) const
{
    Subtract(*this, m, *this);
    return *this;
}

const TRefMat& TRefMat::operator *= (TConstRefMat m) const
{
    VL_ASSERT_MSG(cols == m.rows && cols == m.cols, "(RefMat::*=) m must be cols x cols");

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

const TRefMat& TRefMat::operator /= (TConstRefMat m) const
{
    Divide(*this, m, *this);
    return *this;
}

const TRefMat& TRefMat::operator *= (TElt s) const
{
    Multiply(*this, s, *this);
    return *this;
}

const TRefMat& TRefMat::operator /= (TElt s) const
{
    Divide(*this, s, *this);
    return *this;
}

// --- RefMat Matrix initialisers ---------------------------------------------

void TRefMat::MakeZero() const
{
    for (int i = 0, n = Elts(); i < n; i++)
        data[i] = vl_zero;
}

void TRefMat::MakeIdentity() const
{
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            (*this)(i, j) = (i == j) ? TElt(vl_one) : TElt(vl_zero);
}

void TRefMat::MakeDiag(TConstRefVec d) const
{
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            (*this)(i, j) = (i == j) ? d[i] : TElt(vl_zero);
}

void TRefMat::MakeDiag(TElt k) const
{
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            (*this)(i, j) = (i == j) ? k : TElt(vl_zero);
}

void TRefMat::MakeBlock(TElt k) const
{
    for (int i = 0, n = Elts(); i < n; i++)
        data[i] = k;
}

// --- RefMat Arithmetic Operators --------------------------------------------

TRefVec operator *= (TRefVec v, TConstRefMat m)
{
    TVec result(m.cols);

    Multiply(v, m, result);
    v = result;

    return v;
}

// --- RefMat Functions -------------------------------------------------------

void Add(TConstRefMat a, TConstRefMat b, TRefMat r)
{
    VL_ASSERT_MSG(same_size(a, b), "(RefMat::+) Matrix dimensions don't match");
    VL_ASSERT_MSG(same_size(a, r), "(RefMat::+) Matrix dimensions don't match");
    Add(a.AsVec(), b.AsVec(), r.AsVec());
}

void Subtract(TConstRefMat a, TConstRefMat b, TRefMat r)
{
    VL_ASSERT_MSG(same_size(a, b), "(RefMat::-) Matrix dimensions don't match");
    VL_ASSERT_MSG(same_size(a, r), "(RefMat::-) Matrix dimensions don't match");
    Subtract(a.AsVec(), b.AsVec(), r.AsVec());
}

void Multiply(TConstRefMat a, TConstRefMat b, TRefMat r)
{
    VL_ASSERT_MSG(a.cols == b.rows, "(RefMat::*m) Matrix dimensions don't match");
    VL_ASSERT_MSG(r.cols == b.cols, "(RefMat::*m) Matrix dimensions don't match");
    VL_ASSERT_MSG(r.rows == a.rows, "(RefMat::*m) Matrix dimensions don't match");

    for (int i = 0; i < a.rows; i++)
        Multiply(a[i], b, r[i]);
}

void Divide(TConstRefMat a, TConstRefMat b, TRefMat r)
{
    VL_ASSERT_MSG(same_size(a, b), "(RefMat::/) Matrix dimensions don't match");
    VL_ASSERT_MSG(same_size(a, r), "(RefMat::/) Matrix dimensions don't match");
    Divide(a.AsVec(), b.AsVec(), r.AsVec());
}

void Negate(TConstRefMat m, TRefMat r)
{
    VL_ASSERT_MSG(same_size(m, r), "(RefMat::-) Matrix dimensions don't match");
    Negate(m.AsVec(), r.AsVec());
}

void Multiply(TConstRefMat m, TElt s, TRefMat r)
{
    VL_ASSERT_MSG(same_size(m, r), "(RefMat::*s) Matrix dimensions don't match");
    Multiply(m.AsVec(), s, r.AsVec());
}

void MultiplyAccum(TConstRefMat m, TElt s, TRefMat r)
{
    VL_ASSERT_MSG(same_size(m, r), "(RefMat::*s) Matrix dimensions don't match");
    MultiplyAccum(m.AsVec(), s, r.AsVec());
}

void Divide(TConstRefMat m, TElt s, TRefMat r)
{
    VL_ASSERT_MSG(same_size(m, r), "(RefMat::/s) Matrix dimensions don't match");
    Divide(m.AsVec(), s, r.AsVec());
}

void Multiply(TConstRefMat m, TConstRefVec v, TRefVec r)
{
    VL_ASSERT_MSG(v.elts == m.cols, "(RefMat::*v) Matrix/Vector dimensions don't match");
    VL_ASSERT_MSG(r.elts == m.rows, "(RefMat::*v) Matrix/Vector dimensions don't match");
    // r is written while v and m are still being read, so it must not overlap either
    VL_ASSERT_MSG(!can_alias(r, v), "(RefMat::*v) result overlaps input vector");
    VL_ASSERT_MSG(!can_alias(r, m.AsVec()), "(RefMat::*v) result overlaps input matrix");

    for (int i = 0, n = m.rows; i < n; i++)
        r.data[i] = InnerProduct(m[i], v);
}

void Multiply(TConstRefVec v, TConstRefMat m, TRefVec r)
{
    VL_ASSERT_MSG(v.elts == m.rows, "(RefMat::v*) Vector/Matrix dimensions don't match");
    VL_ASSERT_MSG(r.elts == m.cols, "(RefMat::v*) Vector/Matrix dimensions don't match");
    // r is written while v and m are still being read, so it must not overlap either
    VL_ASSERT_MSG(!can_alias(r, v), "(RefMat::v*) result overlaps input vector");
    VL_ASSERT_MSG(!can_alias(r, m.AsVec()), "(RefMat::v*) result overlaps input matrix");

    if (m.rows == 0)
    {
        r.MakeZero();
        return;
    }

    Multiply(m[0], v.data[0], r);

    for (int i = 1; i < m.rows; i++)
        MultiplyAccum(m[i], v.data[i], r);
}

TElt Sum(TConstRefMat m)
{
    return Sum(m.AsVec());
}

TElt InnerProduct(TConstRefMat a, TConstRefMat b)
{
    VL_ASSERT_MSG(same_size(a, b), "(RefMat::iprod) Matrix dimensions don't match");
    return InnerProduct(a.AsVec(), b.AsVec());
}

void OuterProduct(TConstRefVec a, TConstRefVec b, TRefMat r)
{
    VL_ASSERT_MSG(r.rows == a.elts, "(RefMat::oprod) Matrix dimensions don't match");
    VL_ASSERT_MSG(r.cols == b.elts, "(RefMat::oprod) Matrix dimensions don't match");

    for (int i = 0, n = a.elts; i < n; i++)
        Multiply(b, a.data[i], r[i]);
}

void HadamardProduct(TConstRefMat a, TConstRefMat b, TRefMat r)
{
    VL_ASSERT_MSG(same_size(a, b), "(RefMat::-) Matrix dimensions don't match");
    VL_ASSERT_MSG(same_size(a, r), "(RefMat::-) Matrix dimensions don't match");
    Multiply(a.AsVec(), b.AsVec(), r.AsVec());
}

#ifndef VL_NO_REAL
bool Invert(TConstRefMat m, TRefMat B, TElt* determinant, TElt epsilon)
{
    TMat A(m);
    return Invert(TRefMat(A), B, determinant, epsilon);
}

bool Invert(TRefMat A, TRefMat B, TElt* determinant, TElt epsilon)
{
    VL_ASSERT(A.data != B.data);
    VL_ASSERT_MSG(is_square(A), "(inv) input matrix not square");
    VL_ASSERT_MSG(same_size(A, B), "(inv) Matrix dimensions don't match");

    int n = A.rows;
    B.MakeIdentity();

    if (determinant)
        *determinant = TElt(vl_0);

    // ---------- Forward elimination -----------------------------------------

    TElt det = TElt(vl_1);

    for (int i = 0; i < n; i++)             // Eliminate in column i, below diag
    {
        TElt max = TElt(-1);

        int j = 0;
        for (int k = i; k < n; k++)         // Find a pivot for column i
        {
            TElt aki = len(A(k, i));        // We use len rather than abs here to cater for non-scalar elements
            if (aki > max)
            {
                max = aki;
                j = k;
            }
        }

        if (max < epsilon)
            return false;

        if (j != i)                     // Swap rows i and j
        {
            for (int k = i; k < n; k++)
            {
                TElt aik = A(i, k);
                TElt ajk = A(j, k);

                 A(i, k) = ajk;
                 A(j, k) = aik;
            }
            for (int k = 0; k < n; k++)
            {
                TElt bik = B(i, k);
                TElt bjk = B(j, k);

                 B(i, k) = bjk;
                 B(j, k) = bik;
            }

            det = -det;
        }

        TElt pivot = A(i, i);
        if (len(pivot) < epsilon)
            return false;

        det *= pivot;

        for (int k = i + 1; k < n; k++)     // Only do elements to the right of the pivot
            A(i, k) /= pivot;

        for (int k = 0; k < n; k++)
            B(i, k) /= pivot;

        // We know that A(i, i) will be set to 1, so don't bother to do it

        for (int j = i + 1; j < n; j++)
        {                               // Eliminate in rows below i
            TElt t = A(j, i);           // We're gonna zero this guy
            for (int k = i + 1; k < n; k++) // Subtract scaled row i from row j
                A(j, k) -= A(i, k) * t; // (Ignore k <= i, we know they're 0)
            for (int k = 0; k < n; k++)
                B(j, k) -= B(i, k) * t;
        }
    }

    // ---------- Backward elimination ----------------------------------------

    for (int i = n - 1; i > 0; i--)         // Eliminate in column i, above diag
    {
        for (int j = 0; j < i; j++)         // Eliminate in rows above i
        {
            TElt t = A(j, i);               // We're gonna zero this guy
            for (int k = 0; k < n; k++)     // Subtract scaled row i from row j
                B(j, k) -= B(i, k) * t;
        }
    }

    if (determinant)
        *determinant = det;

    return true;
}

#endif

void Transpose(TConstRefMat m, TRefMat r)
{
    VL_ASSERT_MSG(r.cols == m.rows, "(RefMat::trans) Matrix dimensions don't match");
    VL_ASSERT_MSG(r.rows == m.cols, "(RefMat::trans) Matrix dimensions don't match");

    for (int i = 0; i < m.rows; i++)
        for (int j = 0; j < m.cols; j++)
            r(j, i) = m(i, j);
}

void Absolute(TConstRefMat m, TRefMat r)
{
    VL_ASSERT_MSG(same_size(m, r), "(RefMat::abs) Matrix dimensions don't match");
    Absolute(m.AsVec(), r.AsVec());
}

void Clamp(TRefMat m, TElt fuzz)
{
    Clamp(m.AsVec(), fuzz);
}

int Compare(TConstRefMat a, TConstRefMat b)
{
    VL_ASSERT_MSG(same_size(a, b), "(RefMat::Compare) Matrix dimensions don't match");

    return Compare(a.AsVec(), b.AsVec());
}
