/*
    File:       VecSlice.hpp

    Function:   Defines a vector with a per-element stride, commonly used for
                representing sub-vectors of a dense matrix

    Copyright:  Andrew Willmott
 */

#ifndef VL_VEC_SLICE_H
#define VL_VEC_SLICE_H

class TConstRefVec;
class TRefVec;

// --- SliceVec Classes -------------------------------------------------------

class TConstSliceVec
// Slice of a constant vector
{
public:
    VL_VECN_TYPE(TElt);

    // Constructors
    TConstSliceVec();
    TConstSliceVec(int n, int span, const TElt data[]); // Initialise reference to 'data' with element stride of 'span'

    // Accessor methods
    int         Elts() const;                 // Element count
    const TElt& operator [] (int i) const;    // Indexing by element

    bool        IsNull() const;               // True if we've not been initialised

    // Updating
    void        ReferTo(TConstSliceVec v);    // Replace current reference with 'v'

    // Data
    const TElt* data;
    int         elts;
    int         span;

    // Prevent assignment
    void operator = (TConstSliceVec) = delete;
};

class TSliceVec
// Slice of a writable vector
{
public:
    VL_VECN_TYPE(TElt);

    // Constructors
    TSliceVec();
    TSliceVec(int n, int span, TElt data[]);

    operator TConstSliceVec() const;

    // Accessor methods
    int              Elts() const;                 // Element count
    TElt&            operator [] (int i) const;    // Indexing by element

    bool             IsNull() const;               // True if we've not been initialised

    // Assignment operators
    const TSliceVec& operator =  (const TSliceVec& v) const; // Necessary to avoid default shallow copy behaviour
    const TSliceVec& operator =  (TConstSliceVec v) const;   // Assign from a vector slice
    const TSliceVec& operator =  (TRefVec v) const;          // Assign from a vector ref
    const TSliceVec& operator =  (TConstRefVec v) const;     // Assign from a vector ref

#ifdef VL_VEC2_H
    const TSliceVec& operator =  (const TVec2& v) const;
    const TSliceVec& operator =  (const TVec3& v) const;
    const TSliceVec& operator =  (const TVec4& v) const;
#endif

    const TSliceVec& operator =  (VLBlock     b) const;      // Set all elements to b
    const TSliceVec& operator =  (VLAxis      a) const;      // Set to given axis vector
    const TSliceVec& operator =  (VLMinusAxis a) const;      // Set to given -ve axis vector

    template<class T, VL_V_DIM> const TSliceVec& operator = (const T& v) const;

    // In-Place operators
    const TSliceVec& operator += (TConstSliceVec b) const;
    const TSliceVec& operator -= (TConstSliceVec b) const;
    const TSliceVec& operator *= (TConstSliceVec b) const;
    const TSliceVec& operator /= (TConstSliceVec b) const;
    const TSliceVec& operator *= (TElt s) const;
    const TSliceVec& operator /= (TElt s) const;

    // Vector initialisers
    void             MakeZero() const;
    void             MakeUnit(int i, TElt k = vl_one) const;
    void             MakeBlock(TElt k = vl_one) const;

    // Updating
    void             ReferTo(TSliceVec v);  // Replace current reference with 'v'

    // Data
    TElt*            data;
    int              elts;
    int              span;
};

// --- SliceVec Comparison Operators ------------------------------------------

bool    operator == (TConstSliceVec a, TConstSliceVec b); // All a_i == b_i?
bool    operator != (TConstSliceVec a, TConstSliceVec b); // Any a_i != b_i?
bool    operator <  (TConstSliceVec a, TConstSliceVec b); // All a_i <  b_i?
bool    operator >  (TConstSliceVec a, TConstSliceVec b); // All a_i >  b_i?
bool    operator <= (TConstSliceVec a, TConstSliceVec b); // All a_i <= b_i?
bool    operator >= (TConstSliceVec a, TConstSliceVec b); // All a_i >= b_i?

