/*
    File:       Vol.hpp

    Function:   Defines a generic resizeable volume, defined as a stack of matrices.

    Copyright:  Andrew Willmott
 */

#ifndef VL_VOL_H
#define VL_VOL_H

#include "VolRef.hpp"
#include "Mat.hpp"


// --- Vol Classes ------------------------------------------------------------

class TVol : public TRefVol
// RefVol with associated storage
{
public:
    typedef TVec Vec;
    typedef TMat Mat;

    // Constructors
    TVol();                                           // Null volume: no space allocated
    TVol(const TVol& v);                              // Copy constructor
    TVol(TVol&& v);                                   // Move constructor

    TVol(int slices, int rows, int cols);             // Uninitialised volume
    TVol(std::initializer_list<TMat>);                // Vol({slice_m0, slice_m1, ...})

    TVol(int slices, int rows, int cols, VLBlock k);  // block volume k

    explicit TVol(TConstRefVol v);
    explicit TVol(TConstSliceVol v);

    template<class T, VL_L_DIM> explicit TVol(const T& v);

    ~TVol();

    // Accessor methods
    TConstRefMat operator [] (int i) const;               // Indexing by slice
    TRefMat      operator [] (int i);                     // Indexing by slice
    const TElt&  operator () (int i, int j, int k) const; // Indexing by element
          TElt&  operator () (int i, int j, int k);       // Indexing by element

    // Assignment operators
    TVol&        operator = (const TVol& v);
    TVol&        operator = (TVol&& v);

    using TRefVol::operator =;

    // Sizing
    void    SetSize(int slices, int rows, int cols); // (Re)size the volume, data will be uninitialised
    void    SetSize(TConstRefVol v);                 // Set to same size as 'v'
    void    SetSize(TConstSliceVol v);               // Set to same size as 'v'

    void    MakeNull();                  // Make this a null (unallocated) volume
    bool    IsNull() const;              // Returns true if this is a null volume
};


class TConstVol : public TConstRefVol
// ConstRefVol with associated storage. Use in place of 'const Vol'.
{
public:
    typedef TConstVec Vec;
    typedef TConstMat Mat;

    TConstVol(const TConstVol& v);                         // Copy constructor
    TConstVol(TConstVol&& v);                              // Move constructor

    TConstVol(std::initializer_list<TConstMat>);           // Vol({slice_m0, slice_m1, ...})

    TConstVol(int slices, int rows, int cols, VLBlock k);  // block volume k

    explicit TConstVol(TConstRefVol v);
    explicit TConstVol(TConstSliceVol v);

    template<class T, VL_L_DIM> explicit TConstVol(const T& v);

    ~TConstVol();

    // Accessor methods
    using TConstRefVol::operator [];
    using TConstRefVol::operator ();
};


// --- Vol Arithmetic Operators -----------------------------------------------

TVol    operator + (TConstRefVol a, TConstRefVol b);
TVol    operator - (TConstRefVol a, TConstRefVol b);
TVol    operator * (TConstRefVol a, TConstRefVol b);       // Component-wise multiply
TVol    operator / (TConstRefVol a, TConstRefVol b);       // Component-wise divide

TVol    operator - (TConstRefVol v);

TVol    operator * (TConstRefVol v, TElt s);
TVol    operator * (TElt s, TConstRefVol v);
TVol    operator / (TConstRefVol v, TElt s);

TVol    abs    (TConstRefVol v);                           // | v_i_j_k |
TVol    clamped(TConstRefVol v, TElt eps = TElt(1e-7));    // Clamp each entry |e| < eps to 0.
TVol    hprod  (TConstRefVol a, TConstRefVol b);           // Hadamard product: component-wise multiply of a and b
TVol    oprod  (TConstRefVec a, TConstRefVec b, TConstRefVec c);  // Outer product: a x b x c

// Arbitrary per-element function application. E.g., sin(v) = transformed(v, std::sin)
TVol    transformed(TConstRefVol v, TElt op(TElt));        // Returns 'v' with 'op' applied to each element

TVol    operator + (TConstSliceVol a, TConstSliceVol b);
TVol    operator - (TConstSliceVol a, TConstSliceVol b);
TVol    operator * (TConstSliceVol a, TConstSliceVol b);   // Component-wise multiply
TVol    operator / (TConstSliceVol a, TConstSliceVol b);   // Component-wise divide

TVol    operator - (TConstSliceVol v);

TVol    operator * (TConstSliceVol v, TElt s);
TVol    operator * (TElt s, TConstSliceVol v);
TVol    operator / (TConstSliceVol v, TElt s);

TVol    abs    (TConstSliceVol v);                         // | v_i_j_k |
TVol    clamped(TConstSliceVol v, TElt eps = TElt(1e-7));  // Clamp each entry |e| < eps to 0.
TVol    hprod  (TConstSliceVol a, TConstSliceVol b);       // Hadamard product: component-wise multiply of a and b
TVol    oprod  (TConstSliceVec a, TConstSliceVec b, TConstSliceVec c);  // Outer product: a x b x c

