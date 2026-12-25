/*
    File:       VecRef.hpp

    Function:   Defines a generic vector reference.

    Copyright:  Andrew Willmott
 */

#ifndef VL_VEC_REF_H
#define VL_VEC_REF_H

#include "VecSlice.hpp"


// --- RefVec Classes ---------------------------------------------------------

class TConstRefVec
// Reference to a constant vector -- use this rather than const Vec&
{
public:
    VL_VECN_TYPE(TElt);

    // Constructors
                    TConstRefVec();
                    TConstRefVec(int n, const TElt data[]); // Initialise reference to 'data'
    template<int N> TConstRefVec(const TElt (&array)[N]);   // Convenience C array wrapper

#ifdef VL_VEC2_H
    TConstRefVec(const TVec2& v);   // Vec234 interop
    TConstRefVec(const TVec3& v);
    TConstRefVec(const TVec4& v);
#endif

    operator TConstSliceVec() const;

    // Accessor methods
    int         Elts() const;                 // Element count
    const TElt& operator [] (int i) const;    // Indexing by element

    const TElt* Ref() const;                  // Return pointer to data
    bool        IsNull() const;               // True if we've not been initialised

    // Updating
    void        ReferTo(TConstRefVec v);      // Replace current reference with 'v'

    // Data
    const TElt* data;
    int         elts;

    // Prevent assignment
    void operator = (TConstRefVec) = delete;
};


class TRefVec
// Reference to a writable vector -- use this rather than Vec& or Vec*
{
public:
    VL_VECN_TYPE(TElt);

    // Constructors
                       TRefVec();
                       TRefVec(int n, TElt data[]);   // Initialise reference to 'data'
    template<int ELTS> TRefVec(TElt (&array)[ELTS]);  // Convenience C array wrapper

#ifdef VL_VEC2_H
    TRefVec(TVec2& v);  // Vec234 interop
    TRefVec(TVec3& v);
    TRefVec(TVec4& v);
#endif

    operator TConstRefVec() const;
    operator TSliceVec() const;

    // Accessor methods
    int            Elts() const;                 // Element count
    TElt&          operator [] (int i) const;    // Indexing by element

    TElt*          Ref() const;                  // Return pointer to data
    bool           IsNull() const;               // True if we've not been initialised

    // Assignment operators
    const TRefVec& operator =  (const TRefVec& v) const; // Necessary to avoid default shallow copy behaviour
    const TRefVec& operator =  (TConstRefVec   v) const; // Assign from a vector ref
    const TRefVec& operator =  (TConstSliceVec v) const; // Assign from a vector slice

#ifdef VL_VEC2_H
    const TRefVec& operator =  (const TVec2& v) const;
    const TRefVec& operator =  (const TVec3& v) const;
    const TRefVec& operator =  (const TVec4& v) const;
#endif

    const TRefVec& operator =  (VLBlock     b) const;    // Set all elements to b
    const TRefVec& operator =  (VLAxis      a) const;    // Set to given axis vector
    const TRefVec& operator =  (VLMinusAxis a) const;    // Set to given -ve axis vector

    template<class T, VL_V_DIM> const TRefVec& operator = (const T& v) const;

    // In-Place operators
    const TRefVec& operator += (TConstRefVec v) const;
    const TRefVec& operator -= (TConstRefVec v) const;
    const TRefVec& operator *= (TConstRefVec v) const;
    const TRefVec& operator /= (TConstRefVec v) const;
    const TRefVec& operator *= (TElt s) const;
    const TRefVec& operator /= (TElt s) const;

    // Vector initialisers
    void           MakeZero() const;
    void           MakeUnit(int i, TElt k = vl_one) const;
    void           MakeBlock(TElt k = vl_one) const;

    // Updating
    void           ReferTo(TRefVec v);  // Replace current reference with 'v'

    // Data
    TElt*          data;
    int            elts;
};

// --- RefVec Comparison Operators --------------------------------------------

bool    operator == (TConstRefVec a, TConstRefVec b);  // All a_i == b_i?
bool    operator != (TConstRefVec a, TConstRefVec b);  // Any a_i != b_i?
bool    operator <  (TConstRefVec a, TConstRefVec b);  // All a_i <  b_i?
bool    operator >  (TConstRefVec a, TConstRefVec b);  // All a_i >  b_i?
bool    operator <= (TConstRefVec a, TConstRefVec b);  // All a_i <= b_i?
bool    operator >= (TConstRefVec a, TConstRefVec b);  // All a_i >= b_i?