bool    same_size(TConstSliceVec a, TConstSliceVec b);    // True if vectors have same size
bool    can_alias(TConstSliceVec a, TConstSliceVec b);    // True if vectors can reference the same memory. 'better' = slower check that can detect interleaving in some cases

bool    compatible (TConstSliceVec a, TConstSliceVec b);  // True if a and b have the same size, allowing for one of them to be VL_REPEAT
int     repeat_elts(TConstSliceVec a, TConstSliceVec b);  // Element count of whichever of a or b is not VL_REPEAT

// --- SliceVec Arithmetic Operators ------------------------------------------

TConstSliceVec operator + (TConstSliceVec v);

TElt    dot      (TConstSliceVec a, TConstSliceVec b); // v . a
TElt    sqrlen   (TConstSliceVec v);                   // v . v
TElt    sum      (TConstSliceVec v);                   // ∑ v_i
#ifndef VL_NO_REAL
TElt    len      (TConstSliceVec v);                   // || v ||
#endif

// Arbitrary per-element function application. E.g., sin(v) = transformed(v, std::sin)
void transform  (     TSliceVec v, TElt op(TElt));        // Applies 'op' to each element of v
TElt reduced    (TConstSliceVec v, TElt op(TElt, TElt));  // Returns op(a, b) applied in turn to each element of v

// --- Sub-vector functions ---------------------------------------------------

TConstSliceVec sub    (TConstSliceVec v, int start, int n);  // Return sub vector of 'n' elements located at 'start'
TConstSliceVec first  (TConstSliceVec v, int n);             // Return first 'n' elements
TConstSliceVec last   (TConstSliceVec v, int n);             // Return last 'n' elements
TConstSliceVec reverse(TConstSliceVec v);                    // Return reversed vector
TConstSliceVec repeat (const TElt& elt,  int n = VL_REPEAT); // Return 'elt' repeated 'n' times

TSliceVec      sub    (TSliceVec      v, int start, int n);  // Return sub vector of 'n' elements located at 'start'
TSliceVec      first  (TSliceVec      v, int n);             // Return first 'n' elements
TSliceVec      last   (TSliceVec      v, int n);             // Return last 'n' elements
TSliceVec      reverse(TSliceVec v);

// --- SliceVec Functions -----------------------------------------------------

// These are for low-level use, they are guaranteed not to allocate memory, but
// you are responsible for ensuring sizes are correct and aliasing won't cause issues.
// (F(a, b a) is okay, but inputs that partially overlap outputs will cause issues.)
void Add          (TConstSliceVec a, TConstSliceVec b, TSliceVec result);
void Subtract     (TConstSliceVec a, TConstSliceVec b, TSliceVec result);
void Multiply     (TConstSliceVec a, TConstSliceVec b, TSliceVec result);
void Divide       (TConstSliceVec a, TConstSliceVec b, TSliceVec result);

void Negate       (TConstSliceVec v, TSliceVec result);
void Multiply     (TConstSliceVec v, TElt s, TSliceVec result);
void MultiplyAccum(TConstSliceVec v, TElt s, TSliceVec result);
void Divide       (TConstSliceVec v, TElt s, TSliceVec result);

TElt Sum          (TConstSliceVec v);
TElt InnerProduct (TConstSliceVec a, TConstSliceVec b);
#ifndef VL_NO_REAL
void Normalize    (TConstSliceVec v, TSliceVec result);
void NormalizeSafe(TConstSliceVec v, TSliceVec result);
#endif

void Absolute     (TConstSliceVec v, TSliceVec result);
void Clamp        (TSliceVec v, TElt eps = TElt(1e-7));  // Clamp |elt| < eps to zero
int  Compare      (TConstSliceVec a, TConstSliceVec b);  // Lexicographic compare: -1/0/+1 = less/equal/greater. Note: </> operators are strict element-wise compare, this is for e.g. sorting.


