/*
    File:       MatRef.hpp

    Function:   Defines a generic matrix reference.

    Copyright:  Andrew Willmott
 */

#ifndef VL_MAT_REF_H
#define VL_MAT_REF_H

#include "MatSlice.hpp"
#include "VecRef.hpp"


// --- RefMat Classes ---------------------------------------------------------

class TConstRefMat
// Reference to a constant matrix -- use this rather than const Mat&
{
public:
    VL_MATN_TYPE(TConstRefVec);

    // Constructors
                           TConstRefMat();
                           TConstRefMat(int rows, int cols, const TElt data[]); // Create reference matrix
    template<int R, int C> TConstRefMat(const TElt (&array)[R][C]);             // Convenience C array wrapper

#ifdef VL_MAT2_H
    TConstRefMat(const TMat2& m);  // Mat234 interop
    TConstRefMat(const TMat3& m);
    TConstRefMat(const TMat4& m);
#endif

    operator TConstSliceMat() const;

    // Accessor methods
    int          Rows() const;
    int          Cols() const;
    int          Elts() const;                     // Total element count = rows x cols

    TConstRefVec operator [] (int i) const;        // Indexing by row
    const TElt&  operator () (int i, int j) const; // Indexing by element

    const TElt*  Ref() const;                      // Return pointer to data
    bool         IsNull() const;                   // True if we've not been initialised
    TConstRefVec AsVec() const;                    // Represent as vector

    // Updating
    void         ReferTo(TConstRefMat m);          // Replace current reference with 'm'

    // Data
    const TElt*  data;
    int          cols;
    int          rows;

    // Prevent assignment
    void operator = (TConstRefMat) = delete;
};


class TRefMat
// Reference to a writable matrix -- use this rather than Mat& or Mat*
{
public:
    VL_MATN_TYPE(TRefVec);

    // Constructors
                           TRefMat();
                           TRefMat(int rows, int cols, TElt data[]); // Initialise reference to 'data'
    template<int R, int C> TRefMat(TElt (&array)[R][C]);             // Convenience C array wrapper

#ifdef VL_MAT2_H
    TRefMat(TMat2& m);  // Mat234 interop
    TRefMat(TMat3& m);
    TRefMat(TMat4& m);
#endif

    operator TConstRefMat() const;
    operator TSliceMat() const;

    // Accessor methods
    int            Rows() const;
    int            Cols() const;
    int            Elts() const;                     // Total element count = rows x cols

    TRefVec        operator [] (int i) const;        // Indexing by row
    TElt&          operator () (int i, int j) const; // Indexing by element

    TElt*          Ref() const;                      // Return pointer to data
    bool           IsNull() const;                   // True if we've not been initialised
    TRefVec        AsVec() const;                    // Represent as a vector

    // Assignment operators
    const TRefMat& operator =  (const TRefMat& m) const; // Necessary to avoid default shallow copy behaviour
    const TRefMat& operator =  (TConstRefMat   m) const; // Assign from dense matrix
    const TRefMat& operator =  (TConstSliceMat m) const; // Assign from matrix slice

#ifdef VL_MAT2_H
    const TRefMat& operator =  (const TMat2& m) const;
    const TRefMat& operator =  (const TMat3& m) const;
    const TRefMat& operator =  (const TMat4& m) const;
#endif

    const TRefMat& operator =  (VLDiag  k) const;        // Set to k * I...
    const TRefMat& operator =  (VLBlock k) const;        // Set to a block matrix (vl_0, vl_1 ...)

    template<class T, VL_M_DIM> const TRefMat& operator = (const T& m) const;

    // In-Place operators
    const TRefMat& operator += (TConstRefMat m) const;
    const TRefMat& operator -= (TConstRefMat m) const;
    const TRefMat& operator *= (TConstRefMat m) const;
    const TRefMat& operator /= (TConstRefMat m) const;
    const TRefMat& operator *= (TElt s) const;
    const TRefMat& operator /= (TElt s) const;

    // Matrix initialisers
    void           MakeZero() const;
    void           MakeIdentity() const;
    void           MakeDiag (TConstRefVec d) const;
    void           MakeDiag (TElt k = vl_one) const;
    void           MakeBlock(TElt k = vl_one) const;

    // Updating
    void           ReferTo(TRefMat m);  // Replace current reference with 'm'

    // Data
    TElt*          data;
    int            cols;
    int            rows;
};


