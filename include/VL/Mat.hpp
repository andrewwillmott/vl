/*
    File:       Mat.hpp

    Function:   Defines a generic resizeable matrix.

    Copyright:  Andrew Willmott
 */

#ifndef VL_MAT_H
#define VL_MAT_H

#include "MatRef.hpp"
#include "Vec.hpp"


// --- Mat Classes ------------------------------------------------------------

class TMat : public TRefMat
// RefMat with associated storage
{
public:
    typedef TVec Vec;

    // Constructors
    TMat();                                     // Null matrix: no space allocated
    TMat(const TMat& m);                        // Copy constructor
    TMat(TMat&& m);                             // Move constructor

    TMat(int rows, int cols);                   // Uninitialised rows x cols matrix
    TMat(int rows, int cols, double elt0, ...); // Mat(2, 2, 1.0, 2.0, 3.0, 4.0)
    TMat(int rows, int cols, int elt0, ...);    // Mat(2, 2, 1, 2, 3, 4)
    TMat(std::initializer_list<TVec>);          // Mat({row_v0, row_v1, ...})

    TMat(int rows, int cols, VLDiag  k);        // diagonal matrix k
    TMat(int rows, int cols, VLBlock k);        // block matrix k

    explicit TMat(TConstRefVec diagonal);       // diag(M) = diagonal
    explicit TMat(TConstRefMat m);
    explicit TMat(TConstSliceMat m);

    template<class T, VL_M_DIM> explicit TMat(const T& m);

    ~TMat();

    // Accessor methods
    TConstRefVec operator [] (int i) const;        // Indexing by row
    TRefVec      operator [] (int i);              // Indexing by row
    const TElt&  operator () (int i, int j) const; // Indexing by element
          TElt&  operator () (int i, int j);       // Indexing by element

    // Assignment operators
    TMat&         operator = (const TMat& m);
    TMat&         operator = (TMat&& m);

    using TRefMat::operator =;

    // Sizing
    void    SetSize(int rows, int cols);  // (Re)size the matrix, data will be uninitialised
    void    SetSize(TConstRefMat m);      // Set to same size as 'm'
    void    SetSize(TConstSliceMat m);    // Set to same size as 'm'

    void    MakeNull();                   // Make this a null (unallocated) matrix
    bool    IsNull() const;               // Returns true if this is a null matrix
};


class TConstMat : public TConstRefMat
// ConstRefMat with associated storage. Use in place of 'const Mat'.
{
public:
    typedef TConstVec Vec;

    TConstMat(const TConstMat& m);       // Copy constructor
    TConstMat(TConstMat&& m);            // Move constructor

    TConstMat(const TMat& m);
    TConstMat(TMat&& m);

    TConstMat(int rows, int cols, double elt0, ...); // Mat(2, 2, 1.0, 2.0, 3.0, 4.0)
    TConstMat(std::initializer_list<TConstVec>);     // Mat({row_v0, row_v1, ...})

    TConstMat(int rows, int cols, VLDiag  k);        // diagonal matrix k
    TConstMat(int rows, int cols, VLBlock k);        // block matrix k

    explicit TConstMat(TConstRefVec diagonal);       // diag(M) = diagonal
    explicit TConstMat(TConstRefMat m);
    explicit TConstMat(TConstSliceMat m);

    template<class T, VL_M_DIM> explicit TConstMat(const T& m);

    ~TConstMat();

    // Accessor methods
    using TConstRefMat::operator [];
    using TConstRefMat::operator ();
};


// --- RefMat Arithmetic Operators --------------------------------------------

TMat    operator + (TConstRefMat a, TConstRefMat b);
TMat    operator - (TConstRefMat a, TConstRefMat b);
TMat    operator * (TConstRefMat a, TConstRefMat b);
TMat    operator / (TConstRefMat a, TConstRefMat b);

TMat    operator - (TConstRefMat m);

TMat    operator * (TConstRefMat m, TElt s);
TMat    operator * (TElt s, TConstRefMat m);
TMat    operator / (TConstRefMat m, TElt s);

TVec    operator * (TConstRefMat m, TConstRefVec v);
TVec    operator * (TConstRefVec v, TConstRefMat m);

#ifndef VL_NO_REAL
TMat    inv    (TConstRefMat m, TElt eps = TElt(1e-20));   // Returns inverse of m. Asserts if 'm' is degenerate. See Invert() for more control.
bool    Invert (TConstRefMat m, TMat& result, TElt* determinant = 0, TElt epsilon = TElt(1e-20));  // resizes/allocates 'result' as necessary
bool    Invert (     TRefMat m, TMat& result, TElt* determinant = 0, TElt epsilon = TElt(1e-20));  // resizes/allocates 'result' as necessary
#endif

