/*
    File:       MatSlice.hpp

    Function:   Defines a matrix with separate strides for rows and columns,
                commonly used for representing sub-matrices of a dense matrix

    Copyright:  Andrew Willmott
 */

#ifndef VL_MAT_SLICE_H
#define VL_MAT_SLICE_H

#include "VecSlice.hpp"

class TConstRefMat;
class TRefMat;


// --- SliceMat Classes -------------------------------------------------------

class TConstSliceMat
// Slice of a constant matrix -- strided access
{
public:
    VL_MATN_TYPE(TConstSliceVec);

    // Constructors
    TConstSliceMat();
    TConstSliceMat(int r, int c, int rspan, int cspan, const TElt data[]);

    // Accessor methods
    int            Rows() const;
    int            Cols() const;
    int            Elts() const;                     // Total element count = rows x cols

    TConstSliceVec operator [] (int i) const;        // Indexing by row
    const TElt&    operator () (int i, int j) const; // Indexing by element

    bool           IsNull() const;                   // True if we've not been initialised

    // Updating
    void           ReferTo(TConstSliceMat m);        // Replace current reference with 'm'

    // Data
    const TElt*    data;
    int            cols;
    int            cspan;
    int            rows;
    int            rspan;

    // Prevent assignment
    void operator = (TConstSliceMat) = delete;
};


class TSliceMat
// Slice (strided reference) of a writable matrix
{
public:
    VL_MATN_TYPE(TSliceVec);

    // Constructors
    TSliceMat();
    TSliceMat(int r, int c, int rspan, int cspan, TElt data[]);

    operator TConstSliceMat() const;

    // Accessor methods
    int               Rows() const;
    int               Cols() const;
    int               Elts() const;                     // Total element count = rows x cols

    TSliceVec         operator [] (int i) const;        // Indexing by row
    TElt&             operator () (int i, int j) const; // Indexing by element

    bool              IsNull() const;                   // True if we've not been initialised

    // Assignment operators
    const TSliceMat&  operator =  (const TSliceMat& m) const; // Necessary to avoid default shallow copy behaviour
    const TSliceMat&  operator =  (TConstSliceMat m) const;   // Assignment of a matrix slice

    const TSliceMat&  operator =  (TRefMat m) const;          // Assignment of a matrix ref
    const TSliceMat&  operator =  (TConstRefMat m) const;     // Assignment of a matrix ref

#ifdef VL_MAT2_H
    const TSliceMat&  operator =  (const TMat2& m) const;
    const TSliceMat&  operator =  (const TMat3& m) const;
    const TSliceMat&  operator =  (const TMat4& m) const;
#endif

    const TSliceMat&  operator =  (VLDiag  k) const;          // Set to k * I...
    const TSliceMat&  operator =  (VLBlock k) const;          // Set to a block matrix (vl_0, vl_1 ...)

    template<class T, VL_M_DIM> const TSliceMat& operator = (const T& m) const;

    // In-Place Operators
    const TSliceMat&  operator += (TConstSliceMat m) const;
    const TSliceMat&  operator -= (TConstSliceMat m) const;
    const TSliceMat&  operator *= (TConstSliceMat m) const;
    const TSliceMat&  operator /= (TConstSliceMat m) const;
    const TSliceMat&  operator *= (TElt s) const;
    const TSliceMat&  operator /= (TElt s) const;

    // Matrix initialisers
    void              MakeZero() const;
    void              MakeIdentity() const;
    void              MakeDiag (TConstSliceVec d) const;
    void              MakeDiag (TElt k = vl_one) const;
    void              MakeBlock(TElt k = vl_one) const;

    // Updating
    void              ReferTo(TSliceMat m);  // Replace current reference with 'm'

    // Data
    TElt*             data;
    int               cols;
    int               cspan;
    int               rows;
    int               rspan;
};


// --- SliceMat Comparison Operators ------------------------------------------