// --- RefMat Comparison Operators --------------------------------------------

bool    operator == (TConstRefMat a, TConstRefMat b); // All a_ij == b_ij?
bool    operator != (TConstRefMat a, TConstRefMat b); // Any a_ij != b_ij?
bool    operator <  (TConstRefMat a, TConstRefMat b); // All a_ij <  b_ij?
bool    operator >  (TConstRefMat a, TConstRefMat b); // All a_ij >  b_ij?
bool    operator <= (TConstRefMat a, TConstRefMat b); // All a_ij <= b_ij?
bool    operator >= (TConstRefMat a, TConstRefMat b); // All a_ij >= b_ij?

bool    is_square(TConstRefMat m);                    // True if matrix is square
bool    same_size(TConstRefMat a, TConstRefMat b);    // True if matrices have same size
bool    can_alias(TConstRefMat a, TConstRefMat b);    // True if matrices can reference the same memory

// --- RefMat Arithmetic Operators --------------------------------------------

TConstRefMat operator + (TConstRefMat m);

TRefVec operator *= (TRefVec v, TConstRefMat m);

TElt    trace  (TConstRefMat m);                           // Trace: sum(diag(M))
TElt    sum    (TConstRefMat m);                           // ∑ m_i_j
TElt    sumsqr (TConstRefMat m);                           // Sum of elements squared

#ifndef VL_NO_REAL
TElt    frob   (TConstRefMat m);                           // Frobenius norm: sqrt(sumsqr(m))
#endif

// Arbitrary per-element function application. E.g., sin(m) = transformed(m, std::sin)
void    transform  (     TRefMat m, TElt op(TElt));        // Applies 'op' to each element of m
TElt    reduced    (TConstRefMat m, TElt op(TElt, TElt));  // Returns op applied cumulatively to each element of m: op(m00, op(m01, op(m02, ...)
TElt    reduced    (TConstRefMat m, TElt op(TElt, TElt), TElt pre(TElt));  // As above, but pre() is applied to each element first.

// --- Sub-matrix functions ---------------------------------------------------

TConstRefMat  sub      (TConstRefMat m, int i, int rows);  // returns sub matrix (rows only)
TConstRefMat  first    (TConstRefMat m, int rows);         // returns first (upper) rows of matrix
TConstRefMat  last     (TConstRefMat m, int rows);         // returns last (lower) rows of matrix

TRefMat       sub      (TRefMat      m, int i, int rows);  // returns sub matrix (rows only)
TRefMat       first    (TRefMat      m, int rows);         // returns first (upper) rows of matrix
TRefMat       last     (TRefMat      m, int rows);         // returns last (lower) rows of matrix

// --- RefMat Functions -------------------------------------------------------

void    Add          (TConstRefMat a, TConstRefMat b, TRefMat result);
void    Subtract     (TConstRefMat a, TConstRefMat b, TRefMat result);
void    Multiply     (TConstRefMat a, TConstRefMat b, TRefMat result);
void    Divide       (TConstRefMat a, TConstRefMat b, TRefMat result);

void    Negate       (TConstRefMat m,         TRefMat result);
void    Multiply     (TConstRefMat m, TElt s, TRefMat result);
void    MultiplyAccum(TConstRefMat m, TElt s, TRefMat result);
void    Divide       (TConstRefMat m, TElt s, TRefMat result);

void    Multiply     (TConstRefMat m, TConstRefVec v, TRefVec result);
void    Multiply     (TConstRefVec v, TConstRefMat m, TRefVec result);

TElt    Sum            (TConstRefMat m);
TElt    InnerProduct   (TConstRefMat a, TConstRefMat b);
void    OuterProduct   (TConstRefVec a, TConstRefVec b, TRefMat result);
void    HadamardProduct(TConstRefMat a, TConstRefMat b, TRefMat result);

