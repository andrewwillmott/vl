/*
    File:       Vol.cpp

    Function:   Implements Vol.hpp

    Copyright:  Andrew Willmott
*/

#include "VL/Vol.hpp"


// --- Vol Constructors & Destructors -----------------------------------------

TVol::TVol(const TVol& v) : TRefVol(v.slices, v.rows, v.cols, VL_NEW TElt[v.slices * v.rows * v.cols])
{
    VL_ASSERT_MSG(data != 0, "(Vol) Out of memory");

    for (int i = 0, n = Elts(); i < n; i++)
        data[i] = v.data[i];
}

TVol::TVol(TVol&& v) : TRefVol(v)
{
    v.data = 0;
    v.slices = 0;
    v.rows = 0;
    v.cols = 0;
}

TVol::TVol(std::initializer_list<TMat> l) : TRefVol(int(l.size()), 0, 0, nullptr)
{
    for (const TMat& m : l)
    {
        if (rows < m.Rows())
            rows = m.Rows();
        if (cols < m.Cols())
            cols = m.Cols();
    }

    data = VL_NEW TElt[slices * rows * cols];

    std::initializer_list<TMat>::const_iterator it = l.begin();

    for (int i = 0; i < slices; i++, ++it)
    {
        TSliceMat slice = (*this)[i];

        first(slice, it->Rows(), it->Cols()) = *it;

        // Zero out to the right and below if necessary
        sub  (slice, 0, it->Cols(), it->Rows(), cols - it->Cols()) = vl_0;
        last (slice, rows - it->Rows(), cols) = vl_0;
    }
}

TVol::TVol(TConstRefVol v) : TRefVol(v.slices, v.rows, v.cols, VL_NEW TElt[v.slices * v.rows * v.cols])
{
    VL_ASSERT_MSG(data != 0, "(Vol) Out of memory");

    for (int i = 0, n = Elts(); i < n; i++)
        data[i] = v.data[i];
}

TVol::TVol(TConstSliceVol v) : TRefVol(v.slices, v.rows, v.cols, VL_NEW TElt[v.slices * v.rows * v.cols])
{
    VL_ASSERT_MSG(data != 0, "(Vol) Out of memory");

    for (int i = 0; i < slices; i++)
        (*this)[i] = v[i];
}

// --- Vol Assignment Operators -----------------------------------------------

TVol& TVol::operator = (const TVol& v)
{
    SetSize(v);

    for (int i = 0, n = Elts(); i < n; i++)
        data[i] = v.data[i];

    return *this;
}

TVol& TVol::operator = (TVol&& v)
{
    if (this != &v)
    {
        VL_DELETE[] data;
        data   = v.data;
        cols   = v.cols;
        rows   = v.rows;
        slices = v.slices;
        v.data   = 0;
        v.slices = 0;
        v.rows   = 0;
        v.cols   = 0;
    }

    return *this;
}


// --- Vol Sizing -------------------------------------------------------------

void TVol::SetSize(int s, int r, int c)
{
    VL_ASSERT_MSG(s > 0 && r > 0 && c > 0, "(Vol::SetSize) Illegal size.");

    int oldElts = Elts();
    int newElts = s * r * c;

    cols   = c;
    rows   = r;
    slices = s;

    // Don't reallocate if we already have enough storage
    if (newElts <= oldElts)
        return;

    // Otherwise, delete old storage and reallocate
    VL_DELETE[] data;
    data = VL_NEW TElt[newElts];
}


// --- ConstVol Constructors & Destructors ------------------------------------

TConstVol::TConstVol(const TConstVol& v) : TConstRefVol(v.slices, v.rows, v.cols, VL_NEW TElt[v.slices * v.rows * v.cols])
{
    VL_ASSERT_MSG(data != 0, "(ConstVol) Out of memory");

    TRefVol& self = (TRefVol&) *this;

    for (int i = 0, n = Elts(); i < n; i++)
        self.data[i] = v.data[i];
}

TConstVol::TConstVol(TConstVol&& v) : TConstRefVol(v)
{
    v.data = 0;
}

TConstVol::TConstVol(std::initializer_list<TConstMat> l) : TConstRefVol(int(l.size()), 0, 0, nullptr)
{
    TRefVol& self = (TRefVol&) *this;

    for (const TConstMat& m : l)
    {
        if (rows < m.Rows())
            rows = m.Rows();
        if (cols < m.Cols())
            cols = m.Cols();
    }

    self.data = VL_NEW TElt[slices * rows * cols];

    std::initializer_list<TConstMat>::const_iterator it = l.begin();

    for (int i = 0; i < slices; i++, ++it)
    {
        TSliceMat slice = self[i];

        first(slice, it->Rows(), it->Cols()) = *it;

        // Zero out to the right and below if necessary
        sub  (slice, 0, it->Cols(), it->Rows(), cols - it->Cols()) = vl_0;
        last (slice, rows - it->Rows(), cols) = vl_0;
    }
}

