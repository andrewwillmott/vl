/*
    File:       VolSlice.cpp

    Function:   Implements VolSlice.hpp

    Copyright:  Andrew Willmott
*/


#include "VL/VolSlice.hpp"

#include "VL/Vol.hpp"


// --- SliceVol Assignment Operators ------------------------------------------

const TSliceVol& TSliceVol::operator = (const TSliceVol& v) const
{
    VL_ASSERT_MSG(slices == v.slices || v.slices == VL_REPEAT, "(SliceVol::=) Volume slices don't match");

    for (int i = 0; i < slices; i++)
        (*this)[i] = v[i];

    return *this;
}

const TSliceVol& TSliceVol::operator = (TConstSliceVol v) const
{
    VL_ASSERT_MSG(slices == v.slices || v.slices == VL_REPEAT, "(SliceVol::=) Volume slices don't match");

    for (int i = 0; i < slices; i++)
        (*this)[i] = v[i];

    return *this;
}

const TSliceVol& TSliceVol::operator = (TRefVol v) const
{
    return operator=(TConstSliceVol(TConstRefVol(v)));
}

const TSliceVol& TSliceVol::operator = (TConstRefVol v) const
{
    return operator=(TConstSliceVol(v));
}

// --- SliceVol In-Place Operators --------------------------------------------

const TSliceVol& TSliceVol::operator += (TConstSliceVol v) const
{
    if (v.slices == VL_REPEAT) v.slices = slices;
    if (v.rows   == VL_REPEAT) v.rows   = rows;
    if (v.cols   == VL_REPEAT) v.cols   = cols;

    Add(*this, v, *this);
    return *this;
}

const TSliceVol& TSliceVol::operator -= (TConstSliceVol v) const
{
    if (v.slices == VL_REPEAT) v.slices = slices;
    if (v.rows   == VL_REPEAT) v.rows   = rows;
    if (v.cols   == VL_REPEAT) v.cols   = cols;

    Subtract(*this, v, *this);
    return *this;
}

const TSliceVol& TSliceVol::operator *= (TConstSliceVol v) const
{
    if (v.slices == VL_REPEAT) v.slices = slices;
    if (v.rows   == VL_REPEAT) v.rows   = rows;
    if (v.cols   == VL_REPEAT) v.cols   = cols;

    Multiply(*this, v, *this);
    return *this;
}

const TSliceVol& TSliceVol::operator /= (TConstSliceVol v) const
{
    if (v.slices == VL_REPEAT) v.slices = slices;
    if (v.rows   == VL_REPEAT) v.rows   = rows;
    if (v.cols   == VL_REPEAT) v.cols   = cols;

    Divide(*this, v, *this);
    return *this;
}

const TSliceVol& TSliceVol::operator *= (TElt s) const
{
    Multiply(*this, s, *this);
    return *this;
}

const TSliceVol& TSliceVol::operator /= (TElt s) const
{
    Divide(*this, s, *this);
    return *this;
}

// --- SliceVol Volume initialisers -------------------------------------------

void TSliceVol::MakeZero() const
{
    for (int i = 0; i < slices; i++)
        (*this)[i].MakeBlock(vl_0);
}

void TSliceVol::MakeBlock(TElt k) const
{
    for (int i = 0; i < slices; i++)
        (*this)[i].MakeBlock(k);
}

// --- SliceVol Comparison Operators ------------------------------------------

bool operator == (TConstSliceVol a, TConstSliceVol b)
{
    VL_ASSERT_MSG(compatible(a, b), "(SliceVol::==) Volume dimensions don't match");

    for (int i = 0, slices = repeat_slices(a, b); i < slices; i++)
        if (a[i] != b[i])
            return false;

    return true;
}

bool operator <  (TConstSliceVol a, TConstSliceVol b)
{
    VL_ASSERT_MSG(compatible(a, b), "(SliceVol::<) Volume dimensions don't match");

    for (int i = 0, slices = repeat_slices(a, b); i < slices; i++)
        if (!(a[i] < b[i]))
            return false;

    return true;
}

bool operator >  (TConstSliceVol a, TConstSliceVol b)
{
    VL_ASSERT_MSG(compatible(a, b), "(SliceVol::>) Volume dimensions don't match");

    for (int i = 0, slices = repeat_slices(a, b); i < slices; i++)
        if (!(a[i] > b[i]))
            return false;

    return true;
}

bool operator <= (TConstSliceVol a, TConstSliceVol b)
{
    VL_ASSERT_MSG(compatible(a, b), "(SliceVol::<=) Volume dimensions don't match");

    for (int i = 0, slices = repeat_slices(a, b); i < slices; i++)
        if (!(a[i] <= b[i]))
            return false;

    return true;
}

