/*
    File:       Vec.cpp

    Function:   Implements Vec.hpp

    Copyright:  Andrew Willmott
*/


#include "VL/Vec.hpp"


// --- Vec Constructors & Destructors -----------------------------------------

TVec::TVec(const TVec& v) : TRefVec(v.elts, VL_NEW TElt[v.elts])
{
    VL_ASSERT_MSG(data != 0, "(Vec) Out of memory");

    for (int i = 0, n = elts; i < n; i++)
        data[i] = v.data[i];
}

TVec::TVec(TVec&& v) : TRefVec(v.elts, v.data)
{
    v.data = 0;
    v.elts = 0;
}

TVec::TVec(int n, double elt0, ...) : TRefVec(n, VL_NEW TElt[n])
// The double is hardwired here because it is the only type that will work
// with var args and C++ real numbers.
{
    VL_ASSERT_MSG(data != 0, "(Vec) Out of memory");
    VL_ASSERT_MSG(n > 0,"(Vec) illegal vector size");

    va_list ap;

    va_start(ap, elt0);

    data[0] = TElt(elt0);

    int i = 1;
    while (--n)
        data[i++] = TElt(va_arg(ap, double));

    va_end(ap);
}

TVec::TVec(int n, int elt0, ...) : TRefVec(n, VL_NEW TElt[n])
{
    VL_ASSERT_MSG(data != 0, "(Vec) Out of memory");
    VL_ASSERT_MSG(n > 0,"(Vec) illegal vector size");

    va_list ap;

    va_start(ap, elt0);

    data[0] = TElt(elt0);

    int i = 1;
    while (--n)
        data[i++] = TElt(va_arg(ap, int));

    va_end(ap);
}

TVec::TVec(std::initializer_list<TElt> l) : TRefVec(int(l.size()), VL_NEW TElt[l.size()])
{
    std::initializer_list<TElt>::const_iterator it = l.begin();

    for (int i = 0, n = elts; i < n; i++)
        data[i] = *it++;
}

TVec::TVec(TConstRefVec v) : TRefVec(v.elts, VL_NEW TElt[v.elts])
{
    VL_ASSERT_MSG(data != 0, "(Vec) Out of memory");

    for (int i = 0, n = Elts(); i < n; i++)
        data[i] = v.data[i];
}

TVec::TVec(TConstSliceVec v) : TRefVec(v.elts, VL_NEW TElt[v.elts])
{
    VL_ASSERT_MSG(data != 0, "(Mat) Out of memory");

    for (int i = 0, n = elts; i < n; i++)
        data[i] = v[i];
}

// --- Vec Assignment Operators -----------------------------------------------


TVec& TVec::operator = (const TVec& v)
{
    if (this != &v)
    {
        SetSize(v.elts);

        for (int i = 0, n = elts; i < n; i++)
            data[i] = v.data[i];
    }

    return *this;
}

TVec& TVec::operator = (TVec&& v)
{
    if (this != &v)
    {
        VL_DELETE[] data;
        data = v.data;
        elts = v.elts;
        v.data = 0;
        v.elts = 0;
    }

    return *this;
}


// --- Vec Sizing -------------------------------------------------------------

void TVec::SetSize(int n)
{
    VL_ASSERT_MSG(n > 0, "(Vec::SetSize) Illegal size.");

    int oldElts = elts;
    elts = n;

    // Don't reallocate if we already have enough storage
    if (elts <= oldElts)
        return;

    // Otherwise, delete old storage and reallocate
    VL_DELETE[] data;
    data = VL_NEW TElt[elts];
}


// --- ConstVec Constructors & Destructors ------------------------------------

TConstVec::TConstVec(const TConstVec& v) : TConstRefVec(v.elts, VL_NEW TElt[v.elts])
{
    VL_ASSERT_MSG(data != 0, "(Vec) Out of memory");

    TRefVec& self = (TRefVec&) *this;
    for (int i = 0, n = elts; i < n; i++)
        self.data[i] = v.data[i];
}

TConstVec::TConstVec(TConstVec&& v) : TConstRefVec(v.elts, v.data)
{
    v.data = 0;
}

TConstVec::TConstVec(int n, double elt0, ...) : TConstRefVec(n, VL_NEW TElt[n])
// The double is hardwired here because it is the only type that will work
// with var args and C++ real numbers.
{
    VL_ASSERT_MSG(data != 0, "(Vec) Out of memory");
    VL_ASSERT_MSG(n > 0,"(Vec) illegal vector size");

    va_list ap;
    va_start(ap, elt0);

    TRefVec& self = (TRefVec&) *this;
    self.data[0] = TElt(elt0);

    int i = 1;
    while (--n)
        self.data[i++] = TElt(va_arg(ap, double));

    va_end(ap);
}

TConstVec::TConstVec(std::initializer_list<TElt> l) : TConstRefVec(int(l.size()), VL_NEW TElt[l.size()])
{
    std::initializer_list<TElt>::const_iterator it = l.begin();

    TRefVec& self = (TRefVec&) *this;
    for (int i = 0, n = elts; i < n; i++)
        self.data[i] = *it++;
}

