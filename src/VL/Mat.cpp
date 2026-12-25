/*
    File:       Mat.cpp

    Function:   Implements Mat.hpp

    Copyright:  Andrew Willmott
*/

#include "VL/Mat.hpp"


// --- Mat Constructors & Destructors -----------------------------------------

TMat::TMat(const TMat& m) : TRefMat(m.rows, m.cols, VL_NEW TElt[m.rows * m.cols])
{
    VL_ASSERT_MSG(data != 0, "(Mat) Out of memory");

    for (int i = 0, n = Elts(); i < n; i++)
        data[i] = m.data[i];
}

TMat::TMat(TMat&& m) : TRefMat(m)
{
    m.data = 0;
    m.rows = 0;
    m.cols = 0;
}

TMat::TMat(int r, int c, double elt0, ...) : TRefMat(r, c, VL_NEW TElt[r * c])
// The double is hardwired here because it is the only type that will work
// with var args and C++ real numbers.
{
    VL_ASSERT_MSG(data != 0, "(Mat) Out of memory");
    VL_ASSERT_MSG(rows > 0 && cols > 0, "(Mat) illegal matrix size");

    va_list ap;
    va_start(ap, elt0);

    data[0] = TElt(elt0);

    for (int i = 1; i < cols; i++)
        (*this)[0].data[i] = TElt(va_arg(ap, double));

    for (int i = 1; i < rows; i++)
        for (int j = 0; j < cols; j++)
            (*this)(i, j) = TElt(va_arg(ap, double));

    va_end(ap);
}

TMat::TMat(int r, int c, int elt0, ...) : TRefMat(r, c, VL_NEW TElt[r * c])
{
    VL_ASSERT_MSG(data != 0, "(Mat) Out of memory");
    VL_ASSERT_MSG(rows > 0 && cols > 0, "(Mat) illegal matrix size");

    va_list ap;
    va_start(ap, elt0);

    data[0] = TElt(elt0);

    for (int i = 1; i < cols; i++)
        (*this)[0].data[i] = TElt(va_arg(ap, int));

    for (int i = 1; i < rows; i++)
        for (int j = 0; j < cols; j++)
            (*this)(i, j) = TElt(va_arg(ap, int));

    va_end(ap);
}

TMat::TMat(std::initializer_list<TVec> l) : TRefMat(int(l.size()), 0, nullptr)
{
    for (const TVec& v : l)
        if (cols < v.Elts())
            cols = v.Elts();

    data = new TElt[rows * cols];

    std::initializer_list<TVec>::const_iterator it = l.begin();

    for (int i = 0; i < rows; i++, ++it)
    {
        first((*this)[i], it->Elts()) = *it;

        // Zero out to the right if necessary
        last ((*this)[i], cols - it->Elts()) = vl_0;
    }
}

TMat::TMat(TConstRefMat m) : TRefMat(m.rows, m.cols, VL_NEW TElt[m.rows * m.cols])
{
    VL_ASSERT_MSG(data != 0, "(Mat) Out of memory");

    for (int i = 0, n = Elts(); i < n; i++)
        data[i] = m.data[i];
}

TMat::TMat(TConstSliceMat m) : TRefMat(m.rows, m.cols, VL_NEW TElt[m.rows * m.cols])
{
    VL_ASSERT_MSG(data != 0, "(Mat) Out of memory");

    for (int i = 0; i < rows; i++)
        (*this)[i] = m[i];
}

// --- Mat Assignment Operators -----------------------------------------------


TMat& TMat::operator = (const TMat& m)
{
    SetSize(m);

    for (int i = 0, n = Elts(); i < n; i++)
        data[i] = m.data[i];

    return *this;
}

TMat& TMat::operator = (TMat&& m)
{
    if (this != &m)
    {
        VL_DELETE[] data;
        data = m.data;
        cols = m.cols;
        rows = m.rows;
        m.data = 0;
        m.rows = 0;
        m.cols = 0;
    }

    return *this;
}


// --- Mat Sizing -------------------------------------------------------------

void TMat::SetSize(int r, int c)
{
    VL_ASSERT_MSG(r > 0 && c > 0, "(Mat::SetSize) Illegal size.");

    int oldElts = Elts();
    int newElts = r * c;

    cols = c;
    rows = r;

    // Don't reallocate if we already have enough storage
    if (newElts <= oldElts)
        return;

    // Otherwise, delete old storage and reallocate
    VL_DELETE[] data;
    data = VL_NEW TElt[newElts];
}


// --- ConstMat Constructors & Destructors ------------------------------------