#ifndef VL_NO_REAL
bool    Invert(TConstRefMat m, TRefMat result, TElt* determinant = 0, TElt epsilon = TElt(1e-20));  // 'result' must be sized correctly
bool    Invert(     TRefMat m, TRefMat result, TElt* determinant = 0, TElt epsilon = TElt(1e-20));  // destroys 'm', doesn't allocate memory.
// If 'm' is invertible, returns true and sets 'result' to its inverse, otherwise returns false. Sets 'determinant' if supplied -- this will be zero if 'm' is degenerate.
#endif

void    Transpose(TConstRefMat m, TRefMat result);
void    Absolute (TConstRefMat m, TRefMat result);
void    Clamp    (TRefMat      m, TElt eps = TElt(1e-7));  // Clamp |elt| < eps to zero
int     Compare  (TConstRefMat a, TConstRefMat b);  // Lexicographic compare: -1/0/+1 = less/equal/greater. Note: </> operators are strict element-wise compare, this is for e.g. sorting.


// --- RefMat Inlines ---------------------------------------------------------

// TConstRefMat

inline TConstRefMat::TConstRefMat() : data(0), cols(0), rows(0)
{
}

inline TConstRefMat::TConstRefMat(int r, int c, const TElt d[]) :
    data(d), cols(c), rows(r)
{
}

template<int ROWS, int COLS> inline TConstRefMat::TConstRefMat(const TElt (&array)[ROWS][COLS]) :
    data(array[0]), cols(COLS), rows(ROWS)
{
}

#ifdef VL_MAT2_H
inline TConstRefMat::TConstRefMat(const TMat2& m) : data(m.Ref()), cols(2), rows(2)
{
}

inline TConstRefMat::TConstRefMat(const TMat3& m) : data(m.Ref()), cols(3), rows(3)
{
}

inline TConstRefMat::TConstRefMat(const TMat4& m) : data(m.Ref()), cols(4), rows(4)
{
}
#endif

inline TConstRefMat::operator TConstSliceMat() const
{
   return TConstSliceMat(rows, cols, cols, 1, data);
}

inline int TConstRefMat::Rows() const
{
    return rows;
}

inline int TConstRefMat::Cols() const
{
    return cols;
}

inline int TConstRefMat::Elts() const
{
    return cols * rows;
}

inline TConstRefVec TConstRefMat::operator [] (int i) const
{
    VL_INDEX_MSG(i, rows, "(Mat::[i]) i index out of range");

    return TConstRefVec(cols, data + i * cols);
}

inline const TElt& TConstRefMat::operator () (int i, int j) const
{
    VL_INDEX_MSG(i, rows, "(Mat::(i,j)) i index out of range");
    VL_INDEX_MSG(j, cols, "(Mat::(i,j)) j index out of range");

    return data[i * cols + j];
}

inline const TElt* TConstRefMat::Ref() const
{
    return data;
}

inline bool TConstRefMat::IsNull() const
{
    return data == 0;
}

inline TConstRefVec TConstRefMat::AsVec() const
{
    return TConstRefVec(Elts(), data);
}

inline void TConstRefMat::ReferTo(TConstRefMat m)
{
    data = m.data;
    cols = m.cols;
    rows = m.rows;
}


// TRefMat

inline TRefMat::TRefMat() : data(0), cols(0), rows(0)
{
}

inline TRefMat::TRefMat(int r, int c, TElt d[]) :
    data(d), cols(c), rows(r)
{
}

template<int ROWS, int COLS> inline TRefMat::TRefMat(TElt (&array)[ROWS][COLS]) :
    data(array[0]), cols(COLS), rows(ROWS)
{
}

#ifdef VL_MAT2_H
inline TRefMat::TRefMat(TMat2& m) : data(m.Ref()), cols(2), rows(2)
{
}

inline TRefMat::TRefMat(TMat3& m) : data(m.Ref()), cols(3), rows(3)
{
}

inline TRefMat::TRefMat(TMat4& m) : data(m.Ref()), cols(4), rows(4)
{
}
#endif

inline TRefMat::operator TConstRefMat() const
{
    return (TConstRefMat&) *this;
}

inline TRefMat::operator TSliceMat() const
{
   return TSliceMat(rows, cols, cols, 1, data);
}

inline int TRefMat::Rows() const
{
    return rows;
}

inline int TRefMat::Cols() const
{
    return cols;
}