bool    same_size(TConstRefVec a, TConstRefVec b);     // True if vectors have same size
bool    can_alias(TConstRefVec a, TConstRefVec b);     // True if vectors can reference the same memory
bool    same_or_disjoint(TConstRefVec a, TConstRefVec b); // True if vectors are identical or don't overlap: required between inputs and outputs of element-wise ops

// --- RefVec Arithmetic Operators --------------------------------------------

TConstRefVec operator + (TConstRefVec v);

TElt    dot      (TConstRefVec a, TConstRefVec b); // v . a
TElt    sqrlen   (TConstRefVec v);                 // v . v
TElt    sum      (TConstRefVec v);                 // ∑ v_i
#ifndef VL_NO_REAL
TElt    len      (TConstRefVec v);                 // || v ||
#endif

// Arbitrary per-element function application. E.g., sin(v) = transformed(v, std::sin)
void transform  (     TRefVec v, TElt op(TElt));        // Applies 'op' to each element of v
TElt reduced    (TConstRefVec v, TElt op(TElt, TElt));  // Returns op(a, b) applied in turn to each element of v

// --- Sub-vector functions ---------------------------------------------------

TConstRefVec  sub  (TConstRefVec v, int start, int n);  // Return sub vector of 'n' elements located at 'start'
TConstRefVec  first(TConstRefVec v, int n);             // Return first 'n' elements
TConstRefVec  last (TConstRefVec v, int n);             // Return last 'n' elements

TRefVec       sub  (TRefVec      v, int start, int n);  // Return sub vector of 'n' elements located at 'start'
TRefVec       first(TRefVec      v, int n);             // Return first 'n' elements
TRefVec       last (TRefVec      v, int n);             // Return last 'n' elements

// See SliceVec.hpp for further functions, e.g., reverse()

// --- RefVec Functions -------------------------------------------------------

// These are for low-level use, they are guaranteed not to allocate memory, but
// you are responsible for ensuring sizes are correct and aliasing won't cause issues.
// (F(a, b a) is okay, but inputs that partially overlap outputs will cause issues.)
void Add          (TConstRefVec a, TConstRefVec b, TRefVec result);
void Subtract     (TConstRefVec a, TConstRefVec b, TRefVec result);
void Multiply     (TConstRefVec a, TConstRefVec b, TRefVec result);
void Divide       (TConstRefVec a, TConstRefVec b, TRefVec result);

void Negate       (TConstRefVec v, TRefVec result);
void Multiply     (TConstRefVec v, TElt s, TRefVec result);
void MultiplyAccum(TConstRefVec v, TElt s, TRefVec result);
void Divide       (TConstRefVec v, TElt s, TRefVec result);

TElt Sum          (TConstRefVec v);
TElt InnerProduct (TConstRefVec a, TConstRefVec b);
#ifndef VL_NO_REAL
void Normalize    (TConstRefVec v, TRefVec result);
void NormalizeSafe(TConstRefVec v, TRefVec result);
#endif

void Absolute     (TConstRefVec v, TRefVec result);
void Clamp        (TRefVec v, TElt eps = TElt(1e-7));  // Clamp |elt| < eps to zero
int  Compare      (TConstRefVec a, TConstRefVec b);    // Lexicographic compare: -1/0/+1 = less/equal/greater. Note: </> operators are strict element-wise compare, this is for e.g. sorting.


// --- RefVec Inlines ---------------------------------------------------------

// TConstRefVec

inline TConstRefVec::TConstRefVec() : data(0), elts(0)
{
}

inline TConstRefVec::TConstRefVec(int n, const TElt d[]) :
    data(d), elts(n)
{
}

template<int ELTS> inline TConstRefVec::TConstRefVec(const TElt (&array)[ELTS]) :
    data(array), elts(ELTS)
{
}

#ifdef VL_VEC2_H
inline TConstRefVec::TConstRefVec(const TVec2& v) : data(v.Ref()), elts(v.Elts())
{
}

inline TConstRefVec::TConstRefVec(const TVec3& v) : data(v.Ref()), elts(v.Elts())
{
}

inline TConstRefVec::TConstRefVec(const TVec4& v) : data(v.Ref()), elts(v.Elts())
{
}
#endif