// --- SliceVec Inlines -------------------------------------------------------

// TConstSliceVec

inline TConstSliceVec::TConstSliceVec() : data(0), elts(0), span(0)
{
}

inline TConstSliceVec::TConstSliceVec(int n, int s, const TElt d[]) :
    data(d), elts(n), span(s)
{
}
inline int TConstSliceVec::Elts() const
{
    return elts;
}

inline const TElt& TConstSliceVec::operator [] (int i) const
{
    VL_INDEX_MSG(i, elts, "(SliceVec::[i]) index out of range");

    return data[i * span];
}

inline bool TConstSliceVec::IsNull() const
{
    return data == 0;
}

inline void TConstSliceVec::ReferTo(TConstSliceVec v)
{
    data = v.data;
    elts = v.elts;
    span = v.span;
}


// TSliceVec

inline TSliceVec::TSliceVec() : data(0), elts(0), span(0)
{
}

inline TSliceVec::TSliceVec(int n, int s, TElt d[]) :
    data(d), elts(n), span(s)
{
}

inline TSliceVec::operator TConstSliceVec() const
{
    return (TConstSliceVec&) *this;
}
inline int TSliceVec::Elts() const
{
    return elts;
}

inline TElt& TSliceVec::operator [] (int i) const
{
    VL_INDEX_MSG(i, elts, "(SliceVec::[i]) index out of range");

    return data[i * span];
}

inline bool TSliceVec::IsNull() const
{
    return data == 0;
}

// Assignment operators

inline const TSliceVec& TSliceVec::operator = (VLBlock k) const
{
    MakeBlock(TElt(k));
    return *this;
}

inline const TSliceVec& TSliceVec::operator = (VLAxis a) const
{
    MakeUnit(a);
    return *this;
}

inline const TSliceVec& TSliceVec::operator = (VLMinusAxis a) const
{
    MakeUnit(a, vl_minus_one);
    return *this;
}

template<class T, class U> inline const TSliceVec& TSliceVec::operator = (const T& v) const
{
    VL_ASSERT_MSG(v.Elts() == elts || v.Elts() == VL_REPEAT, "(SliceVec::=) Vector sizes don't match");

    for (int i = 0, n = elts; i < n; i++)
        data[i * span] = TElt(v[i]);

    return *this;
}

inline void TSliceVec::ReferTo(TSliceVec v)
{
    data = v.data;
    elts = v.elts;
    span = v.span;
}
// Comparison Operators

inline bool operator != (TConstSliceVec a, TConstSliceVec b)
{
    return !(a == b);
}

inline bool same_size(TConstSliceVec a, TConstSliceVec b)
{
    return a.elts == b.elts;
}

inline bool compatible(TConstSliceVec a, TConstSliceVec b)
{
    if (a.elts == VL_REPEAT)
        return b.elts != VL_REPEAT;

    return a.elts == b.elts || b.elts == VL_REPEAT;
}

inline int repeat_elts(TConstSliceVec a, TConstSliceVec b)
{
    VL_ASSERT_MSG(a.elts != VL_REPEAT || b.elts != VL_REPEAT, "(SliceVec) both vectors are VL_REPEAT, no element count");

    return a.elts != VL_REPEAT ? a.elts : b.elts;
}

// Arithmetic Operators

inline TConstSliceVec operator + (TConstSliceVec v)
{
    return v;
}

inline TElt sum(TConstSliceVec v)
{
    return Sum(v);
}

inline TElt dot(TConstSliceVec a, TConstSliceVec b)
{
    return InnerProduct(a, b);
}

inline TElt sqrlen(TConstSliceVec v)
{
    return InnerProduct(v, v);
}

#ifndef VL_NO_REAL
inline TElt len(TConstSliceVec v)
{
    return sqrt(InnerProduct(v, v));
}
#endif

inline void transform(TSliceVec v, TElt f(TElt))
{
    for (int i = 0; i < v.elts; i++)
        v[i] = f(v[i]);
}

