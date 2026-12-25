/*
    File:       VecSlice.cpp

    Function:   Implements VecSlice.hpp

    Copyright:  Andrew Willmott
*/

#include "VL/VecSlice.hpp"


// --- SliceVec Assignment Operators ------------------------------------------


const TSliceVec& TSliceVec::operator = (const TSliceVec& v) const
{
    return operator=((TConstSliceVec) v);
}

const TSliceVec& TSliceVec::operator = (TConstSliceVec v) const
{
    VL_ASSERT_MSG(elts == v.elts || v.elts == VL_REPEAT, "(SliceVec::=) Vector sizes don't match");

    for (int i = 0, n = elts; i < n; i++)
        (*this)[i] = v[i];

    return *this;
}

const TSliceVec& TSliceVec::operator = (TRefVec v) const
{
    return operator=((TConstRefVec) v);
}

const TSliceVec& TSliceVec::operator = (TConstRefVec v) const
{
    return operator=((TConstSliceVec) v);
}

#ifdef VL_VEC2_H
const TSliceVec& TSliceVec::operator = (const TVec2& v) const
{
     return *this = TConstRefVec(v);
}

const TSliceVec& TSliceVec::operator = (const TVec3& v) const
{
     return *this = TConstRefVec(v);
}

const TSliceVec& TSliceVec::operator = (const TVec4& v) const
{
     return *this = TConstRefVec(v);
}
#endif

// --- SliceVec In-Place Operators --------------------------------------------


const TSliceVec& TSliceVec::operator += (TConstSliceVec v) const
{
    if (v.elts == VL_REPEAT) v.elts = elts;

    Add(*this, v, *this);
    return *this;
}

const TSliceVec& TSliceVec::operator -= (TConstSliceVec v) const
{
    if (v.elts == VL_REPEAT) v.elts = elts;

    Subtract(*this, v, *this);
    return *this;
}

const TSliceVec& TSliceVec::operator *= (TConstSliceVec v) const
{
    if (v.elts == VL_REPEAT) v.elts = elts;

    Multiply(*this, v, *this);
    return *this;
}

const TSliceVec& TSliceVec::operator /= (TConstSliceVec v) const
{
    if (v.elts == VL_REPEAT) v.elts = elts;

    Divide(*this, v, *this);
    return *this;
}

const TSliceVec& TSliceVec::operator *= (TElt s) const
{
    Multiply(*this, s, *this);
    return *this;
}

const TSliceVec& TSliceVec::operator /= (TElt s) const
{
    Divide(*this, s, *this);
    return *this;
}

// --- SliceVec Vector initialisers -------------------------------------------

void TSliceVec::MakeZero() const
{
    for (int i = 0, n = elts; i < n; i++)
        (*this)[i] = vl_0;
}

void TSliceVec::MakeUnit(int axis, TElt k) const
{
    MakeZero();
    (*this)[axis] = k;
}

void TSliceVec::MakeBlock(TElt k) const
{
    for (int i = 0, n = elts; i < n; i++)
        (*this)[i] = k;
}

// --- SliceVec Comparison Operators ------------------------------------------

bool operator == (TConstSliceVec a, TConstSliceVec b)
{
    VL_ASSERT_MSG(compatible(a, b), "(SliceVec::==) Vector sizes don't match");

    for (int i = 0, n = repeat_elts(a, b); i < n; i++)
        if (a[i] != b[i])
            return false;

    return true;
}

bool operator < (TConstSliceVec a, TConstSliceVec b)
{
    VL_ASSERT_MSG(compatible(a, b), "(SliceVec::<) Vector sizes don't match");

    for (int i = 0, n = repeat_elts(a, b); i < n; i++)
        if (!(a[i] < b[i]))
            return false;

    return true;
}

bool operator > (TConstSliceVec a, TConstSliceVec b)
{
    VL_ASSERT_MSG(compatible(a, b), "(SliceVec::>) Vector sizes don't match");

    for (int i = 0, n = repeat_elts(a, b); i < n; i++)
        if (!(a[i] > b[i]))
            return false;

    return true;
}

bool operator <= (TConstSliceVec a, TConstSliceVec b)
{
    VL_ASSERT_MSG(compatible(a, b), "(SliceVec::<=) Vector sizes don't match");

    for (int i = 0, n = repeat_elts(a, b); i < n; i++)
        if (!(a[i] <= b[i]))
            return false;

    return true;
}

bool operator >= (TConstSliceVec a, TConstSliceVec b)
{
    VL_ASSERT_MSG(compatible(a, b), "(SliceVec::>=) Vector sizes don't match");

    for (int i = 0, n = repeat_elts(a, b); i < n; i++)
        if (!(a[i] >= b[i]))
            return false;

    return true;
}

namespace
{
    int GCD(int a, int b)
    {
        a = a < 0 ? -a : a;
        b = b < 0 ? -b : b;

        while (b)
        {
            int t = b;
            b = a % b;
            a = t;
        }

        return a;
    }
}