bool operator >= (TConstSliceVol a, TConstSliceVol b)
{
    VL_ASSERT_MSG(compatible(a, b), "(SliceVol::>=) Volume dimensions don't match");

    for (int i = 0, slices = repeat_slices(a, b); i < slices; i++)
        if (!(a[i] >= b[i]))
            return false;

    return true;
}

bool can_alias(TConstSliceVol a, TConstSliceVol b)
{
    if (a.IsNull() || b.IsNull())
        return false;

    int aSliceExt = (a.slices - 1) * a.sspan;
    int aRowExt   = (a.rows   - 1) * a.rspan;
    int aColExt   = (a.cols   - 1) * a.cspan;
    int bSliceExt = (b.slices - 1) * b.sspan;
    int bRowExt   = (b.rows   - 1) * b.rspan;
    int bColExt   = (b.cols   - 1) * b.cspan;

    const TElt* aStart = a.data + (aSliceExt < 0 ? aSliceExt : 0) + (aRowExt < 0 ? aRowExt : 0) + (aColExt < 0 ? aColExt : 0);
    const TElt* aEnd   = a.data + (aSliceExt > 0 ? aSliceExt : 0) + (aRowExt > 0 ? aRowExt : 0) + (aColExt > 0 ? aColExt : 0) + 1;
    const TElt* bStart = b.data + (bSliceExt < 0 ? bSliceExt : 0) + (bRowExt < 0 ? bRowExt : 0) + (bColExt < 0 ? bColExt : 0);
    const TElt* bEnd   = b.data + (bSliceExt > 0 ? bSliceExt : 0) + (bRowExt > 0 ? bRowExt : 0) + (bColExt > 0 ? bColExt : 0) + 1;

    if (aStart >= bEnd || bStart >= aEnd)
        return false;

    // The raw memory ranges overlap. Use a GCD filter to rule out interleaving:
    // any shared element requires (b.data - a.data) to be reachable as a linear
    // combination of the six strides, which is only possible if gcd of all
    // strides divides the offset.
    int strideGCD = GCD(GCD(GCD(a.sspan, a.rspan), GCD(a.cspan, b.sspan)), GCD(b.rspan, b.cspan));

    if (strideGCD > 1)
    {
        int offset = (int)(b.data - a.data);

        if (offset % strideGCD != 0)
            return false;
    }

    return true;
}

// --- SliceVol Arithmetic Operators ------------------------------------------

void transform(TSliceVol v, TElt f(TElt))
{
    for (int i = 0; i < v.slices; i++)
        transform(v[i], f);
}

TElt reduced(TConstSliceVol v, TElt f(TElt, TElt))
{
    if (v.slices == 0)
        return TElt(vl_0);

    TElt result = reduced(v[0], f);

    for (int i = 1; i < v.slices; i++)
        result = f(result, reduced(v[i], f));

    return result;
}

TElt reduced(TConstSliceVol v, TElt f(TElt, TElt), TElt pre(TElt))
{
    if (v.slices == 0)
        return TElt(vl_0);

    TElt result = reduced(v[0], f, pre);

    for (int i = 1; i < v.slices; i++)
        result = f(result, reduced(v[i], f, pre));

    return result;
}


// --- Sub functions: SliceVol ------------------------------------------------

// TConstSliceVol

TConstSliceVol sub(TConstSliceVol v, int i, int j, int k, int slices, int rows, int cols)
{
    VL_ASSERT_MSG(i >= 0 && slices >= 0 && i + slices <= v.slices, "(sub(SliceVol)) illegal subset of volume");
    VL_ASSERT_MSG(j >= 0 && rows   >= 0 && j + rows   <= v.rows  , "(sub(SliceVol)) illegal subset of volume");
    VL_ASSERT_MSG(k >= 0 && cols   >= 0 && k + cols   <= v.cols  , "(sub(SliceVol)) illegal subset of volume");

    return TConstSliceVol(slices, rows, cols, v.sspan, v.rspan, v.cspan, v.data
            + i * v.sspan + j * v.rspan + k * v.cspan);
}

TConstSliceVol first(TConstSliceVol v, int slices, int rows, int cols)
{
    VL_ASSERT_MSG(slices >= 0 && slices <= v.slices, "(first(SliceVol)) illegal subset of volume");
    VL_ASSERT_MSG(rows   >= 0 && rows   <= v.rows  , "(first(SliceVol)) illegal subset of volume");
    VL_ASSERT_MSG(cols   >= 0 && cols   <= v.cols  , "(first(SliceVol)) illegal subset of volume");

    return TConstSliceVol(slices, rows, cols, v.sspan, v.rspan, v.cspan, v.data);
}

