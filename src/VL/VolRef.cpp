/*
    File:       VolRef.cpp

    Function:   Implements VolRef.hpp

    Copyright:  Andrew Willmott
*/

#include "VL/VolRef.hpp"


// --- RefVol Assignment Operators --------------------------------------------

const TRefVol& TRefVol::operator = (const TRefVol& v) const
{
    VL_ASSERT_MSG(same_size(*this, v), "(RefVol::=) Volume dimensions don't match");

    for (int i = 0, n = Elts(); i < n; i++)
        data[i] = v.data[i];

    return *this;
}

const TRefVol& TRefVol::operator = (TConstRefVol v) const
{
    VL_ASSERT_MSG(same_size(*this, v), "(RefVol::=) Volume dimensions don't match");

    for (int i = 0, n = Elts(); i < n; i++)
        data[i] = v.data[i];

    return *this;
}

const TRefVol& TRefVol::operator = (TConstSliceVol v) const
{
    VL_ASSERT_MSG(v.Slices() == slices || v.Slices() == VL_REPEAT, "(RefVol::=) Volume slices don't match");

    for (int i = 0; i < slices; i++)
        (*this)[i] = v[i];

    return *this;
}

// --- RefVol In-Place Operators ----------------------------------------------

const TRefVol& TRefVol::operator += (TConstRefVol v) const
{
    Add(*this, v, *this);
    return *this;
}

const TRefVol& TRefVol::operator -= (TConstRefVol v) const
{
    Subtract(*this, v, *this);
    return *this;
}

const TRefVol& TRefVol::operator *= (TConstRefVol v) const
{
    Multiply(*this, v, *this);
    return *this;
}

const TRefVol& TRefVol::operator /= (TConstRefVol v) const
{
    Divide(*this, v, *this);
    return *this;
}

const TRefVol& TRefVol::operator *= (TElt s) const
{
    Multiply(*this, s, *this);
    return *this;
}

const TRefVol& TRefVol::operator /= (TElt s) const
{
    Divide(*this, s, *this);
    return *this;
}

// --- RefVol Volume initialisers ---------------------------------------------

void TRefVol::MakeZero() const
{
    for (int i = 0, n = Elts(); i < n; i++)
        data[i] = vl_zero;
}

void TRefVol::MakeBlock(TElt k) const
{
    for (int i = 0, n = Elts(); i < n; i++)
        data[i] = k;
}

// --- RefVol Functions -------------------------------------------------------

void Add(TConstRefVol a, TConstRefVol b, TRefVol r)
{
    VL_ASSERT_MSG(same_size(a, b), "(RefVol::+) Volume dimensions don't match");
    VL_ASSERT_MSG(same_size(a, r), "(RefVol::+) Volume dimensions don't match");
    Add(a.AsVec(), b.AsVec(), r.AsVec());
}

void Subtract(TConstRefVol a, TConstRefVol b, TRefVol r)
{
    VL_ASSERT_MSG(same_size(a, b), "(RefVol::-) Volume dimensions don't match");
    VL_ASSERT_MSG(same_size(a, r), "(RefVol::-) Volume dimensions don't match");
    Subtract(a.AsVec(), b.AsVec(), r.AsVec());
}

void Multiply(TConstRefVol a, TConstRefVol b, TRefVol r)
{
    VL_ASSERT_MSG(same_size(a, b), "(RefVol::*) Volume dimensions don't match");
    VL_ASSERT_MSG(same_size(a, r), "(RefVol::*) Volume dimensions don't match");
    Multiply(a.AsVec(), b.AsVec(), r.AsVec());
}

void Divide(TConstRefVol a, TConstRefVol b, TRefVol r)
{
    VL_ASSERT_MSG(same_size(a, b), "(RefVol::/) Volume dimensions don't match");
    VL_ASSERT_MSG(same_size(a, r), "(RefVol::/) Volume dimensions don't match");
    Divide(a.AsVec(), b.AsVec(), r.AsVec());
}

void Negate(TConstRefVol v, TRefVol r)
{
    VL_ASSERT_MSG(same_size(v, r), "(RefVol::-) Volume dimensions don't match");
    Negate(v.AsVec(), r.AsVec());
}

void Multiply(TConstRefVol v, TElt s, TRefVol r)
{
    VL_ASSERT_MSG(same_size(v, r), "(RefVol::*s) Volume dimensions don't match");
    Multiply(v.AsVec(), s, r.AsVec());
}

void MultiplyAccum(TConstRefVol v, TElt s, TRefVol r)
{
    VL_ASSERT_MSG(same_size(v, r), "(RefVol::*s) Volume dimensions don't match");
    MultiplyAccum(v.AsVec(), s, r.AsVec());
}

void Divide(TConstRefVol v, TElt s, TRefVol r)
{
    VL_ASSERT_MSG(same_size(v, r), "(RefVol::/s) Volume dimensions don't match");
    Divide(v.AsVec(), s, r.AsVec());
}

TElt Sum(TConstRefVol v)
{
    return Sum(v.AsVec());
}

TElt InnerProduct(TConstRefVol a, TConstRefVol b)
{
    VL_ASSERT_MSG(same_size(a, b), "(RefVol::iprod) Volume dimensions don't match");
    return InnerProduct(a.AsVec(), b.AsVec());
}

void OuterProduct(TConstRefVec a, TConstRefVec b, TConstRefVec c, TRefVol r)
{
    VL_ASSERT_MSG(r.slices == a.elts, "(RefVol::oprod) Volume dimensions don't match");
    VL_ASSERT_MSG(r.rows   == b.elts, "(RefVol::oprod) Volume dimensions don't match");
    VL_ASSERT_MSG(r.cols   == c.elts, "(RefVol::oprod) Volume dimensions don't match");

    for (int i = 0, ni = a.elts; i < ni; i++)
    {
        TRefMat ri = r[i];

        for (int j = 0, nj = b.elts; j < nj; j++)
            Multiply(c, a.data[i] * b.data[j], ri[j]);
    }
}

void HadamardProduct(TConstRefVol a, TConstRefVol b, TRefVol r)
{
    VL_ASSERT_MSG(same_size(a, b), "(RefVol::hprod) Volume dimensions don't match");
    VL_ASSERT_MSG(same_size(a, r), "(RefVol::hprod) Volume dimensions don't match");
    Multiply(a.AsVec(), b.AsVec(), r.AsVec());
}

void Absolute(TConstRefVol v, TRefVol r)
{
    VL_ASSERT_MSG(same_size(v, r), "(RefVol::abs) Volume dimensions don't match");
    Absolute(v.AsVec(), r.AsVec());
}

void Clamp(TRefVol v, TElt fuzz)
{
    Clamp(v.AsVec(), fuzz);
}

int Compare(TConstRefVol a, TConstRefVol b)
{
    VL_ASSERT_MSG(same_size(a, b), "(RefVol::Compare) Volume dimensions don't match");

    return Compare(a.AsVec(), b.AsVec());
}