inline int TRefMat::Elts() const
{
    return cols * rows;
}

inline TRefVec TRefMat::operator [] (int i) const
{
    VL_INDEX_MSG(i, rows, "(Mat::[i]) i index out of range");

    return TRefVec(cols, data + i * cols);
}

inline TElt& TRefMat::operator () (int i, int j) const
{
    VL_INDEX_MSG(i, rows, "(Mat::(i,j)) i index out of range");
    VL_INDEX_MSG(j, cols, "(Mat::(i,j)) j index out of range");

    return data[i * cols + j];
}

inline TElt* TRefMat::Ref() const
{
    return data;
}

inline bool TRefMat::IsNull() const
{
    return data == 0;
}

inline TRefVec TRefMat::AsVec() const
{
    return TRefVec(Elts(), data);
}

#ifdef VL_MAT2_H
inline const TRefMat& TRefMat::operator = (const TMat2& m) const
{
    return *this = TConstRefMat(m);
}

inline const TRefMat& TRefMat::operator = (const TMat3& m) const
{
    return *this = TConstRefMat(m);
}

inline const TRefMat& TRefMat::operator = (const TMat4& m) const
{
    return *this = TConstRefMat(m);
}
#endif

inline const TRefMat& TRefMat::operator = (VLDiag k) const
{
    MakeDiag(TElt(k));
    return *this;
}

inline const TRefMat& TRefMat::operator = (VLBlock k) const
{
    MakeBlock(TElt(k));
    return *this;
}

template<class T, class U> inline const TRefMat& TRefMat::operator = (const T& m) const
{
    VL_ASSERT_MSG(m.Rows() == rows || m.Rows() == VL_REPEAT, "(Mat::=) Matrix rows don't match");

    for (int i = 0; i < rows; i++)
        (*this)[i] = m[i];

    return *this;
}

inline void TRefMat::ReferTo(TRefMat m)
{
    data = m.data;
    cols = m.cols;
    rows = m.rows;
}


// Comparison Operators

inline bool operator == (TConstRefMat a, TConstRefMat b)
{
    VL_ASSERT_MSG(same_size(a, b), "(Mat::==) Matrix dimensions don't match");

    return a.AsVec() == b.AsVec();
}

inline bool operator != (TConstRefMat a, TConstRefMat b)
{
    VL_ASSERT_MSG(same_size(a, b), "(Mat::==) Matrix dimensions don't match");

    return a.AsVec() != b.AsVec();
}

inline bool operator <  (TConstRefMat a, TConstRefMat b)
{
    VL_ASSERT_MSG(same_size(a, b), "(Mat::<) Matrix dimensions don't match");
    return a.AsVec() < b.AsVec();
}

inline bool operator >  (TConstRefMat a, TConstRefMat b)
{
    VL_ASSERT_MSG(same_size(a, b), "(Mat::>) Matrix dimensions don't match");
    return a.AsVec() > b.AsVec();
}

inline bool operator <= (TConstRefMat a, TConstRefMat b)
{
    VL_ASSERT_MSG(same_size(a, b), "(Mat::<=) Matrix dimensions don't match");
    return a.AsVec() <= b.AsVec();
}

inline bool operator >= (TConstRefMat a, TConstRefMat b)
{
    VL_ASSERT_MSG(same_size(a, b), "(Mat::>=) Matrix dimensions don't match");
    return a.AsVec() >= b.AsVec();
}

inline bool is_square(TConstRefMat m)
{
    return m.rows == m.cols;
}

inline bool same_size(TConstRefMat a, TConstRefMat b)
{
    return a.cols == b.cols && a.rows == b.rows;
}

inline bool can_alias(TConstRefMat a, TConstRefMat b)
{
    if (a.IsNull() || b.IsNull())
        return false;

    return a.data < b.data + b.Elts() && b.data < a.data + a.Elts();
}

// Arithmetic Operators

inline TConstRefMat operator + (TConstRefMat m)
{
    return m;
}

inline TElt trace(TConstRefMat m)
{
    TElt result = vl_0;

    for (int i = 0; i < m.rows; i++)
        result += m(i, i);

    return result;
}

inline TElt sum(TConstRefMat m)
{
    return Sum(m.AsVec());
}