inline TElt reduced(TConstSliceVec v, TElt f(TElt, TElt))
{
    TElt result = v[0];
    for (int i = 1; i < v.elts; i++)
        result = f(result, v[i]);
    return result;
}

inline TElt reduced(TConstSliceVec v, TElt f(TElt, TElt), TElt pre(TElt))
{
    TElt result = pre(v[0]);
    for (int i = 1; i < v.elts; i++)
        result = f(result, pre(v[i]));
    return result;
}

// Sub-vector functions

inline TConstSliceVec sub(TConstSliceVec v, int start, int length)
{
    VL_ASSERT_MSG(start >= 0 && length >= 0 && start + length <= v.elts, "(sub(Vec)) illegal subset of vector");

    return TConstSliceVec(length, v.span, v.data + start * v.span);
}

inline TConstSliceVec first(TConstSliceVec v, int length)
{
    VL_ASSERT_MSG(length >= 0 && length <= v.elts, "(first(Vec)) illegal subset of vector");

    return TConstSliceVec(length, v.span, v.data);
}

inline TConstSliceVec last(TConstSliceVec v, int length)
{
    VL_ASSERT_MSG(length >= 0 && length <= v.elts, "(last(Vec)) illegal subset of vector");

    return TConstSliceVec(length, v.span, v.data + (v.elts - length) * v.span);
}

inline TConstSliceVec reverse(TConstSliceVec v)
{
    return TConstSliceVec(v.elts, -v.span, v.data + (v.elts - 1) * v.span);
}

inline TConstSliceVec repeat(const TElt& elt, int n)
{
    return TConstSliceVec(n, 0, &elt);
}

inline TSliceVec sub(TSliceVec v, int start, int length)
{
    VL_ASSERT_MSG(start >= 0 && length >= 0 && start + length <= v.elts, "(sub(Vec)) illegal subset of vector");

    return TSliceVec(length, v.span, v.data + start * v.span);
}

inline TSliceVec first(TSliceVec v, int length)
{
    VL_ASSERT_MSG(length >= 0 && length <= v.elts, "(first(Vec)) illegal subset of vector");

    return TSliceVec(length, v.span, v.data);
}

inline TSliceVec last(TSliceVec v, int length)
{
    VL_ASSERT_MSG(length >= 0 && length <= v.elts, "(last(Vec)) illegal subset of vector");

    return TSliceVec(length, v.span, v.data + (v.elts - length) * v.span);
}

inline TSliceVec reverse(TSliceVec v)
{
    return TSliceVec(v.elts, -v.span, v.data + (v.elts - 1) * v.span);
}

// Ranged for

#define TConstSliceIter VL_VS(ConstSliceIter)
#define TSliceIter VL_VS(SliceIter)

struct TConstSliceIter
{
    const TElt* data; int span;

    TConstSliceIter(const TElt* dataIn, int spanIn) : data(dataIn), span(spanIn) {}
    void         operator ++ () { data += span; }
    bool         operator != (const TConstSliceIter& other) const { return data != other.data; }
    const TElt&  operator *  () const { return *data; }
};

struct TSliceIter
{
    TElt* data; int span;

    TSliceIter(TElt* dataIn, int spanIn) : data(dataIn), span(spanIn) {}
    TElt&  operator *  () const { return *data; }
    void   operator ++ () { data += span; }
    bool   operator != (const TSliceIter& other) const { return data != other.data; }
};

inline TConstSliceIter begin(TConstSliceVec v) { return TConstSliceIter(v.data, v.span); }
inline TConstSliceIter end  (TConstSliceVec v) { return TConstSliceIter(v.data + v.elts * v.span, 0); }
inline      TSliceIter begin(     TSliceVec v) { return      TSliceIter(v.data, v.span); }
inline      TSliceIter end  (     TSliceVec v) { return      TSliceIter(v.data + v.elts * v.span, 0); }

#endif