bool can_alias(TConstSliceVec a, TConstSliceVec b)
{
    if (a.elts == 0 || b.elts == 0)
        return false;

    int aExt = (a.elts - 1) * a.span;
    int bExt = (b.elts - 1) * b.span;

    const TElt* aStart = a.data + (aExt < 0 ? aExt : 0);
    const TElt* aEnd   = a.data + (aExt > 0 ? aExt : 0) + 1;
    const TElt* bStart = b.data + (bExt < 0 ? bExt : 0);
    const TElt* bEnd   = b.data + (bExt > 0 ? bExt : 0) + 1;

    if (aStart >= bEnd || bStart >= aEnd)
        return false;

#ifdef VL_BETTER_CAN_ALIAS
    int strideGCD = GCD(a.span, b.span);

    if (strideGCD > 1)
    {
        int offset = (int)(b.data - a.data);
        if (offset % strideGCD != 0)
            return false;
    }
#endif

    return true;
}

// --- SliceVec Functions -----------------------------------------------------

void Add(TConstSliceVec a, TConstSliceVec b, TSliceVec result)
{
    VL_ASSERT_MSG(a.elts == result.elts, "(SliceVec::+) Vector sizes don't match");
    VL_ASSERT_MSG(b.elts == result.elts, "(SliceVec::+) Vector sizes don't match");

    for (int i = 0, n = result.elts; i < n; i++)
        result[i] = a[i] + b[i];
}

void Subtract(TConstSliceVec a, TConstSliceVec b, TSliceVec result)
{
    VL_ASSERT_MSG(a.elts == result.elts, "(SliceVec::-) Vector sizes don't match");
    VL_ASSERT_MSG(b.elts == result.elts, "(SliceVec::-) Vector sizes don't match");

    for (int i = 0, n = result.elts; i < n; i++)
        result[i] = a[i] - b[i];
}

void Negate(TConstSliceVec v, TSliceVec result)
{
    VL_ASSERT_MSG(v.elts == result.elts, "(SliceVec::-) Vector sizes don't match");

    for (int i = 0, n = result.elts; i < n; i++)
        result[i] = - v[i];
}

void Multiply(TConstSliceVec a, TConstSliceVec b, TSliceVec result)
{
    VL_ASSERT_MSG(a.elts == result.elts, "(SliceVec::*) Vector sizes don't match");
    VL_ASSERT_MSG(b.elts == result.elts, "(SliceVec::*) Vector sizes don't match");

    for (int i = 0, n = result.elts; i < n; i++)
        result[i] = a[i] * b[i];
}

void Multiply(TConstSliceVec v, TElt s, TSliceVec result)
{
    VL_ASSERT_MSG(v.elts == result.elts, "(SliceVec::*) Vector sizes don't match");

    for (int i = 0, n = result.elts; i < n; i++)
        result[i] = v[i] * s;
}

void MultiplyAccum(TConstSliceVec v, const TElt s, TSliceVec result)
{
    VL_ASSERT_MSG(v.elts == result.elts, "(SliceVec::MultiplyAccum) Vector sizes don't match");

    for (int i = 0, n = result.elts; i < n; i++)
        result[i] += s * v[i];
}

void Divide(TConstSliceVec a, TConstSliceVec b, TSliceVec result)
{
    VL_ASSERT_MSG(a.elts == result.elts, "(SliceVec::/) Vector sizes don't match");
    VL_ASSERT_MSG(b.elts == result.elts, "(SliceVec::/) Vector sizes don't match");

    for (int i = 0, n = result.elts; i < n; i++)
        result[i] = a[i] / b[i];
}

void Divide(TConstSliceVec v, TElt s, TSliceVec result)
{
    VL_ASSERT_MSG(v.elts == result.elts, "(SliceVec::/) Vector sizes don't match");

    for (int i = 0, n = result.elts; i < n; i++)
        result[i] = v[i] / s;
}

TElt Sum(TConstSliceVec v)
{
    VL_ASSERT_MSG(v.elts != VL_REPEAT, "(SliceVec::sum) vector has no element count");

    TElt s = TElt(vl_0);

    for (int i = 0, n = v.elts; i < n; i++)
        s += v[i];

    return s;
}

TElt InnerProduct(TConstSliceVec a, TConstSliceVec b)
{
    VL_ASSERT_MSG(compatible(a, b), "(SliceVec::iprod) Vector sizes don't match");

    TElt sum = TElt(vl_zero);

    for (int i = 0, n = repeat_elts(a, b); i < n; i++)
        sum += a[i] * b[i];

    return sum;
}

#ifndef VL_NO_REAL
void Normalize(TConstSliceVec v, TSliceVec result)
{
    Divide(v, len(v), result);
}

void NormalizeSafe(TConstSliceVec v, TSliceVec result)
{
    Divide(v, len(v) + TElt(1e-8), result);
}
#endif

void Absolute(TConstSliceVec v, TSliceVec result)
{
    VL_ASSERT_MSG(v.elts == result.elts, "(SliceVec::abs) Vector sizes don't match");

    for (int i = 0, n = result.elts; i < n; i++)
        result[i] = abs(v[i]);
}

void Clamp(TSliceVec v, TElt fuzz)
{
    for (int i = 0, n = v.elts; i < n; i++)
        if (len(v[i]) < fuzz)
            v[i] = vl_zero;
}

int Compare(TConstSliceVec a, TConstSliceVec b)
{
    VL_ASSERT_MSG(compatible(a, b), "(SliceVec::Compare) Vector sizes don't match");

    for (int i = 0, n = repeat_elts(a, b); i < n; i++)
    {
        if (a[i] < b[i])
            return -1;
        if (b[i] < a[i])
            return +1;
    }

    return 0;
}