bool    operator == (TConstSliceMat a, TConstSliceMat b); // All a_ij == b_ij?
bool    operator != (TConstSliceMat a, TConstSliceMat b); // Any a_ij != b_ij?
bool    operator <  (TConstSliceMat a, TConstSliceMat b); // All a_ij <  b_ij?
bool    operator >  (TConstSliceMat a, TConstSliceMat b); // All a_ij >  b_ij?
bool    operator <= (TConstSliceMat a, TConstSliceMat b); // All a_ij <= b_ij?
bool    operator >= (TConstSliceMat a, TConstSliceMat b); // All a_ij >= b_ij?

bool    is_square(TConstSliceMat m);                      // True if matrix is square
bool    same_size(TConstSliceMat a, TConstSliceMat b);    // True if matrices have same size
bool    can_alias(TConstSliceMat a, TConstSliceMat b);    // True if matrices can reference the same memory. 'better' = slower check that can detect interleaving in some cases

bool    compatible (TConstSliceMat a, TConstSliceMat b);  // True if matrices have the same size, allowing for one VL_REPEAT in each axis
int     repeat_rows(TConstSliceMat a, TConstSliceMat b);  // Row count of whichever of a or b does not have VL_REPEAT rows

// --- SliceMat Arithmetic Operators ------------------------------------------

TConstSliceMat operator + (TConstSliceMat m);

TSliceVec operator *= (TSliceVec v, TConstSliceMat m);

TElt    trace  (TConstSliceMat m);                         // Trace: sum(diag(M))
TElt    sum    (TConstSliceMat m);                         // ∑ m_i_j
TElt    sumsqr (TConstSliceMat m);                         // Sum of elements squared

#ifndef VL_NO_REAL
TElt    frob   (TConstSliceMat m);                         // Frobenius norm: sqrt(sumsqr(m))
#endif

// Arbitrary per-element function application. E.g., sin(m) = transformed(m, std::sin)
void    transform  (     TSliceMat m, TElt op(TElt));        // Applies 'op' to each element of m
TElt    reduced    (TConstSliceMat m, TElt op(TElt, TElt));  // Returns op applied cumulatively to each element of m: op(m00, op(m01, op(m02, ...)
TElt    reduced    (TConstSliceMat m, TElt op(TElt, TElt), TElt pre(TElt));  // As above, but pre() is applied to each element first.

// --- Sub-matrix functions ---------------------------------------------------

TConstSliceMat  sub      (TConstSliceMat m, int i, int j, int rows, int cols);  // returns sub matrix
TConstSliceMat  first    (TConstSliceMat m, int rows, int cols);    // returns first (upper-left) rows/cols of matrix
TConstSliceMat  last     (TConstSliceMat m, int rows, int cols);    // returns last (lower-right) rows/cols of matrix

TConstSliceVec  row      (TConstSliceMat m, int i);                 // row 'i'
TConstSliceVec  col      (TConstSliceMat m, int i);                 // col 'j'
TConstSliceVec  diag     (TConstSliceMat m, int i = 0);             //  -i = diag. starting on row i, +i = diag. starting on col i
TConstSliceMat  rev_rows (TConstSliceMat m);                        // reverse each row: flips matrix left/right
TConstSliceMat  rev_cols (TConstSliceMat m);                        // reverse each col: flips matrix up/down
TConstSliceMat  transpose(TConstSliceMat m);                        // transpose of 'm'

TConstSliceMat  repeat   (const TElt& elt,  int rows, int cols);    // return elt repeated for the given rows/cols count
TConstSliceMat  repeat   (TConstSliceVec v, int rows = VL_REPEAT);  // returns given vector repeated 'rows' times

TSliceMat       sub      (TSliceMat      m, int i, int j, int rows, int cols);  // returns sub matrix
TSliceMat       first    (TSliceMat      m, int rows, int cols);    // returns first (upper-left) rows/cols of matrix
TSliceMat       last     (TSliceMat      m, int rows, int cols);    // returns last (lower-right) rows/cols of matrix