TConstVol::TConstVol(TConstRefVol v) : TConstRefVol(v.slices, v.rows, v.cols, VL_NEW TElt[v.slices * v.rows * v.cols])
{
    VL_ASSERT_MSG(data != 0, "(ConstVol) Out of memory");

    TRefVol& self = (TRefVol&) *this;

    for (int i = 0, n = Elts(); i < n; i++)
        self.data[i] = v.data[i];
}

TConstVol::TConstVol(TConstSliceVol v) : TConstRefVol(v.slices, v.rows, v.cols, VL_NEW TElt[v.slices * v.rows * v.cols])
{
    VL_ASSERT_MSG(data != 0, "(ConstVol) Out of memory");

    TRefVol& self = (TRefVol&) *this;

    for (int i = 0; i < slices; i++)
        self[i] = v[i];
}

// --- RefVol Arithmetic Operators --------------------------------------------

TVol operator + (TConstRefVol a, TConstRefVol b)
{
    TVol result(a.slices, a.rows, a.cols);
    Add(a, b, result);
    return result;
}

TVol operator - (TConstRefVol a, TConstRefVol b)
{
    TVol result(a.slices, a.rows, a.cols);
    Subtract(a, b, result);
    return result;
}

TVol operator * (TConstRefVol a, TConstRefVol b)
{
    TVol result(a.slices, a.rows, a.cols);
    Multiply(a, b, result);
    return result;
}

TVol operator / (TConstRefVol a, TConstRefVol b)
{
    TVol result(a.slices, a.rows, a.cols);
    Divide(a, b, result);
    return result;
}

TVol operator - (TConstRefVol v)
{
    TVol result(v.slices, v.rows, v.cols);
    Negate(v, result);
    return result;
}

TVol operator * (TConstRefVol v, TElt s)
{
    TVol result(v.slices, v.rows, v.cols);
    Multiply(v, s, result);
    return result;
}

TVol operator * (TElt s, TConstRefVol v)
{
    TVol result(v.slices, v.rows, v.cols);
    Multiply(v, s, result);
    return result;
}

TVol operator / (TConstRefVol v, TElt s)
{
    TVol result(v.slices, v.rows, v.cols);
    Divide(v, s, result);
    return result;
}

TVol abs(TConstRefVol v)
{
    TVol result(v.slices, v.rows, v.cols);
    Absolute(v, result);
    return result;
}

TVol clamped(TConstRefVol v, TElt fuzz)
{
    TVol result(v);
    Clamp(result, fuzz);
    return result;
}

TVol hprod(TConstRefVol a, TConstRefVol b)
{
    TVol result(a.slices, a.rows, a.cols);
    HadamardProduct(a, b, result);
    return result;
}

TVol oprod(TConstRefVec a, TConstRefVec b, TConstRefVec c)
{
    TVol result(a.elts, b.elts, c.elts);
    OuterProduct(a, b, c, result);
    return result;
}

// --- SliceVol Arithmetic Operators ------------------------------------------

TVol operator + (TConstSliceVol a, TConstSliceVol b)
{
    TVol result(a.slices, a.rows, a.cols);
    Add(a, b, result);
    return result;
}

TVol operator - (TConstSliceVol a, TConstSliceVol b)
{
    TVol result(a.slices, a.rows, a.cols);
    Subtract(a, b, result);
    return result;
}

TVol operator * (TConstSliceVol a, TConstSliceVol b)
{
    TVol result(a.slices, a.rows, a.cols);
    Multiply(a, b, result);
    return result;
}

TVol operator / (TConstSliceVol a, TConstSliceVol b)
{
    TVol result(a.slices, a.rows, a.cols);
    Divide(a, b, result);
    return result;
}

TVol operator - (TConstSliceVol v)
{
    TVol result(v.slices, v.rows, v.cols);
    Negate(v, result);
    return result;
}

TVol operator * (TConstSliceVol v, TElt s)
{
    TVol result(v.slices, v.rows, v.cols);
    Multiply(v, s, result);
    return result;
}

TVol operator * (TElt s, TConstSliceVol v)
{
    TVol result(v.slices, v.rows, v.cols);
    Multiply(v, s, result);
    return result;
}

TVol operator / (TConstSliceVol v, TElt s)
{
    TVol result(v.slices, v.rows, v.cols);
    Divide(v, s, result);
    return result;
}

TVol abs(TConstSliceVol v)
{
    TVol result(v.slices, v.rows, v.cols);
    Absolute(v, result);
    return result;
}

TVol clamped(TConstSliceVol v, TElt fuzz)
{
    TVol result(v);
    Clamp(result, fuzz);
    return result;
}

TVol hprod(TConstSliceVol a, TConstSliceVol b)
{
    TVol result(a.slices, a.rows, a.cols);
    HadamardProduct(a, b, result);
    return result;
}

TVol oprod(TConstSliceVec a, TConstSliceVec b, TConstSliceVec c)
{
    TVol result(a.elts, b.elts, c.elts);
    OuterProduct(a, b, c, result);
    return result;
}