TConstSliceVol last(TConstSliceVol v, int slices, int rows, int cols)
{
    VL_ASSERT_MSG(slices >= 0 && slices <= v.slices, "(last(SliceVol)) illegal subset of volume");
    VL_ASSERT_MSG(rows   >= 0 && rows   <= v.rows  , "(last(SliceVol)) illegal subset of volume");
    VL_ASSERT_MSG(cols   >= 0 && cols   <= v.cols  , "(last(SliceVol)) illegal subset of volume");

    return TConstSliceVol(slices, rows, cols, v.sspan, v.rspan, v.cspan, v.data
            + (v.slices - slices) * v.sspan + (v.rows - rows) * v.rspan + (v.cols - cols) * v.cspan);
}

TConstSliceVec slice(TConstSliceVol v, int j, int k)
{
    VL_RANGE_MSG(j, 0, v.rows, "(slice(SliceVol)) illegal row index");
    VL_RANGE_MSG(k, 0, v.cols, "(slice(SliceVol)) illegal col index");

    return TConstSliceVec(v.slices, v.sspan, v.data + j * v.rspan + k * v.cspan);
}

TConstSliceVec row(TConstSliceVol v, int i, int j)
{
    VL_RANGE_MSG(i, 0, v.slices, "(row(SliceVol)) illegal slice index");
    VL_RANGE_MSG(j, 0, v.rows  , "(row(SliceVol)) illegal row index");

    return TConstSliceVec(v.cols, v.cspan, v.data + i * v.sspan + j * v.rspan);
}

TConstSliceVec col(TConstSliceVol v, int i, int k)
{
    VL_RANGE_MSG(i, 0, v.slices, "(col(SliceVol)) illegal slice index");
    VL_RANGE_MSG(k, 0, v.cols  , "(col(SliceVol)) illegal col index");

    return TConstSliceVec(v.rows, v.rspan, v.data + i * v.sspan + k * v.cspan);
}

TConstSliceMat slice_x(TConstSliceVol v, int k)
{
    VL_RANGE_MSG(k, 0, v.cols, "(slice_x(SliceVol)) illegal col index");

    return TConstSliceMat(v.rows, v.slices, v.rspan, v.sspan, v.data + k * v.cspan);
}

TConstSliceMat slice_y(TConstSliceVol v, int j)
{
    VL_RANGE_MSG(j, 0, v.rows, "(slice_y(SliceVol)) illegal row index");

    return TConstSliceMat(v.cols, v.slices, v.cspan, v.sspan, v.data + j * v.rspan);
}

TConstSliceMat slice_z(TConstSliceVol v, int i)
{
    VL_RANGE_MSG(i, 0, v.slices, "(slice_z(SliceVol)) illegal slice index");

    return TConstSliceMat(v.rows, v.cols, v.rspan, v.cspan, v.data + i * v.sspan);
}

TConstSliceVol repeat(const TElt& elt, int slices, int rows, int cols)
{
    return TConstSliceVol(slices, rows, cols, 0, 0, 0, &elt);
}

TConstSliceVol repeat(TConstSliceVec v, int slices, int rows)
{
    return TConstSliceVol(slices, rows, v.elts, 0, 0, v.span, v.data);
}

TConstSliceVol repeat(TConstSliceMat m, int slices)
{
    return TConstSliceVol(slices, m.rows, m.cols, 0, m.rspan, m.cspan, m.data);
}


// TSliceVol

TSliceVol sub(TSliceVol v, int i, int j, int k, int slices, int rows, int cols)
{
    VL_ASSERT_MSG(i >= 0 && slices >= 0 && i + slices <= v.slices, "(sub(SliceVol)) illegal subset of volume");
    VL_ASSERT_MSG(j >= 0 && rows   >= 0 && j + rows   <= v.rows  , "(sub(SliceVol)) illegal subset of volume");
    VL_ASSERT_MSG(k >= 0 && cols   >= 0 && k + cols   <= v.cols  , "(sub(SliceVol)) illegal subset of volume");

    return TSliceVol(slices, rows, cols, v.sspan, v.rspan, v.cspan, v.data
            + i * v.sspan + j * v.rspan + k * v.cspan);
}