inline TConstRefVec::operator TConstSliceVec() const
{
    return TConstSliceVec(elts, 1, data);
}
inline int TConstRefVec::Elts() const
{
    return elts;
}

inline const TElt& TConstRefVec::operator [] (int i) const
{
    VL_INDEX_MSG(i, elts, "(Vec::[i]) index out of range");

    return data[i];
}

inline const TElt* TConstRefVec::Ref() const
{
    return data;
}

inline bool TConstRefVec::IsNull() const
{
    return data == 0;
}

inline void TConstRefVec::ReferTo(TConstRefVec v)
{
    data = v.data;
    elts = v.elts;
}


// TRefVec

inline TRefVec::TRefVec() : data(0), elts(0)
{
}

inline TRefVec::TRefVec(int n, TElt d[]) :
    data(d), elts(n)
{
}

template<int ELTS> inline TRefVec::TRefVec(TElt (&array)[ELTS]) :
    data(array), elts(ELTS)
{
}

#ifdef VL_VEC2_H
inline TRefVec::TRefVec(TVec2& v) : data(v.Ref()), elts(v.Elts())
{
}

inline TRefVec::TRefVec(TVec3& v) : data(v.Ref()), elts(v.Elts())
{
}

inline TRefVec::TRefVec(TVec4& v) : data(v.Ref()), elts(v.Elts())
{
}
#endif

inline TRefVec::operator TConstRefVec() const
{
    return (TConstRefVec&) *this;
}

inline TRefVec::operator TSliceVec() const
{
    return TSliceVec(elts, 1, data);
}
inline int TRefVec::Elts() const
{
    return elts;
}

inline TElt& TRefVec::operator [] (int i) const
{
    VL_INDEX_MSG(i, elts, "(Vec::[i]) index out of range");

    return data[i];
}

inline TElt* TRefVec::Ref() const
{
    return data;
}

inline bool TRefVec::IsNull() const
{
    return data == 0;
}

// Assignment operators

#ifdef VL_VEC2_H
inline const TRefVec& TRefVec::operator = (const TVec2& v) const
{
    return *this = TConstRefVec(v);
}

inline const TRefVec& TRefVec::operator = (const TVec3& v) const
{
    return *this = TConstRefVec(v);
}

inline const TRefVec& TRefVec::operator = (const TVec4& v) const
{
    return *this = TConstRefVec(v);
}
#endif
inline const TRefVec& TRefVec::operator = (VLBlock k) const
{
    MakeBlock(TElt(k));
    return *this;
}

inline const TRefVec& TRefVec::operator = (VLAxis a) const
{
    MakeUnit(a);
    return *this;
}

inline const TRefVec& TRefVec::operator = (VLMinusAxis a) const
{
    MakeUnit(a, vl_minus_one);
    return *this;
}

template<class T, class U> inline const TRefVec& TRefVec::operator = (const T& v) const
{
    VL_ASSERT_MSG(v.Elts() == elts || v.Elts() == VL_REPEAT, "(Vec::=) Vector sizes don't match");

    for (int i = 0, n = elts; i < n; i++)
        data[i] = TElt(v[i]);

    return *this;
}

inline void TRefVec::ReferTo(TRefVec v)
{
    data = v.data;
    elts = v.elts;
}

// Comparison Operators

inline bool operator != (TConstRefVec a, TConstRefVec b)
{
    return !(a == b);
}

inline bool same_size(TConstRefVec a, TConstRefVec b)
{
    return a.elts == b.elts;
}

inline bool can_alias(TConstRefVec a, TConstRefVec b)
{
    if (a.elts == 0 || b.elts == 0)
        return false;

    return a.data < b.data + b.elts && b.data < a.data + a.elts;
}

inline bool same_or_disjoint(TConstRefVec a, TConstRefVec b)
{
    return (a.data == b.data && a.elts == b.elts) || !can_alias(a, b);
}

// Arithmetic Operators

inline TConstRefVec operator + (TConstRefVec v)
{
    return v;
}

inline TElt sum(TConstRefVec v)
{
    return Sum(v);
}

inline TElt dot(TConstRefVec a, TConstRefVec b)
{
    return InnerProduct(a, b);
}

inline TElt sqrlen(TConstRefVec v)
{
    return InnerProduct(v, v);
}