TConstVec::TConstVec(TConstRefVec v) : TConstRefVec(v.elts, VL_NEW TElt[v.elts])
{
    VL_ASSERT_MSG(data != 0, "(Vec) Out of memory");

    TRefVec& self = (TRefVec&) *this;
    for (int i = 0, n = Elts(); i < n; i++)
        self.data[i] = v.data[i];
}

TConstVec::TConstVec(TConstSliceVec v) : TConstRefVec(v.elts, VL_NEW TElt[v.elts])
{
    VL_ASSERT_MSG(data != 0, "(Mat) Out of memory");

    TRefVec& self = (TRefVec&) *this;
    for (int i = 0, n = elts; i < n; i++)
        self.data[i] = v[i];
}

// RefVec Arithmetic Operators

TVec operator + (TConstRefVec a, TConstRefVec b)
{
    TVec result(a.elts);
    Add(a, b, result);

    return result;
}

TVec operator - (TConstRefVec a, TConstRefVec b)
{
    TVec result(a.elts);
    Subtract(a, b, result);
    return result;
}

TVec operator - (TConstRefVec v)
{
    TVec result(v.elts);
    Negate(v, result);
    return result;
}

TVec operator * (TConstRefVec a, TConstRefVec b)
{
    TVec result(a.elts);
    Multiply(a, b, result);
    return result;
}

TVec operator * (TConstRefVec v, TElt s)
{
    TVec result(v.elts);
    Multiply(v, s, result);
    return result;
}

TVec operator / (TConstRefVec a, TConstRefVec b)
{
    TVec result(a.elts);
    Divide(a, b, result);
    return result;
}

TVec operator / (TConstRefVec v, TElt s)
{
    TVec result(v.elts);
    Divide(v, s, result);
    return result;
}

TVec operator * (TElt s, TConstRefVec v)
{
    TVec result(v.elts);
    Multiply(v, s, result);
    return result;
}

TVec abs(TConstRefVec v)
{
    TVec result(v.elts);
    for (int i = 0, n = v.elts; i < n; i++)
        result[i] = abs(v[i]);
    return result;
}

TVec clamped(TConstRefVec v, TElt fuzz)
{
    TVec result(v);
    Clamp(result, fuzz);
    return result;
}

// SliceVec Arithmetic Operators

TVec operator + (TConstSliceVec a, TConstSliceVec b)
{
    VL_ASSERT_MSG(a.elts == b.elts || b.elts == VL_REPEAT, "(Vec::+) Vector sizes don't match");

    TVec result(a.elts);

    for (int i = 0, n = a.elts; i < n; i++)
        result[i] = a[i] + b[i];

    return result;
}

TVec operator - (TConstSliceVec a, TConstSliceVec b)
{
    VL_ASSERT_MSG(a.elts == b.elts || b.elts == VL_REPEAT, "(Vec::-) Vector sizes don't match");

    TVec result(a.elts);

    for (int i = 0, n = a.elts; i < n; i++)
        result[i] = a[i] - b[i];

    return result;
}

TVec operator - (TConstSliceVec v)
{
    TVec result(v.elts);

    for (int i = 0, n = v.elts; i < n; i++)
        result[i] = - v[i];

    return result;
}

TVec operator * (TConstSliceVec a, TConstSliceVec b)
{
    VL_ASSERT_MSG(a.elts == b.elts || b.elts == VL_REPEAT, "(Vec::*) Vector sizes don't match");

    TVec result(a.elts);

    for (int i = 0, n = a.elts; i < n; i++)
        result[i] = a[i] * b[i];

    return result;
}

TVec operator * (TConstSliceVec v, TElt s)
{
    TVec result(v.elts);

    for (int i = 0, n = v.elts; i < n; i++)
        result[i] = v[i] * s;

    return result;
}

TVec operator / (TConstSliceVec a, TConstSliceVec b)
{
    VL_ASSERT_MSG(a.elts == b.elts || b.elts == VL_REPEAT, "(Vec::/) Vector sizes don't match");

    TVec result(a.elts);

    for (int i = 0, n = a.elts; i < n; i++)
        result[i] = a[i] / b[i];

    return result;
}

TVec operator / (TConstSliceVec v, TElt s)
{
    TVec result(v.elts);

    for (int i = 0, n = v.elts; i < n; i++)
        result[i] = v[i] / s;

    return result;
}

TVec operator * (TElt s, TConstSliceVec v)
{
    TVec result(v.elts);

    for (int i = 0, n = v.elts; i < n; i++)
        result[i] = v[i] * s;

    return result;
}

#ifndef VL_NO_REAL
TVec norm(TConstSliceVec v)
{
    VL_ASSERT_MSG(TElt(vl_0) < sqrlen(v), "normalising length-zero vector");
    return v / len(v);
}

TVec norm_safe(TConstSliceVec v)
{
    return v / (len(v) + TElt(1e-8));
}
#endif

TVec abs(TConstSliceVec v)
{
    TVec result(v.elts);
    for (int i = 0, n = v.elts; i < n; i++)
        result[i] = abs(v[i]);
    return result;
}

TVec clamped(TConstSliceVec v, TElt fuzz)
{
    TVec result(v);
    Clamp(result, fuzz);
    return result;
}
