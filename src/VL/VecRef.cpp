/*
    File:       VecRef.cpp

    Function:   Implements VecRef.hpp

    Copyright:  Andrew Willmott
*/


#include "VL/VecRef.hpp"


// --- RefVec Assignment Operators --------------------------------------------

const TRefVec& TRefVec::operator = (const TRefVec& v) const
{
    VL_ASSERT_MSG(elts == v.elts, "(RefVec::=) Vector sizes don't match");

    for (int i = 0, n = elts; i < n; i++)
        data[i] = v.data[i];

    return *this;
}

const TRefVec& TRefVec::operator = (TConstRefVec v) const
{
    VL_ASSERT_MSG(elts == v.elts, "(RefVec::=) Vector sizes don't match");

    for (int i = 0, n = elts; i < n; i++)
        data[i] = v.data[i];

    return *this;
}

const TRefVec& TRefVec::operator = (TConstSliceVec v) const
{
    VL_ASSERT_MSG(elts == v.elts, "(RefVec::=) Vector sizes don't match");

    for (int i = 0, n = elts; i < n; i++)
        data[i] = v[i];

    return *this;
}

// --- RefVec In-Place Operators ----------------------------------------------

const TRefVec& TRefVec::operator += (TConstRefVec v) const
{
    Add(*this, v, *this);
    return *this;
}

const TRefVec& TRefVec::operator -= (TConstRefVec v) const
{
    Subtract(*this, v, *this);
    return *this;
}

const TRefVec& TRefVec::operator *= (TConstRefVec v) const
{
    Multiply(*this, v, *this);
    return *this;
}

const TRefVec& TRefVec::operator /= (TConstRefVec v) const
{
    Divide(*this, v, *this);
    return *this;
}

const TRefVec& TRefVec::operator *= (TElt s) const
{
    Multiply(*this, s, *this);
    return *this;
}

const TRefVec& TRefVec::operator /= (TElt s) const
{
    Divide(*this, s, *this);
    return *this;
}

// --- RefVec Vector initialisers ---------------------------------------------

void TRefVec::MakeZero() const
{
    for (int i = 0, n = elts; i < n; i++)
        data[i] = vl_0;
}

void TRefVec::MakeUnit(int axis, TElt k) const
{
    MakeZero();
    data[axis] = k;
}

void TRefVec::MakeBlock(TElt k) const
{
    for (int i = 0, n = elts; i < n; i++)
        data[i] = k;
}

// --- RefVec Comparison Operators --------------------------------------------

bool operator == (TConstRefVec a, TConstRefVec b)
{
    VL_ASSERT_MSG(a.elts == b.elts, "(RefVec::==) Vector sizes don't match");

    for (int i = 0, n = a.elts; i < n; i++)
        if (a.data[i] != b.data[i])
            return false;

    return true;
}

bool operator < (TConstRefVec a, TConstRefVec b)
{
    VL_ASSERT_MSG(a.elts == b.elts, "(RefVec::<) Vector sizes don't match");

    for (int i = 0, n = a.elts; i < n; i++)
        if (!(a.data[i] < b.data[i]))
            return false;

    return true;
}

bool operator > (TConstRefVec a, TConstRefVec b)
{
    VL_ASSERT_MSG(a.elts == b.elts, "(RefVec::<) Vector sizes don't match");

    for (int i = 0, n = a.elts; i < n; i++)
        if (!(a.data[i] > b.data[i]))
            return false;

    return true;
}

bool operator <= (TConstRefVec a, TConstRefVec b)
{
    VL_ASSERT_MSG(a.elts == b.elts, "(RefVec::<=) Vector sizes don't match");

    for (int i = 0, n = a.elts; i < n; i++)
        if (!(a.data[i] <= b.data[i]))
            return false;

    return true;
}

bool operator >= (TConstRefVec a, TConstRefVec b)
{
    VL_ASSERT_MSG(a.elts == b.elts, "(RefVec::>=) Vector sizes don't match");

    for (int i = 0, n = a.elts; i < n; i++)
        if (!(a.data[i] >= b.data[i]))
            return false;

    return true;
}

// --- RefVec Functions -------------------------------------------------------

// VL_IVDEP loop hint: Placed before an element-wise loop to tell the compiler
// there are no dependencies between iterations. This allows vectorisation
// without a runtime overlap check, which clang/msvc otherwise fail when
// output == input
#if defined(__clang__)
    #define VL_IVDEP _Pragma("clang loop vectorize(assume_safety)")