#ifndef VL_NO_REAL
inline TElt len(TConstRefVec v)
{
    return sqrt(InnerProduct(v, v));
}
#endif

inline void transform(TRefVec v, TElt f(TElt))
{
    for (int i = 0; i < v.elts; i++)
        v.data[i] = f(v.data[i]);
}

inline TElt reduced(TConstRefVec v, TElt f(TElt, TElt))
{
    TElt result = v.data[0];
    for (int i = 1; i < v.elts; i++)
        result = f(result, v.data[i]);
    return result;
}

inline TElt reduced(TConstRefVec v, TElt f(TElt, TElt), TElt pre(TElt))
{
    TElt result = pre(v.data[0]);
    for (int i = 1; i < v.elts; i++)
        result = f(result, pre(v.data[i]));
    return result;
}

// Sub-vector functions

inline TConstRefVec sub(TConstRefVec v, int start, int length)
{
    VL_ASSERT_MSG(start >= 0 && length >= 0 && start + length <= v.elts, "(sub(Vec)) illegal subset of vector");

    return TConstRefVec(length, v.data + start);
}

inline TConstRefVec first(TConstRefVec v, int length)
{
    VL_ASSERT_MSG(length >= 0 && length <= v.elts, "(first(Vec)) illegal subset of vector");

    return TConstRefVec(length, v.data);
}

inline TConstRefVec last(TConstRefVec v, int length)
{
    VL_ASSERT_MSG(length >= 0 && length <= v.elts, "(last(Vec)) illegal subset of vector");

    return TConstRefVec(length, v.data + v.elts - length);
}

inline TRefVec sub(TRefVec v, int start, int length)
{
    VL_ASSERT_MSG(start >= 0 && length >= 0 && start + length <= v.elts, "(sub(Vec)) illegal subset of vector");

    return TRefVec(length, v.data + start);
}

inline TRefVec first(TRefVec v, int length)
{
    VL_ASSERT_MSG(length >= 0 && length <= v.elts, "(first(Vec)) illegal subset of vector");

    return TRefVec(length, v.data);
}

inline TRefVec last(TRefVec v, int length)
{
    VL_ASSERT_MSG(length >= 0 && length <= v.elts, "(last(Vec)) illegal subset of vector");

    return TRefVec(length, v.data + v.elts - length);
}

// Ranged for

inline TElt const* begin(TConstRefVec v) { return v.data; }
inline TElt const* end  (TConstRefVec v) { return v.data + v.elts; }
inline TElt*       begin(     TRefVec v) { return v.data; }
inline TElt*       end  (     TRefVec v) { return v.data + v.elts; }

// Interop

#include "Ops.hpp"

inline TConstSliceVec gen(TConstRefVec v) { return TConstSliceVec(v); }
inline      TSliceVec gen(     TRefVec v) { return      TSliceVec(v); }

VL_OPS_INTEROP1(TSliceVec, TConstRefVec, TSliceVec, TConstSliceVec)
VL_OPS_INTEROP1(TRefVec, TConstSliceVec, TSliceVec, TConstSliceVec)

#ifdef VL_VEC2_H
    inline TConstRefVec gen(const TVec2& v) { return TConstRefVec(v); }
    inline      TRefVec gen(      TVec2& v) { return      TRefVec(v); }
    inline TConstRefVec gen(const TVec3& v) { return TConstRefVec(v); }
    inline      TRefVec gen(      TVec3& v) { return      TRefVec(v); }
    inline TConstRefVec gen(const TVec4& v) { return TConstRefVec(v); }
    inline      TRefVec gen(      TVec4& v) { return      TRefVec(v); }

    VL_OPS_INTEROP1(TVec2&,  TConstRefVec, TRefVec, TConstRefVec)
    VL_OPS_INTEROP1(TVec3&,  TConstRefVec, TRefVec, TConstRefVec)
    VL_OPS_INTEROP1(TVec4&,  TConstRefVec, TRefVec, TConstRefVec)
    VL_OPS_INTEROP1(TVec2&,  TConstSliceVec, TRefVec, TConstSliceVec)
    VL_OPS_INTEROP1(TVec3&,  TConstSliceVec, TRefVec, TConstSliceVec)
    VL_OPS_INTEROP1(TVec4&,  TConstSliceVec, TRefVec, TConstSliceVec)
#endif

#endif