TConstMat::TConstMat(const TConstMat& m) : TConstRefMat(m.rows, m.cols, VL_NEW TElt[m.rows * m.cols])
{
    VL_ASSERT_MSG(data != 0, "(ConstMat) Out of memory");

    TRefMat& self = (TRefMat&) *this;

    for (int i = 0, n = Elts(); i < n; i++)
        self.data[i] = m.data[i];
}

TConstMat::TConstMat(TConstMat&& m) : TConstRefMat(m)
{
    m.data = 0;
}

TConstMat::TConstMat(const TMat& m) : TConstRefMat(m.rows, m.cols, VL_NEW TElt[m.rows * m.cols])
{
    VL_ASSERT_MSG(data != 0, "(ConstMat) Out of memory");

    TRefMat& self = (TRefMat&) *this;

    for (int i = 0, n = Elts(); i < n; i++)
        self.data[i] = m.data[i];
}

TConstMat::TConstMat(TMat&& m) : TConstRefMat(m)
{
    m.data = 0;
}

TConstMat::TConstMat(int r, int c, double elt0, ...) : TConstRefMat(r, c, VL_NEW TElt[r * c])
// The double is hardwired here because it is the only type that will work
// with var args and C++ real numbers.
{
    VL_ASSERT_MSG(data != 0, "(ConstMat) Out of memory");
    VL_ASSERT_MSG(rows > 0 && cols > 0, "(ConstMat) illegal matrix size");

    va_list ap;
    va_start(ap, elt0);

    TRefMat& self = (TRefMat&) *this;
    self.data[0] = TElt(elt0);

    for (int i = 1; i < cols; i++)
        self[0].data[i] = TElt(va_arg(ap, double));

    for (int i = 1; i < rows; i++)
        for (int j = 0; j < cols; j++)
            self(i, j) = TElt(va_arg(ap, double));

    va_end(ap);
}

TConstMat::TConstMat(std::initializer_list<TConstVec> l) : TConstRefMat(int(l.size()), 0, nullptr)
{
    TRefMat& self = (TRefMat&) *this;

    for (const TConstVec& v : l)
        if (cols < v.Elts())
            cols = v.Elts();

    self.data = new TElt[rows * cols];

    std::initializer_list<TConstVec>::const_iterator it = l.begin();

    for (int i = 0; i < rows; i++, ++it)
    {
        first(self[i], it->Elts()) = *it;

        // Zero out to the right if necessary
        last (self[i], cols - it->Elts()) = vl_0;
    }
}

TConstMat::TConstMat(TConstRefMat m) : TConstRefMat(m.rows, m.cols, VL_NEW TElt[m.rows * m.cols])
{
    VL_ASSERT_MSG(data != 0, "(ConstMat) Out of memory");

    TRefMat& self = (TRefMat&) *this;

    for (int i = 0, n = Elts(); i < n; i++)
        self.data[i] = m.data[i];
}

TConstMat::TConstMat(TConstSliceMat m) : TConstRefMat(m.rows, m.cols, VL_NEW TElt[m.rows * m.cols])
{
    VL_ASSERT_MSG(data != 0, "(ConstMat) Out of memory");

    TRefMat& self = (TRefMat&) *this;

    for (int i = 0; i < rows; i++)
        self[i] = m[i];
}

// --- RefMat Arithmetic Operators --------------------------------------------

TMat operator + (TConstRefMat m, TConstRefMat n)
{
    TMat result(m.rows, m.cols);
    Add(m, n, result);
    return result;
}

TMat operator - (TConstRefMat m, TConstRefMat n)
{
    TMat result(m.rows, m.cols);
    Subtract(m, n, result);
    return result;
}

TMat operator * (TConstRefMat m, TConstRefMat n)
{
    TMat result(m.rows, n.cols);
    Multiply(m, n, result);
    return result;
}

TMat operator / (TConstRefMat m, TConstRefMat n)
{
    TMat result(m.rows, n.cols);
    Divide(m, n, result);
    return result;
}

TMat operator - (TConstRefMat m)
{
    TMat result(m.rows, m.cols);
    Negate(m, result);
    return result;
}

TMat operator * (TConstRefMat m, TElt s)
{
    TMat result(m.rows, m.cols);
    Multiply(m, s, result);
    return result;
}

TMat operator * (TElt s, TConstRefMat m)
{
    TMat result(m.rows, m.cols);
    Multiply(m, s, result);
    return result;
}

TMat operator / (TConstRefMat m, TElt s)
{
    TMat result(m.rows, m.cols);
    Divide(m, s, result);
    return result;
}

TVec operator * (TConstRefMat m, TConstRefVec v)
{
    TVec result(m.rows);
    Multiply(m, v, result);
    return result;
}

TVec operator * (TConstRefVec v, TConstRefMat m)
{
    TVec result(m.cols);
    Multiply(v, m, result);
    return result;
}