TMat    trans  (TConstRefMat m);                           // Transpose: M_t
TMat    abs    (TConstRefMat m);                           // | m_i_j |
TMat    clamped(TConstRefMat m, TElt eps = TElt(1e-7));    // Clamp each entry |e| < eps to 0.
TMat    hprod  (TConstRefMat a, TConstRefMat b);           // Hadamard product: component-wise multiply of a and b
TMat    oprod  (TConstRefVec a, TConstRefVec b);           // Outer product: a_t b

// Arbitrary per-element function application. E.g., sin(m) = transformed(m, std::sin)
TMat    transformed(TConstRefMat m, TElt op(TElt));        // Returns 'm with 'op' applied to each element

TMat    operator + (TConstSliceMat m, TConstSliceMat n);
TMat    operator - (TConstSliceMat m, TConstSliceMat n);
TMat    operator * (TConstSliceMat m, TConstSliceMat n);
TMat    operator / (TConstSliceMat m, TConstSliceMat n);

TMat    operator - (TConstSliceMat m);
TMat    operator * (TConstSliceMat m, TElt s);
TMat    operator * (TElt s, TConstSliceMat m);
TMat    operator / (TConstSliceMat m, TElt s);

TVec    operator * (TConstSliceMat m, TConstSliceVec v);
TVec    operator * (TConstSliceVec v, TConstSliceMat m);

#ifndef VL_NO_REAL
TMat    inv    (TConstSliceMat m, TElt eps = TElt(1e-20)); // Returns inverse of m. See Invert() for more control.
bool    Invert (TConstSliceMat m, TMat& result, TElt* determinant = 0, TElt epsilon = TElt(1e-20));  // resizes/allocates 'result' as necessary
bool    Invert (     TSliceMat m, TMat& result, TElt* determinant = 0, TElt epsilon = TElt(1e-20));  // resizes/allocates 'result' as necessary
#endif

TMat    trans  (TConstSliceMat m);                         // Transpose: M_t
TMat    abs    (TConstSliceMat m);                         // | m_i_j |
TMat    clamped(TConstSliceMat m, TElt eps = TElt(1e-7));  // Clamp each entry |e| < eps to 0.
TMat    hprod  (TConstSliceMat m, TConstSliceMat n);       // Hadamard product: component-wise multiply of m and n
TMat    oprod  (TConstSliceVec a, TConstSliceVec b);       // Outer product: a_t b

// Arbitrary per-element function application. E.g., sin(m) = transformed(m, std::sin)
TMat    transformed(TConstSliceMat m, TElt op(TElt));        // Returns 'm with 'op' applied to each element


// --- Mat Inlines ------------------------------------------------------------

// TMat

inline TMat::TMat() : TRefMat(0, 0, 0)
{
}

inline TMat::TMat(int r, int c) : TRefMat(r, c, VL_NEW TElt[r * c])
{
    VL_ASSERT_MSG(rows > 0 && cols > 0, "(Mat) illegal matrix size");
}

inline TMat::TMat(int r, int c, VLDiag k) : TRefMat(r, c, VL_NEW TElt[r * c])
{
    VL_ASSERT_MSG(rows > 0 && cols > 0, "(Mat) illegal matrix size");
    MakeDiag(TElt(k));
}

inline TMat::TMat(int r, int c, VLBlock k) : TRefMat(r, c, VL_NEW TElt[r * c])
{
    VL_ASSERT_MSG(rows > 0 && cols > 0, "(Mat) illegal matrix size");
    MakeBlock(TElt(k));
}

inline TMat::TMat(TConstRefVec d) : TRefMat(d.elts, d.elts, VL_NEW TElt[d.elts * d.elts])
{
    MakeDiag(d);
}

template<class T, class U> inline TMat::TMat(const T& m) : TRefMat(m.Rows(), m.Cols(), VL_NEW TElt[m.Elts()])
{
    VL_ASSERT_MSG(data != 0, "(Mat) Out of memory");

    for (int i = 0; i < m.Rows(); i++)
        (*this)[i] = m[i];
}

inline TMat::~TMat()
{
    VL_DELETE[] data;
    data = 0;
}