inline TElt sumsqr(TConstRefMat m)
{
    return InnerProduct(m.AsVec(), m.AsVec());
}

#ifndef VL_NO_REAL
inline TElt frob(TConstRefMat m)
{
    return sqrt(InnerProduct(m.AsVec(), m.AsVec()));
}
#endif

inline void transform(TRefMat m, TElt f(TElt))
{
    for (int i = 0, n = m.rows * m.cols; i < n; i++)
        m.data[i] = f(m.data[i]);
}

inline TElt reduced(TConstRefMat m, TElt f(TElt, TElt))
{
    return reduced(m.AsVec(), f);
}

inline TElt reduced(TConstRefMat m, TElt f(TElt, TElt), TElt pre(TElt))
{
    return reduced(m.AsVec(), f, pre);
}

// Sub-matrix functions

inline TConstRefMat sub(TConstRefMat m, int i, int rows)
{
    VL_ASSERT_MSG(i >= 0 && rows >= 0 && i + rows <= m.rows, "(sub(Mat)) illegal subset of matrix");

    return TConstRefMat(rows, m.cols, m.data + i * m.cols);
}

inline TConstRefMat first(TConstRefMat m, int rows)
{
    VL_ASSERT_MSG(rows >= 0 && rows <= m.rows, "(first(Mat)) illegal subset of matrix");

    return TConstRefMat(rows, m.cols, m.data);
}

inline TConstRefMat last(TConstRefMat m, int rows)
{
    VL_ASSERT_MSG(rows >= 0 && rows <= m.rows, "(last(Mat)) illegal subset of matrix");

    return TConstRefMat(rows, m.cols, m.data + (m.rows - rows) * m.cols);
}

inline TRefMat sub(TRefMat m, int i, int rows)
{
    VL_ASSERT_MSG(i >= 0 && rows >= 0 && i + rows <= m.rows, "(sub(Mat)) illegal subset of matrix");

    return TRefMat(rows, m.cols, m.data + i * m.cols);
}

inline TRefMat first(TRefMat m, int rows)
{
    VL_ASSERT_MSG(rows >= 0 && rows <= m.rows, "(first(Mat)) illegal subset of matrix");

    return TRefMat(rows, m.cols, m.data);
}

inline TRefMat last(TRefMat m, int rows)
{
    VL_ASSERT_MSG(rows >= 0 && rows <= m.rows, "(last(Mat)) illegal subset of matrix");

    return TRefMat(rows, m.cols, m.data + (m.rows - rows) * m.cols);
}

// Interop

#include "Ops.hpp"

inline TConstSliceMat gen(TConstRefMat m) { return TConstSliceMat(m); }
inline      TSliceMat gen(     TRefMat m) { return      TSliceMat(m); }

VL_OPS_INTEROP1(TSliceMat, TConstRefMat, TSliceMat, TConstSliceMat)
VL_OPS_INTEROP1(TRefMat, TConstSliceMat, TSliceMat, TConstSliceMat)


#ifdef VL_MAT2_H
    inline TConstRefMat gen(const TMat2& m) { return TConstRefMat(m); }
    inline      TRefMat gen(      TMat2& m) { return      TRefMat(m); }
    inline TConstRefMat gen(const TMat3& m) { return TConstRefMat(m); }
    inline      TRefMat gen(      TMat3& m) { return      TRefMat(m); }
    inline TConstRefMat gen(const TMat4& m) { return TConstRefMat(m); }
    inline      TRefMat gen(      TMat4& m) { return      TRefMat(m); }

    VL_OPS_INTEROP1(TMat2&, TConstRefMat,   TRefMat, TConstRefMat)
    VL_OPS_INTEROP1(TMat3&, TConstRefMat,   TRefMat, TConstRefMat)
    VL_OPS_INTEROP1(TMat4&, TConstRefMat,   TRefMat, TConstRefMat)
    VL_OPS_INTEROP1(TMat2&, TConstSliceMat, TRefMat, TConstSliceMat)
    VL_OPS_INTEROP1(TMat3&, TConstSliceMat, TRefMat, TConstSliceMat)
    VL_OPS_INTEROP1(TMat4&, TConstSliceMat, TRefMat, TConstSliceMat)
#endif

#endif
