/*
    File:       Vec.hpp

    Function:   Defines a generic resizeable vector

    Copyright:  Andrew Willmott
 */

#ifndef VL_VEC_H
#define VL_VEC_H

#include "VecRef.hpp"

VL_NS_END
#include <initializer_list>
#include <stdarg.h>
VL_NS_BEGIN


// --- Vec Classes ------------------------------------------------------------

class TVec : public TRefVec
// RefVec with associated storage
{
public:
    // Constructors
    TVec();                             // Null vector: no space allocated
    TVec(const TVec& v);                // Copy constructor
    TVec(TVec&& v);                     // Move constructor

    explicit TVec(int n);               // Uninitialised vector
    TVec(int n, double elt0, ...);      // Vec(3, 1.1, 2.0, 3.4)
    TVec(int n, int elt0, ...);         // Vec(3, 1, 2, 3)
    TVec(std::initializer_list<TElt>);  // Vec(1.1, 2.0, 3.4)

    TVec(int n, VLBlock k);             // VLBlock vector (vl_0, vl_1 ...)
    TVec(int n, VLAxis a);              // Unit vector (vl_x, vl_y, ...)
    TVec(int n, VLMinusAxis a);         // -ve unit vector (vl_minus_x, vl_minus_y, ...)

    explicit TVec(TConstRefVec m);
    explicit TVec(TConstSliceVec m);

    template<class T, VL_V_DIM> explicit TVec(const T& v);

   ~TVec();

    // Accessor methods
    const TElt& operator [] (int i) const;  // Indexing by element
          TElt& operator [] (int i);        // Indexing by element

    // Assignment operators
    TVec&   operator = (const TVec& v);
    TVec&   operator = (TVec&& v);

    using TRefVec::operator =;

    // Sizing
    void    SetSize(int n);             // (Re)size the vector, data will be uninitialised
    void    SetSize(TConstRefVec v);    // Set to same size as 'v'
    void    SetSize(TConstSliceVec v);  // Set to same size as 'v'

    void    MakeNull();               // Make this a null (unallocated) vector
    bool    IsNull() const;           // Returns true if this is a null vector
};


class TConstVec : public TConstRefVec
// ConstRefVec with associated storage. Use in place of 'const Vec'.
{
public:
    // Constructors
    TConstVec(const TConstVec& v);       // Copy constructor
    TConstVec(TConstVec&& v);            // Move constuctor

    TConstVec(int n, double elt0, ...);      // Vec(3, 1.1, 2.0, 3.4)
    TConstVec(std::initializer_list<TElt>);  // Vec(1.1, 2.0, 3.4)

    TConstVec(int n, VLBlock k);             // VLBlock vector (vl_0, vl_1 ...)
    TConstVec(int n, VLAxis a);              // Unit vector (vl_x, vl_y, ...)
    TConstVec(int n, VLMinusAxis a);         // -ve unit vector (vl_minus_x, vl_minus_y, ...)

    explicit TConstVec(TConstRefVec v);
    explicit TConstVec(TConstSliceVec v);

    template<class T, VL_V_DIM> explicit TConstVec(const T& v);

   ~TConstVec();

    // Accessor methods
    using TConstRefVec::operator [];
};

// --- Vec Arithmetic Operators -----------------------------------------------

// Ref

TVec    operator + (TConstRefVec a, TConstRefVec b);
TVec    operator - (TConstRefVec a, TConstRefVec b);
TVec    operator * (TConstRefVec a, TConstRefVec b);
TVec    operator / (TConstRefVec a, TConstRefVec b);

TVec    operator - (TConstRefVec v);
TVec    operator * (TConstRefVec v, TElt s);
TVec    operator * (TElt s, TConstRefVec v);
TVec    operator / (TConstRefVec v, TElt s);

#ifndef VL_NO_REAL
TVec    norm     (TConstRefVec v);                 // v / || v ||
TVec    norm_safe(TConstRefVec v);                 // v / || v ||, handles || v || = 0
#endif
TVec    abs      (TConstRefVec v);                 // | v_i |
TVec    clamped  (TConstRefVec v, TElt eps = TElt(1e-7));  // Clamp each entry |v_i| < eps to 0.

// Arbitrary per-element function application. E.g., sin(v) = transformed(v, std::sin)
TVec transformed(TConstRefVec v, TElt op(TElt));        // Returns 'v with 'op' applied to each element

// Slice

TVec    operator + (TConstSliceVec a, TConstSliceVec b);
TVec    operator - (TConstSliceVec a, TConstSliceVec b);
TVec    operator * (TConstSliceVec a, TConstSliceVec b);
TVec    operator / (TConstSliceVec a, TConstSliceVec b);

TVec    operator - (TConstSliceVec v);
TVec    operator * (TConstSliceVec v, TElt s);
TVec    operator * (TElt s, TConstSliceVec v);
TVec    operator / (TConstSliceVec v, TElt s);

#ifndef VL_NO_REAL
TVec    norm     (TConstSliceVec v);                   // v / || v ||
TVec    norm_safe(TConstSliceVec v);                   // v / || v ||, handles || v || = 0
#endif
TVec    abs      (TConstSliceVec v);                   // | v_i |
TVec    clamped  (TConstSliceVec v, TElt eps = TElt(1e-7));  // Clamp each entry |v_i| < eps to 0.