inline TRefVec TMat::operator [] (int i)
{
    VL_INDEX_MSG(i, rows, "(Mat::[i]) i index out of range");

    return TRefVec(cols, data + i * cols);
}

inline TElt& TMat::operator () (int i, int j)
{
    VL_INDEX_MSG(i, rows, "(Mat::(i,j)) i index out of range");
    VL_INDEX_MSG(j, cols, "(Mat::(i,j)) j index out of range");

    return data[i * cols + j];
}

inline TConstRefVec TMat::operator [] (int i) const
{
    VL_INDEX_MSG(i, rows, "(Mat::[i]) i index out of range");

    return TConstRefVec(cols, data + i * cols);
}

inline const TElt& TMat::operator () (int i, int j) const
{
    VL_INDEX_MSG(i, rows, "(Mat::(i,j)) i index out of range");
    VL_INDEX_MSG(j, cols, "(Mat::(i,j)) j index out of range");

    return data[i * cols + j];
}

inline void TMat::SetSize(TConstRefMat m)
{
    SetSize(m.rows, m.cols);
}

inline void TMat::SetSize(TConstSliceMat m)
{
    SetSize(m.rows, m.cols);
}

inline void TMat::MakeNull()
{
    VL_DELETE[] data;
    data   = 0;
    cols   = 0;
    rows   = 0;
}

inline bool TMat::IsNull() const
{
    return cols == 0;
}

// TConstMat

inline TConstMat::TConstMat(TConstRefVec d) : TConstRefMat(d.elts, d.elts, VL_NEW TElt[d.elts * d.elts])
{
    TRefMat& self = (TRefMat&) *this;
    self.MakeDiag(d);
}

inline TConstMat::TConstMat(int r, int c, VLDiag k) : TConstRefMat(r, c, VL_NEW TElt[r * c])
{
    VL_ASSERT_MSG(rows > 0 && cols > 0, "(ConstMat) illegal matrix size");

    TRefMat& self = (TRefMat&) *this;
    self.MakeDiag(TElt(k));
}

inline TConstMat::TConstMat(int r, int c, VLBlock k) : TConstRefMat(r, c, VL_NEW TElt[r * c])
{
    VL_ASSERT_MSG(rows > 0 && cols > 0, "(ConstMat) illegal matrix size");

    TRefMat& self = (TRefMat&) *this;
    self.MakeBlock(TElt(k));
}

template<class T, class U> inline TConstMat::TConstMat(const T& m) : TConstRefMat(m.Rows(), m.Cols(), VL_NEW TElt[m.Elts()])
{
    VL_ASSERT_MSG(data != 0, "(ConstMat) Out of memory");

    TRefMat& self = (TRefMat&) *this;
    for (int i = 0; i < m.Rows(); i++)
        self[i] = m[i];
}

inline TConstMat::~TConstMat()
{
    VL_DELETE[] data;
    data = 0;
}

// Arithmetic Operators

inline TMat transformed(TConstRefMat m, TElt f(TElt))
{
    TMat result(m.rows, m.cols);
    for (int i = 0, n = m.rows * m.cols; i < n; i++)
        result.data[i] = f(m.data[i]);
    return result;
}

inline TMat transformed(TConstSliceMat m, TElt f(TElt))
{
    TMat result(m);
    for (int i = 0; i < m.rows; i++)
        transform(result[i], f);
    return result;
}

// Interop

#include "Ops.hpp"

VL_OPS(TMat, TConstRefMat)
VL_OPS(TMat, TConstSliceMat)

#define MAT_INTEROP2(R, A, B) \
    inline R hprod      (A a, B b) { return hprod(a, (A) b); } \
    inline R hprod      (B b, A a) { return hprod((A) b, a); } \
    inline R oprod      (A::Vec a, B::Vec b) { return oprod(a, (A::Vec) b); } \
    inline R oprod      (B::Vec b, A::Vec a) { return oprod((A::Vec) b, a); } \
    inline R::Vec operator * (A::Vec v, B m) { return operator* (v, (A) m); }      \
    inline R::Vec operator * (B::Vec v, A m) { return operator* ((A::Vec) v, m); } \
    inline R::Vec operator * (B m, A::Vec v) { return operator* ((A) m, v); }      \
    inline R::Vec operator * (A m, B::Vec v) { return operator* (m, (A::Vec) v); } \

VL_OPS_INTEROP2(TMat, TConstSliceMat, TConstRefMat)
MAT_INTEROP2(TMat, TConstSliceMat, TConstRefMat)

#undef MAT_INTEROP2

#endif