// Arbitrary per-element function application. E.g., sin(v) = transformed(v, std::sin)
TVol    transformed(TConstSliceVol v, TElt op(TElt));      // Returns 'v' with 'op' applied to each element


// --- Vol Inlines ------------------------------------------------------------

// TVol

inline TVol::TVol() : TRefVol(0, 0, 0, 0)
{
}

inline TVol::TVol(int s, int r, int c) : TRefVol(s, r, c, VL_NEW TElt[s * r * c])
{
    VL_ASSERT_MSG(slices > 0 && rows > 0 && cols > 0, "(Vol) illegal volume size");
}

inline TVol::TVol(int s, int r, int c, VLBlock k) : TRefVol(s, r, c, VL_NEW TElt[s * r * c])
{
    VL_ASSERT_MSG(slices > 0 && rows > 0 && cols > 0, "(Vol) illegal volume size");
    MakeBlock(TElt(k));
}

template<class T, class U> inline TVol::TVol(const T& v) : TRefVol(v.Slices(), v.Rows(), v.Cols(), VL_NEW TElt[v.Elts()])
{
    VL_ASSERT_MSG(data != 0, "(Vol) Out of memory");

    for (int i = 0; i < v.Slices(); i++)
        (*this)[i] = v[i];
}

inline TVol::~TVol()
{
    VL_DELETE[] data;
    data = 0;
}

inline TRefMat TVol::operator [] (int i)
{
    VL_INDEX_MSG(i, slices, "(Vol::[i]) i index out of range");

    return TRefMat(rows, cols, data + i * rows * cols);
}

inline TElt& TVol::operator () (int i, int j, int k)
{
    VL_INDEX_MSG(i, slices, "(Vol::(i,j,k)) i index out of range");
    VL_INDEX_MSG(j, rows,   "(Vol::(i,j,k)) j index out of range");
    VL_INDEX_MSG(k, cols,   "(Vol::(i,j,k)) k index out of range");

    return data[(i * rows + j) * cols + k];
}

inline TConstRefMat TVol::operator [] (int i) const
{
    VL_INDEX_MSG(i, slices, "(Vol::[i]) i index out of range");

    return TConstRefMat(rows, cols, data + i * rows * cols);
}

inline const TElt& TVol::operator () (int i, int j, int k) const
{
    VL_INDEX_MSG(i, slices, "(Vol::(i,j,k)) i index out of range");
    VL_INDEX_MSG(j, rows,   "(Vol::(i,j,k)) j index out of range");
    VL_INDEX_MSG(k, cols,   "(Vol::(i,j,k)) k index out of range");

    return data[(i * rows + j) * cols + k];
}

inline void TVol::SetSize(TConstRefVol v)
{
    SetSize(v.slices, v.rows, v.cols);
}

inline void TVol::SetSize(TConstSliceVol v)
{
    SetSize(v.slices, v.rows, v.cols);
}

inline void TVol::MakeNull()
{
    VL_DELETE[] data;
    data   = 0;
    cols   = 0;
    rows   = 0;
    slices = 0;
}

inline bool TVol::IsNull() const
{
    return cols == 0;
}

// TConstVol

inline TConstVol::TConstVol(int s, int r, int c, VLBlock k) : TConstRefVol(s, r, c, VL_NEW TElt[s * r * c])
{
    VL_ASSERT_MSG(slices > 0 && rows > 0 && cols > 0, "(ConstVol) illegal volume size");

    TRefVol& self = (TRefVol&) *this;
    self.MakeBlock(TElt(k));
}

template<class T, class U> inline TConstVol::TConstVol(const T& v) : TConstRefVol(v.Slices(), v.Rows(), v.Cols(), VL_NEW TElt[v.Elts()])
{
    VL_ASSERT_MSG(data != 0, "(ConstVol) Out of memory");

    TRefVol& self = (TRefVol&) *this;
    for (int i = 0; i < v.Slices(); i++)
        self[i] = v[i];
}

inline TConstVol::~TConstVol()
{
    VL_DELETE[] data;
    data = 0;
}

// Arithmetic Operators

inline TVol transformed(TConstRefVol v, TElt f(TElt))
{
    TVol result(v.slices, v.rows, v.cols);
    for (int i = 0, n = v.Elts(); i < n; i++)
        result.data[i] = f(v.data[i]);
    return result;
}

inline TVol transformed(TConstSliceVol v, TElt f(TElt))
{
    TVol result(v);
    for (int i = 0; i < v.slices; i++)
        transform(result[i], f);
    return result;
}

// Interop

#include "Ops.hpp"

VL_OPS(TVol, TConstRefVol)
VL_OPS(TVol, TConstSliceVol)

#define VOL_INTEROP2(R, A, B) \
    inline R hprod(A a, B b) { return hprod(a, (A) b); } \
    inline R hprod(B b, A a) { return hprod((A) b, a); } \

VL_OPS_INTEROP2(TVol, TConstSliceVol, TConstRefVol)
VOL_INTEROP2(TVol, TConstSliceVol, TConstRefVol)

#undef VOL_INTEROP2

#endif