TVec transformed(TConstSliceVec v, TElt op(TElt));     // Returns 'v with 'op' applied to each element


// --- Vec Inlines ------------------------------------------------------------

// TVec

inline TVec::TVec() : TRefVec(0, 0)
{
}

inline TVec::TVec(int n) : TRefVec(n, n > 0 ? VL_NEW TElt[n] : nullptr)
{
    VL_ASSERT_MSG(n >= 0,"(Vec) illegal vector size");
}

inline TVec::TVec(int n, VLBlock k) : TRefVec(n, n > 0 ? VL_NEW TElt[n] : nullptr)
{
    VL_ASSERT_MSG(n >= 0,"(Vec) illegal vector size");
    MakeBlock(TElt(k));
}

inline TVec::TVec(int n, VLAxis a) : TRefVec(n, n > 0 ? VL_NEW TElt[n] : nullptr)
{
    VL_ASSERT_MSG(n >= 0,"(Vec) illegal vector size");
    MakeUnit(a);
}

inline TVec::TVec(int n, VLMinusAxis a) : TRefVec(n, n > 0 ? VL_NEW TElt[n] : nullptr)
{
    VL_ASSERT_MSG(n >= 0,"(Vec) illegal vector size");
    MakeUnit(a, vl_minus_one);
}

template<class T, class U> inline TVec::TVec(const T& v) : TRefVec(v.Elts(), VL_NEW TElt[v.Elts()])
{
    VL_ASSERT_MSG(data != 0, "(Vec) Out of memory");

    for (int i = 0; i < v.Elts(); i++)
        (*this)[i] = TElt(v[i]);
}

inline TVec::~TVec()
{
    VL_DELETE[] data;
    data = 0;
}

inline const TElt& TVec::operator [] (int i) const
{
    VL_INDEX_MSG(i, elts, "(Vec::[i]) index out of range");
    return data[i];
}

inline TElt& TVec::operator [] (int i)
{
    VL_INDEX_MSG(i, elts, "(Vec::[i]) index out of range");
    return data[i];
}

inline void TVec::SetSize(TConstRefVec v)
{
    SetSize(v.elts);
}

inline void TVec::SetSize(TConstSliceVec v)
{
    SetSize(v.elts);
}

inline void TVec::MakeNull()
{
    VL_DELETE[] data;
    data = 0;
    elts = 0;
}

inline bool TVec::IsNull() const
{
    return elts == 0;
}

// TConstVec

inline TConstVec::TConstVec(int n, VLBlock k) : TConstRefVec(n, VL_NEW TElt[n])
{
    VL_ASSERT_MSG(n > 0,"(ConstVec) illegal vector size");

    TRefVec& self = (TRefVec&) *this;
    self.MakeBlock(TElt(k));
}

inline TConstVec::TConstVec(int n, VLAxis a) : TConstRefVec(n, VL_NEW TElt[n])
{
    VL_ASSERT_MSG(n > 0,"(ConstVec) illegal vector size");

    TRefVec& self = (TRefVec&) *this;
    self.MakeUnit(a);
}

inline TConstVec::TConstVec(int n, VLMinusAxis a) : TConstRefVec(n, VL_NEW TElt[n])
{
    VL_ASSERT_MSG(n > 0,"(ConstVec) illegal vector size");

    TRefVec& self = (TRefVec&) *this;
    self.MakeUnit(a, vl_minus_one);
}

template<class T, class U> inline TConstVec::TConstVec(const T& v) : TConstRefVec(v.Elts(), VL_NEW TElt[v.Elts()])
{
    VL_ASSERT_MSG(data != 0, "(ConstVec) Out of memory");

    TRefVec& self = (TRefVec&) *this;
    for (int i = 0, n = elts; i < n; i++)
        self[i] = TElt(v[i]);
}

inline TConstVec::~TConstVec()
{
    VL_DELETE[] data;
    data = 0;
}

// Arithmetic Operators

#ifndef VL_NO_REAL

inline TVec norm(TConstRefVec v)
{
    VL_ASSERT_MSG(TElt(vl_0) < sqrlen(v), "normalising length-zero vector");
    TVec result(v.elts);
    Normalize(v, result);
    return result;
}

inline TVec norm_safe(TConstRefVec v)
{
    TVec result(v.elts);
    NormalizeSafe(v, result);
    return result;
}

#endif

inline TVec transformed(TConstRefVec v, TElt f(TElt))
{
    TVec result(v.elts);
    for (int i = 0; i < v.elts; i++)
        result[i] = f(v.data[i]);
    return result;
}

inline TVec transformed(TConstSliceVec v, TElt f(TElt))
{
    TVec result(v.elts);
    for (int i = 0; i < v.elts; i++)
        result[i] = f(v.data[i * v.span]);
    return result;
}

// Interop

#include "Ops.hpp"

VL_OPS(TVec, TConstRefVec)
VL_OPS(TVec, TConstSliceVec)

#define VEC_INTEROP2(R, A, B) \
    inline TElt dot     (A a, B b)     { return dot((A) a, (A) b); } \
    inline TElt dot     (B a, A b)     { return dot((A) a, (A) b); } \

VL_OPS_INTEROP2(TVec, TConstSliceVec, TConstRefVec)
VEC_INTEROP2(TVec, TConstSliceVec, TConstRefVec)

#undef VEC_INTEROP2

#endif