TSliceVec       row      (TSliceMat      m, int i);                 // row 'i'
TSliceVec       col      (TSliceMat      m, int i);                 // col 'j'
TSliceVec       diag     (TSliceMat      m, int i = 0);             //  -i = diag. starting on row i, +i = diag. starting on col i
TSliceMat       rev_rows (TSliceMat      m);                        // reverse each row: flips matrix left/right
TSliceMat       rev_cols (TSliceMat      m);                        // reverse each col: flips matrix up/down
TSliceMat       transpose(TSliceMat      m);                        // transpose of 'm'

TConstSliceMat  repeat   (TSliceVec      v, int rows = VL_REPEAT);  // returns given vector repeated 'rows' times


// --- SliceMat functions -----------------------------------------------------

void    Add          (TConstSliceMat a, TConstSliceMat b, TSliceMat result);
void    Subtract     (TConstSliceMat a, TConstSliceMat b, TSliceMat result);
void    Multiply     (TConstSliceMat a, TConstSliceMat b, TSliceMat result);
void    Divide       (TConstSliceMat a, TConstSliceMat b, TSliceMat result);

void    Negate       (TConstSliceMat m,         TSliceMat result);
void    Multiply     (TConstSliceMat m, TElt s, TSliceMat result);
void    MultiplyAccum(TConstSliceMat m, TElt s, TSliceMat result);
void    Divide       (TConstSliceMat m, TElt s, TSliceMat result);

void    Multiply     (TConstSliceMat m, TConstSliceVec v, TSliceVec result);
void    Multiply     (TConstSliceVec v, TConstSliceMat m, TSliceVec result);

TElt    Sum            (TConstSliceMat m);
TElt    InnerProduct   (TConstSliceMat a, TConstSliceMat b);
void    OuterProduct   (TConstSliceVec a, TConstSliceVec b, TSliceMat result);
void    HadamardProduct(TConstSliceMat a, TConstSliceMat b, TSliceMat result);

#ifndef VL_NO_REAL
bool    Invert(TConstSliceMat m, TSliceMat result, TElt* determinant = 0, TElt epsilon = TElt(1e-20));  // 'result' must be sized correctly
bool    Invert(TConstSliceMat m, TRefMat   result, TElt* determinant = 0, TElt epsilon = TElt(1e-20));  // 'result' must be sized correctly
// If 'm' is invertible, returns true and sets 'result' to its inverse, otherwise returns false. Sets 'determinant' if supplied -- this will be zero if 'm' is degenerate.
#endif

void    Transpose(TConstSliceMat m, TSliceMat result);
void    Absolute (TConstSliceMat m, TSliceMat result);
void    Clamp    (TSliceMat      m, TElt eps = TElt(1e-7));  // Clamp |elt| < eps to zero
int     Compare  (TConstSliceMat a, TConstSliceMat b);  // Lexicographic compare: -1/0/+1 = less/equal/greater. Note: </> operators are strict element-wise compare, this is for e.g. sorting.


// --- SliceMat Inlines -------------------------------------------------------

// TConstSliceMat

inline TConstSliceMat::TConstSliceMat() : data(0), cols(0), cspan(0), rows(0), rspan(0)
{
}

inline TConstSliceMat::TConstSliceMat(int r, int c, int rs, int cs, const TElt d[]) :
    data(d), cols(c), cspan(cs), rows(r), rspan(rs)
{
}

inline int TConstSliceMat::Rows() const
{
    return rows;
}

inline int TConstSliceMat::Cols() const
{
    return cols;
}

inline int TConstSliceMat::Elts() const
{
    return cols * rows;
}

inline TConstSliceVec TConstSliceMat::operator [] (int i) const
{
    VL_RANGE_MSG(i, 0, rows, "(SliceMat::(i)) index out of range");

    return TConstSliceVec(cols, cspan, data + i * rspan);
}

inline const TElt& TConstSliceMat::operator() (int i, int j) const
{
    VL_RANGE_MSG(i, 0, rows, "(SliceMat::(i,j)) i index out of range");
    VL_RANGE_MSG(j, 0, cols, "(SliceMat::(i,j)) j index out of range");

    return data[i * rspan + j * cspan];
}

inline bool TConstSliceMat::IsNull() const
{
    return data == 0;
}