#ifndef VL_NO_REAL
TMat inv(TConstRefMat m, TElt epsilon)
{
    TMat M_inv(m.rows, m.cols);

    VL_EXPECT_MSG(Invert(m, M_inv, 0, epsilon), "(inv) Matrix not invertible");

    return M_inv;
}

bool Invert(TConstRefMat m, TMat& result, TElt* determinant, TElt epsilon)
{
    TMat A(m);
    result.SetSize(m);
    return Invert(TRefMat(A), TRefMat(result), determinant, epsilon);
}

bool Invert(TRefMat m, TMat& result, TElt* determinant, TElt epsilon)
{
    result.SetSize(m);
    return Invert(m, TRefMat(result), determinant, epsilon);
}
#endif

TMat trans(TConstRefMat m)
{
    TMat result(m.cols, m.rows);
    Transpose(m, result);
    return result;
}

TMat abs(TConstRefMat m)
{
    TMat result(m.rows, m.cols);
    Absolute(m, result);
    return result;
}

TMat clamped(TConstRefMat m, TElt fuzz)
{
    TMat result(m);
    Clamp(result, fuzz);
    return result;
}

TMat hprod(TConstRefMat a, TConstRefMat b)
{
    TMat result(a.rows, a.cols);
    HadamardProduct(a, b, result);
    return result;
}

TMat oprod(TConstRefVec a, TConstRefVec b)
{
    TMat result(a.elts, b.elts);
    OuterProduct(a, b, result);
    return result;
}

// --- SliceMat Arithmetic Operators ------------------------------------------

TMat operator + (TConstSliceMat m, TConstSliceMat n)
{
    TMat result(m.rows, m.cols);
    Add(m, n, result);
    return result;
}

TMat operator - (TConstSliceMat m, TConstSliceMat n)
{
    TMat result(m.rows, m.cols);
    Subtract(m, n, result);
    return result;
}

TMat operator * (TConstSliceMat m, TConstSliceMat n)
{
    TMat result(m.rows, n.cols);
    Multiply(m, n, result);
    return result;
}

TMat operator / (TConstSliceMat m, TConstSliceMat n)
{
    TMat result(m.rows, m.cols);
    Divide(m, n, result);
    return result;
}

TMat operator - (TConstSliceMat m)
{
    TMat result(m.rows, m.cols);
    Negate(m, result);
    return result;
}

TMat operator * (TConstSliceMat m, TElt s)
{
    TMat result(m.rows, m.cols);
    Multiply(m, s, result);
    return result;
}

TMat operator * (TElt s, TConstSliceMat m)
{
    TMat result(m.rows, m.cols);
    Multiply(m, s, result);
    return result;
}

TMat operator / (TConstSliceMat m, TElt s)
{
    TMat result(m.rows, m.cols);
    Divide(m, s, result);
    return result;
}

TVec operator * (TConstSliceMat m, TConstSliceVec v)
{
    TVec result(m.rows);
    Multiply(m, v, result);
    return result;
}

TVec operator * (TConstSliceVec v, TConstSliceMat m)
{
    TVec result(m.cols);
    Multiply(v, m, result);
    return result;
}

#ifndef VL_NO_REAL
TMat inv(TConstSliceMat m, TElt epsilon)
{
    TMat M_inv(m.rows, m.cols);

    VL_EXPECT_MSG(Invert(m, M_inv, 0, epsilon), "(inv) Matrix not invertible");

    return M_inv;
}

bool Invert(TConstSliceMat m, TMat& result, TElt* determinant, TElt epsilon)
{
    TMat A(m);
    result.SetSize(m);
    return Invert(TRefMat(A), TRefMat(result), determinant, epsilon);
}

bool Invert(TSliceMat m, TMat& result, TElt* determinant, TElt epsilon)
{
    result.SetSize(m);
    return Invert(m, TRefMat(result), determinant, epsilon);
}
#endif

TMat trans(TConstSliceMat m)
{
    TMat result(m.cols, m.rows);
    Transpose(m, result);
    return result;
}

TMat abs(TConstSliceMat m)
{
    TMat result(m.rows, m.cols);
    Absolute(m, result);
    return result;
}

TMat clamped(TConstSliceMat m, TElt fuzz)
{
    TMat result(m);
    Clamp(result, fuzz);
    return result;
}

TMat hprod(TConstSliceMat a, TConstSliceMat b)
{
    TMat result(a.rows, a.cols);
    HadamardProduct(a, b, result);
    return result;
}

TMat oprod(TConstSliceVec a, TConstSliceVec b)
{
    TMat result(a.elts, b.elts);
    OuterProduct(a, b, result);
    return result;
}