TSliceVol first(TSliceVol v, int slices, int rows, int cols)
{
    VL_ASSERT_MSG(slices >= 0 && slices <= v.slices, "(first(SliceVol)) illegal subset of volume");
    VL_ASSERT_MSG(rows   >= 0 && rows   <= v.rows  , "(first(SliceVol)) illegal subset of volume");
    VL_ASSERT_MSG(cols   >= 0 && cols   <= v.cols  , "(first(SliceVol)) illegal subset of volume");

    return TSliceVol(slices, rows, cols, v.sspan, v.rspan, v.cspan, v.data);
}

TSliceVol last(TSliceVol v, int slices, int rows, int cols)
{
    VL_ASSERT_MSG(slices >= 0 && slices <= v.slices, "(last(SliceVol)) illegal subset of volume");
    VL_ASSERT_MSG(rows   >= 0 && rows   <= v.rows  , "(last(SliceVol)) illegal subset of volume");
    VL_ASSERT_MSG(cols   >= 0 && cols   <= v.cols  , "(last(SliceVol)) illegal subset of volume");

    return TSliceVol(slices, rows, cols, v.sspan, v.rspan, v.cspan, v.data
            + (v.slices - slices) * v.sspan + (v.rows - rows) * v.rspan + (v.cols - cols) * v.cspan);
}

TSliceVec slice(TSliceVol v, int j, int k)
{
    VL_RANGE_MSG(j, 0, v.rows, "(slice(SliceVol)) illegal row index");
    VL_RANGE_MSG(k, 0, v.cols, "(slice(SliceVol)) illegal col index");

    return TSliceVec(v.slices, v.sspan, v.data + j * v.rspan + k * v.cspan);
}

TSliceVec row(TSliceVol v, int i, int j)
{
    VL_RANGE_MSG(i, 0, v.slices, "(row(SliceVol)) illegal slice index");
    VL_RANGE_MSG(j, 0, v.rows  , "(row(SliceVol)) illegal row index");

    return TSliceVec(v.cols, v.cspan, v.data + i * v.sspan + j * v.rspan);
}

TSliceVec col(TSliceVol v, int i, int k)
{
    VL_RANGE_MSG(i, 0, v.slices, "(col(SliceVol)) illegal slice index");
    VL_RANGE_MSG(k, 0, v.cols  , "(col(SliceVol)) illegal col index");

    return TSliceVec(v.rows, v.rspan, v.data + i * v.sspan + k * v.cspan);
}

TSliceMat slice_x(TSliceVol v, int k)
{
    VL_RANGE_MSG(k, 0, v.cols, "(slice_x(SliceVol)) illegal col index");

    return TSliceMat(v.rows, v.slices, v.rspan, v.sspan, v.data + k * v.cspan);
}

TSliceMat slice_y(TSliceVol v, int j)
{
    VL_RANGE_MSG(j, 0, v.rows, "(slice_y(SliceVol)) illegal row index");

    return TSliceMat(v.cols, v.slices, v.cspan, v.sspan, v.data + j * v.rspan);
}

TSliceMat slice_z(TSliceVol v, int i)
{
    VL_RANGE_MSG(i, 0, v.slices, "(slice_z(SliceVol)) illegal slice index");

    return TSliceMat(v.rows, v.cols, v.rspan, v.cspan, v.data + i * v.sspan);
}

TConstSliceVol repeat(TSliceVec v, int slices, int rows)
{
    return TConstSliceVol(slices, rows, v.elts, 0, 0, v.span, v.data);
}

TConstSliceVol repeat(TSliceMat m, int slices)
{
    return TConstSliceVol(slices, m.rows, m.cols, 0, m.rspan, m.cspan, m.data);
}

// --- SliceVol Functions -----------------------------------------------------

void Add(TConstSliceVol a, TConstSliceVol b, TSliceVol r)
{
    VL_ASSERT_MSG(same_size(a, b), "(SliceVol::+) Volume dimensions don't match");
    VL_ASSERT_MSG(same_size(a, r), "(SliceVol::+) Volume dimensions don't match");

    for (int i = 0, n = r.slices; i < n; i++)
        Add(a[i], b[i], r[i]);
}

void Subtract(TConstSliceVol a, TConstSliceVol b, TSliceVol r)
{
    VL_ASSERT_MSG(same_size(a, b), "(SliceVol::-) Volume dimensions don't match");
    VL_ASSERT_MSG(same_size(a, r), "(SliceVol::-) Volume dimensions don't match");

    for (int i = 0, n = r.slices; i < n; i++)
        Subtract(a[i], b[i], r[i]);
}