inline void TConstSliceMat::ReferTo(TConstSliceMat m)
{
    data  = m.data;
    cols  = m.cols;
    cspan = m.cspan;
    rows  = m.rows;
    rspan = m.rspan;
}

// TSliceMat

inline TSliceMat::TSliceMat() : data(0), cols(0), cspan(0), rows(0), rspan(0)
{
}

inline TSliceMat::TSliceMat(int r, int c, int rs, int cs, TElt d[]) :
    data (d), cols (c), cspan(cs), rows (r), rspan(rs)
{
}

inline TSliceMat::operator TConstSliceMat() const
{
    return (TConstSliceMat&) *this;
}

inline int TSliceMat::Rows() const
{
    return rows;
}

inline int TSliceMat::Cols() const
{
    return cols;
}

inline int TSliceMat::Elts() const
{
    return cols * rows;
}

inline TSliceVec TSliceMat::operator [] (int i) const
{
    VL_INDEX_MSG(i, rows, "(SliceMat::(i)) index out of range");

    return TSliceVec(cols, cspan, data + i * rspan);
}

inline TElt& TSliceMat::operator() (int i, int j) const
{
    VL_INDEX_MSG(i, rows, "(SliceMat::(i,j)) i index out of range");
    VL_INDEX_MSG(j, cols, "(SliceMat::(i,j)) j index out of range");

    return data[i * rspan + j * cspan];
}

inline bool TSliceMat::IsNull() const
{
    return data == 0;
}

inline const TSliceMat& TSliceMat::operator = (VLDiag k) const
{
    MakeDiag(TElt(k));
    return *this;
}

inline const TSliceMat& TSliceMat::operator = (VLBlock k) const
{
    MakeBlock(TElt(k));
    return *this;
}

template<class T, class U> inline const TSliceMat& TSliceMat::operator = (const T& m) const
{
    VL_ASSERT_MSG(m.Rows() == rows || m.Rows() == VL_REPEAT, "(SliceMat::=) Matrix rows don't match");

    for (int i = 0; i < rows; i++)
        (*this)[i] = m[i];

    return *this;
}

inline void TSliceMat::ReferTo(TSliceMat m)
{
    data  = m.data;
    cols  = m.cols;
    cspan = m.cspan;
    rows  = m.rows;
    rspan = m.rspan;
}

// Comparison Operators

inline bool operator != (TConstSliceMat a, TConstSliceMat b)
{
    return !(a == b);
}

inline bool is_square(TConstSliceMat m)
{
    return m.rows == m.cols;
}

inline bool same_size(TConstSliceMat a, TConstSliceMat b)
{
    return a.cols == b.cols && a.rows == b.rows;
}

inline bool compatible(TConstSliceMat a, TConstSliceMat b)
{
    bool rowsOk = (a.rows == VL_REPEAT) ? (b.rows != VL_REPEAT) : (a.rows == b.rows || b.rows == VL_REPEAT);
    bool colsOk = (a.cols == VL_REPEAT) ? (b.cols != VL_REPEAT) : (a.cols == b.cols || b.cols == VL_REPEAT);

    return rowsOk && colsOk;
}

inline int repeat_rows(TConstSliceMat a, TConstSliceMat b)
{
    VL_ASSERT_MSG(a.rows != VL_REPEAT || b.rows != VL_REPEAT, "(SliceMat) both matrices have VL_REPEAT rows, no row count");

    return a.rows != VL_REPEAT ? a.rows : b.rows;
}

// Arithmetic Operators

inline TConstSliceMat operator + (TConstSliceMat m)
{
    return m;
}

inline TElt trace(TConstSliceMat m)
{
    TElt result = vl_0;

    for (int i = 0; i < m.rows; i++)
        result += m(i, i);

    return result;
}

inline TElt sum(TConstSliceMat m)
{
    return Sum(m);
}

inline TElt sumsqr(TConstSliceMat m)
{
    return InnerProduct(m, m);
}

#ifndef VL_NO_REAL
inline TElt frob(TConstSliceMat m)
{
    return sqrt(InnerProduct(m, m));
}
#endif

#endif