#elif defined(__GNUC__)
    #define VL_IVDEP _Pragma("GCC ivdep")
#elif defined(_MSC_VER)
    #define VL_IVDEP __pragma(loop(ivdep))
#else
    #define VL_IVDEP
#endif

// These require that 'result' either is the same as each input or doesn't
// overlap it at all, which is what lets VL_IVDEP vectorise them without a
// runtime overlap check.

void Add(TConstRefVec a, TConstRefVec b, TRefVec result)
{
    VL_ASSERT_MSG(a.elts == result.elts, "(RefVec::+) Vector sizes don't match");
    VL_ASSERT_MSG(b.elts == result.elts, "(RefVec::+) Vector sizes don't match");
    VL_ASSERT_MSG(same_or_disjoint(result, a), "(RefVec::+) result partially overlaps a");
    VL_ASSERT_MSG(same_or_disjoint(result, b), "(RefVec::+) result partially overlaps b");

    VL_IVDEP
    for (int i = 0, n = a.elts; i < n; i++)
        result.data[i] = a.data[i] + b.data[i];
}

void Subtract(TConstRefVec a, TConstRefVec b, TRefVec result)
{
    VL_ASSERT_MSG(a.elts == result.elts, "(RefVec::-) Vector sizes don't match");
    VL_ASSERT_MSG(b.elts == result.elts, "(RefVec::-) Vector sizes don't match");
    VL_ASSERT_MSG(same_or_disjoint(result, a), "(RefVec::-) result partially overlaps a");
    VL_ASSERT_MSG(same_or_disjoint(result, b), "(RefVec::-) result partially overlaps b");

    VL_IVDEP
    for (int i = 0, n = a.elts; i < n; i++)
        result.data[i] = a.data[i] - b.data[i];
}

void Negate(TConstRefVec v, TRefVec result)
{
    VL_ASSERT_MSG(v.elts == result.elts, "(RefVec::-) Vector sizes don't match");
    VL_ASSERT_MSG(same_or_disjoint(result, v), "(RefVec::-) result partially overlaps v");

    VL_IVDEP
    for (int i = 0, n = v.elts; i < n; i++)
        result.data[i] = - v.data[i];
}

void Multiply(TConstRefVec a, TConstRefVec b, TRefVec result)
{
    VL_ASSERT_MSG(a.elts == result.elts, "(RefVec::*) Vector sizes don't match");
    VL_ASSERT_MSG(b.elts == result.elts, "(RefVec::*) Vector sizes don't match");
    VL_ASSERT_MSG(same_or_disjoint(result, a), "(RefVec::*) result partially overlaps a");
    VL_ASSERT_MSG(same_or_disjoint(result, b), "(RefVec::*) result partially overlaps b");

    VL_IVDEP
    for (int i = 0, n = a.elts; i < n; i++)
        result.data[i] = a.data[i] * b.data[i];
}

void Multiply(TConstRefVec v, TElt s, TRefVec result)
{
    VL_ASSERT_MSG(v.elts == result.elts, "(RefVec::*) Vector sizes don't match");
    VL_ASSERT_MSG(same_or_disjoint(result, v), "(RefVec::*) result partially overlaps v");

    VL_IVDEP
    for (int i = 0, n = v.elts; i < n; i++)
        result.data[i] = v.data[i] * s;
}

void MultiplyAccum(TConstRefVec v, const TElt s, TRefVec result)
{
    VL_ASSERT_MSG(v.elts == result.elts, "(RefVec::MultiplyAccum) Vector sizes don't match");
    VL_ASSERT_MSG(same_or_disjoint(result, v), "(RefVec::MultiplyAccum) result partially overlaps v");

    VL_IVDEP
    for (int i = 0, n = v.elts; i < n; i++)
        result.data[i] += s * v.data[i];
}

void Divide(TConstRefVec a, TConstRefVec b, TRefVec result)
{
    VL_ASSERT_MSG(a.elts == result.elts, "(RefVec::/) Vector sizes don't match");
    VL_ASSERT_MSG(b.elts == result.elts, "(RefVec::/) Vector sizes don't match");
    VL_ASSERT_MSG(same_or_disjoint(result, a), "(RefVec::/) result partially overlaps a");
    VL_ASSERT_MSG(same_or_disjoint(result, b), "(RefVec::/) result partially overlaps b");

    VL_IVDEP
    for (int i = 0, n = a.elts; i < n; i++)
        result.data[i] = a.data[i] / b.data[i];
}