void Multiply(TConstSliceVol a, TConstSliceVol b, TSliceVol r)
{
    VL_ASSERT_MSG(same_size(a, b), "(SliceVol::*) Volume dimensions don't match");
    VL_ASSERT_MSG(same_size(a, r), "(SliceVol::*) Volume dimensions don't match");

    for (int i = 0, n = r.slices; i < n; i++)
        HadamardProduct(a[i], b[i], r[i]);
}

void Divide(TConstSliceVol a, TConstSliceVol b, TSliceVol r)
{
    VL_ASSERT_MSG(same_size(a, b), "(SliceVol::/) Volume dimensions don't match");
    VL_ASSERT_MSG(same_size(a, r), "(SliceVol::/) Volume dimensions don't match");

    for (int i = 0, n = r.slices; i < n; i++)
        Divide(a[i], b[i], r[i]);
}

void Negate(TConstSliceVol v, TSliceVol r)
{
    VL_ASSERT_MSG(same_size(v, r), "(SliceVol::-) Volume dimensions don't match");

    for (int i = 0, n = r.slices; i < n; i++)
        Negate(v[i], r[i]);
}

void Multiply(TConstSliceVol v, TElt s, TSliceVol r)
{
    VL_ASSERT_MSG(same_size(v, r), "(SliceVol::*s) Volume dimensions don't match");

    for (int i = 0, n = r.slices; i < n; i++)
        Multiply(v[i], s, r[i]);
}

void MultiplyAccum(TConstSliceVol v, TElt s, TSliceVol r)
{
    VL_ASSERT_MSG(same_size(v, r), "(SliceVol::*s) Volume dimensions don't match");

    for (int i = 0, n = r.slices; i < n; i++)
        MultiplyAccum(v[i], s, r[i]);
}

void Divide(TConstSliceVol v, TElt s, TSliceVol r)
{
    VL_ASSERT_MSG(same_size(v, r), "(SliceVol::/s) Volume dimensions don't match");

    for (int i = 0, n = r.slices; i < n; i++)
        Divide(v[i], s, r[i]);
}

TElt Sum(TConstSliceVol v)
{
    VL_ASSERT_MSG(v.slices != VL_REPEAT, "(SliceVol::sum) volume has no slice count");

    TElt result = vl_0;

    for (int i = 0, n = v.slices; i < n; i++)
        result += Sum(v[i]);

    return result;
}

TElt InnerProduct(TConstSliceVol a, TConstSliceVol b)
{
    VL_ASSERT_MSG(same_size(a, b), "(SliceVol::iprod) Volume dimensions don't match");

    TElt result = vl_0;

    for (int i = 0, n = a.slices; i < n; i++)
        result += InnerProduct(a[i], b[i]);

    return result;
}

void OuterProduct(TConstSliceVec a, TConstSliceVec b, TConstSliceVec c, TSliceVol r)
{
    VL_ASSERT_MSG(r.slices == a.elts, "(SliceVol::oprod) Volume dimensions don't match");
    VL_ASSERT_MSG(r.rows   == b.elts, "(SliceVol::oprod) Volume dimensions don't match");
    VL_ASSERT_MSG(r.cols   == c.elts, "(SliceVol::oprod) Volume dimensions don't match");

    for (int i = 0, ni = a.elts; i < ni; i++)
        for (int j = 0, nj = b.elts; j < nj; j++)
            Multiply(c, a[i] * b[j], row(r, i, j));
}

void HadamardProduct(TConstSliceVol a, TConstSliceVol b, TSliceVol r)
{
    VL_ASSERT_MSG(same_size(a, b), "(SliceVol::hprod) Volume dimensions don't match");
    VL_ASSERT_MSG(same_size(a, r), "(SliceVol::hprod) Volume dimensions don't match");

    for (int i = 0, n = r.slices; i < n; i++)
        HadamardProduct(a[i], b[i], r[i]);
}

void Absolute(TConstSliceVol v, TSliceVol r)
{
    VL_ASSERT_MSG(same_size(v, r), "(SliceVol::abs) Volume dimensions don't match");

    for (int i = 0, n = r.slices; i < n; i++)
        Absolute(v[i], r[i]);
}

void Clamp(TSliceVol v, TElt fuzz)
{
    for (int i = 0, n = v.slices; i < n; i++)
        Clamp(v[i], fuzz);
}

int Compare(TConstSliceVol a, TConstSliceVol b)
{
    VL_ASSERT_MSG(compatible(a, b), "(SliceVol::Compare) Volume dimensions don't match");

    for (int i = 0, slices = repeat_slices(a, b); i < slices; i++)
    {
        int c = Compare(a[i], b[i]);
        if (c != 0)
            return c;
    }

    return 0;
}