void Divide(TConstRefVec v, TElt s, TRefVec result)
{
    VL_ASSERT_MSG(v.elts == result.elts, "(RefVec::/) Vector sizes don't match");
    VL_ASSERT_MSG(same_or_disjoint(result, v), "(RefVec::/) result partially overlaps v");

    VL_IVDEP
    for (int i = 0, n = v.elts; i < n; i++)
        result.data[i] = v.data[i] / s;
}

// InnerProduct (dot) and Sum keep several independent running totals for longer
// vectors. A single total makes every add wait on the previous one, and
// compilers won't vectorise a floating-point sum without fast-math, as that
// reorders the adds. Separate totals give a fixed, explicit order that can be
// vectorised as-is. 16 totals is the smallest count MSVC x64 turns into packed
// SIMD; below 32 elements, the setup and final combine cost more than they
// save.

TElt Sum(TConstRefVec v)
{
    const int kNumSums = 16;
    const int kMinElts = 32;

    const TElt* vd = v.data;
    int n = v.elts;

    if (n < kMinElts)
    {
        TElt result = TElt(vl_0);

        for (int i = 0; i < n; i++)
            result += vd[i];

        return result;
    }

    TElt sums[kNumSums];

    for (int k = 0; k < kNumSums; k++)
        sums[k] = TElt(vl_0);

    int i = 0;

    for (; i + kNumSums <= n; i += kNumSums)
        for (int k = 0; k < kNumSums; k++)
            sums[k] += vd[i + k];

    for (; i < n; i++)
        sums[0] += vd[i];

    // Combine pairwise
    for (int width = kNumSums / 2; width > 0; width /= 2)
        for (int k = 0; k < width; k++)
            sums[k] += sums[k + width];

    return sums[0];
}

TElt InnerProduct(TConstRefVec a, TConstRefVec b)
{
    VL_ASSERT_MSG(a.elts == b.elts, "(RefVec::iprod) Vector sizes don't match");

    const int kNumSums = 16;
    const int kMinElts = 32;

    const TElt* ad = a.data;
    const TElt* bd = b.data;
    int n = a.elts;

    if (n < kMinElts)
    {
        TElt result = TElt(vl_zero);

        for (int i = 0; i < n; i++)
            result += ad[i] * bd[i];

        return result;
    }

    TElt sums[kNumSums];

    for (int k = 0; k < kNumSums; k++)
        sums[k] = TElt(vl_zero);

    int i = 0;

    for (; i + kNumSums <= n; i += kNumSums)
        for (int k = 0; k < kNumSums; k++)
            sums[k] += ad[i + k] * bd[i + k];

    for (; i < n; i++)
        sums[0] += ad[i] * bd[i];

    // Combine pairwise
    for (int width = kNumSums / 2; width > 0; width /= 2)
        for (int k = 0; k < width; k++)
            sums[k] += sums[k + width];

    return sums[0];
}

#ifndef VL_NO_REAL
void Normalize(TConstRefVec v, TRefVec result)
{
    Divide(v, len(v), result);
}

void NormalizeSafe(TConstRefVec v, TRefVec result)
{
    Divide(v, len(v) + TElt(1e-8), result);
}
#endif

void Absolute(TConstRefVec v, TRefVec result)
{
    VL_ASSERT_MSG(v.elts == result.elts, "(RefVec::abs) Vector sizes don't match");
    VL_ASSERT_MSG(same_or_disjoint(result, v), "(RefVec::abs) result partially overlaps v");

    VL_IVDEP
    for (int i = 0, n = v.elts; i < n; i++)
        result.data[i] = abs(v.data[i]);  // AAA
}

void Clamp(TRefVec v, TElt fuzz)
{
    for (int i = 0, n = v.elts; i < n; i++)
        if (len(v.data[i]) < fuzz)
            v.data[i] = vl_zero;
}

int Compare(TConstRefVec a, TConstRefVec b)
{
    VL_ASSERT_MSG(same_size(a, b), "(RefVec::Compare) Vector sizes don't match");

    for (int i = 0, n = a.elts; i < n; i++)
    {
        if (a.data[i] < b.data[i])
            return -1;
        if (b.data[i] < a.data[i])
            return +1;
    }

    return 0;
}
