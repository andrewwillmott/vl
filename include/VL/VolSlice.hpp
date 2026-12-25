/*
    File:       VolSlice.hpp

    Function:   Defines a volume with separate strides for slices/rows/columns,
                commonly used for representing sub-volumes of a dense volume

    Copyright:  Andrew Willmott
 */

#ifndef VL_VOL_SLICE_H
#define VL_VOL_SLICE_H

#include "MatSlice.hpp"

class TConstRefVol;
class TRefVol;


// --- SliceVol Classes -------------------------------------------------------

class TConstSliceVol
// Slice of a constant volume -- strided access
{
public:
    VL_VOLN_TYPE(TConstSliceMat);

    // Constructors
    TConstSliceVol();
    TConstSliceVol(int s, int r, int c, int sspan, int rspan, int cspan, const TElt data[]);

    // Accessor methods
    int            Slices() const;
    int            Rows() const;
    int            Cols() const;
    int            Elts() const;                            // Total element count = slices x rows x cols

    TConstSliceMat operator [] (int i) const;               // Indexing by slice
    const TElt&    operator () (int i, int j, int k) const; // Indexing by element

    bool           IsNull() const;                          // True if we've not been initialised

    // Updating
    void           ReferTo(TConstSliceVol v);               // Replace current reference with 'v'

    // Data
    const TElt*    data;
    int            cols;
    int            cspan;
    int            rows;
    int            rspan;
    int            slices;
    int            sspan;

    // Prevent assignment
    void operator = (TConstSliceVol) = delete;
};


class TSliceVol
// Slice (strided reference) of a writable volume
{
public:
    VL_VOLN_TYPE(TSliceMat);

    // Constructors
    TSliceVol();
    TSliceVol(int s, int r, int c, int sspan, int rspan, int cspan, TElt data[]);

    operator TConstSliceVol() const;

    // Accessor methods
    int               Slices() const;
    int               Rows() const;
    int               Cols() const;
    int               Elts() const;                            // Total element count = slices x rows x cols

    TSliceMat         operator [] (int i) const;               // Indexing by slice
    TElt&             operator () (int i, int j, int k) const; // Indexing by element

    bool              IsNull() const;                          // True if we've not been initialised

    // Assignment operators
    const TSliceVol&  operator =  (const TSliceVol& v) const;  // Necessary to avoid default shallow copy behaviour
    const TSliceVol&  operator =  (TConstSliceVol v) const;    // Assignment of a volume slice

    const TSliceVol&  operator =  (TRefVol v) const;           // Assignment of a volume ref
    const TSliceVol&  operator =  (TConstRefVol v) const;      // Assignment of a volume ref

    const TSliceVol&  operator =  (VLBlock k) const;           // Set to a block volume (vl_0, vl_1 ...)

    template<class T, VL_L_DIM> const TSliceVol& operator = (const T& v) const;

    // In-Place Operators
    const TSliceVol&  operator += (TConstSliceVol v) const;
    const TSliceVol&  operator -= (TConstSliceVol v) const;
    const TSliceVol&  operator *= (TConstSliceVol v) const;    // Component-wise multiply
    const TSliceVol&  operator /= (TConstSliceVol v) const;    // Component-wise divide
    const TSliceVol&  operator *= (TElt s) const;
    const TSliceVol&  operator /= (TElt s) const;

    // Volume initialisers
    void              MakeZero() const;
    void              MakeBlock(TElt k = vl_one) const;

    // Updating
    void              ReferTo(TSliceVol v);  // Replace current reference with 'v'

    // Data
    TElt*             data;
    int               cols;
    int               cspan;
    int               rows;
    int               rspan;
    int               slices;
    int               sspan;
};


// --- SliceVol Comparison Operators ------------------------------------------

bool    operator == (TConstSliceVol a, TConstSliceVol b); // All a_ijk == b_ijk?
bool    operator != (TConstSliceVol a, TConstSliceVol b); // Any a_ijk != b_ijk?
bool    operator <  (TConstSliceVol a, TConstSliceVol b); // All a_ijk <  b_ijk?
bool    operator >  (TConstSliceVol a, TConstSliceVol b); // All a_ijk >  b_ijk?
bool    operator <= (TConstSliceVol a, TConstSliceVol b); // All a_ijk <= b_ijk?
bool    operator >= (TConstSliceVol a, TConstSliceVol b); // All a_ijk >= b_ijk?

bool    is_cubic (TConstSliceVol v);                      // True if volume is cubic
bool    same_size(TConstSliceVol a, TConstSliceVol b);    // True if volumes have same size
bool    can_alias(TConstSliceVol a, TConstSliceVol b);    // True if volumes can reference the same memory

bool    compatible   (TConstSliceVol a, TConstSliceVol b);  // True if volumes have the same size, allowing for one VL_REPEAT in each axis
int     repeat_slices(TConstSliceVol a, TConstSliceVol b);  // Slice count of whichever of a or b does not have VL_REPEAT slices

// --- SliceVol Arithmetic Operators ------------------------------------------

TConstSliceVol operator + (TConstSliceVol v);

TElt    sum    (TConstSliceVol v);                         // ∑ v_i_j_k
TElt    sumsqr (TConstSliceVol v);                         // Sum of elements squared

#ifndef VL_NO_REAL
TElt    frob   (TConstSliceVol v);                         // Frobenius norm: sqrt(sumsqr(v))
#endif

// Arbitrary per-element function application. E.g., sin(v) = transformed(v, std::sin)
void    transform  (     TSliceVol v, TElt op(TElt));        // Applies 'op' to each element of v
TElt    reduced    (TConstSliceVol v, TElt op(TElt, TElt));  // Returns op applied cumulatively to each element of v: op(v000, op(v001, op(v002, ...)
TElt    reduced    (TConstSliceVol v, TElt op(TElt, TElt), TElt pre(TElt));  // As above, but pre() is applied to each element first.

// --- Sub-volume functions ---------------------------------------------------

TConstSliceVol  sub      (TConstSliceVol v, int i, int j, int k, int slices, int rows, int cols);  // slices x rows x cols block at (i, j, k)
TConstSliceVol  first    (TConstSliceVol v, int slices, int rows, int cols);  // top-upper-left slices x rows x cols block
TConstSliceVol  last     (TConstSliceVol v, int slices, int rows, int cols);  // bottom-lower-right slices x rows x cols block

TConstSliceVec  slice    (TConstSliceVol v, int j, int k);  // vector at row j, col k
TConstSliceVec  row      (TConstSliceVol v, int i, int j);  // vector at slice i, row j
TConstSliceVec  col      (TConstSliceVol v, int i, int k);  // vector at slice i, col k

TConstSliceMat  slice_x  (TConstSliceVol v, int k);         // slice (2d image/matrix) in x direction, at col k
TConstSliceMat  slice_y  (TConstSliceVol v, int j);         // slice (2d image/matrix) in y direction, at row j
TConstSliceMat  slice_z  (TConstSliceVol v, int i);         // slice (2d image/matrix) in z direction, at slice i

TConstSliceVol  repeat   (const TElt&    e, int slices, int rows, int cols);  // repeat 'elt' over the given block
TConstSliceVol  repeat   (TConstSliceVec v, int slices, int rows);            // repeat 'v' for 'rows' rows and 'slices' slices
TConstSliceVol  repeat   (TConstSliceMat m, int slices = VL_REPEAT);          // repeat 'm' over 'slices' slices

TSliceVol       sub      (TSliceVol      v, int i, int j, int k, int slices, int rows, int cols);  // slices x rows x cols block at (i, j, k)
TSliceVol       first    (TSliceVol      v, int slices, int rows, int cols);  // top-upper-left slices x rows x cols block
TSliceVol       last     (TSliceVol      v, int slices, int rows, int cols);  // bottom-lower-right slices x rows x cols block

TSliceVec       slice    (TSliceVol      v, int j, int k);  // vector at row j, col k
TSliceVec       row      (TSliceVol      v, int i, int j);  // vector at slice i, row j
TSliceVec       col      (TSliceVol      v, int i, int k);  // vector at slice i, col k

TSliceMat       slice_x  (TSliceVol      v, int k);         // slice (2d image/matrix) in x direction, at col k
TSliceMat       slice_y  (TSliceVol      v, int j);         // slice (2d image/matrix) in y direction, at row j
TSliceMat       slice_z  (TSliceVol      v, int i);         // slice (2d image/matrix) in z direction, at slice i

TConstSliceVol  repeat   (TSliceVec      v, int slices, int rows);    // repeat 'v' for 'rows' rows and 'slices' slices
TConstSliceVol  repeat   (TSliceMat      m, int slices = VL_REPEAT);  // repeat 'm' over 'slices' slices


// --- SliceVol Functions -----------------------------------------------------

void    Add          (TConstSliceVol a, TConstSliceVol b, TSliceVol result);
void    Subtract     (TConstSliceVol a, TConstSliceVol b, TSliceVol result);
void    Multiply     (TConstSliceVol a, TConstSliceVol b, TSliceVol result);  // Component-wise
void    Divide       (TConstSliceVol a, TConstSliceVol b, TSliceVol result);  // Component-wise

void    Negate       (TConstSliceVol v,         TSliceVol result);
void    Multiply     (TConstSliceVol v, TElt s, TSliceVol result);
void    MultiplyAccum(TConstSliceVol v, TElt s, TSliceVol result);
void    Divide       (TConstSliceVol v, TElt s, TSliceVol result);

TElt    Sum            (TConstSliceVol v);
TElt    InnerProduct   (TConstSliceVol a, TConstSliceVol b);
void    OuterProduct   (TConstSliceVec a, TConstSliceVec b, TConstSliceVec c, TSliceVol result);
void    HadamardProduct(TConstSliceVol a, TConstSliceVol b, TSliceVol result);

void    Absolute (TConstSliceVol v, TSliceVol result);
void    Clamp    (TSliceVol      v, TElt eps = TElt(1e-7));  // Clamp |elt| < eps to zero
int     Compare  (TConstSliceVol a, TConstSliceVol b);  // Lexicographic compare: -1/0/+1 = less/equal/greater. Note: </> operators are strict element-wise compare, this is for e.g. sorting.


// --- SliceVol Inlines -------------------------------------------------------

// TConstSliceVol

inline TConstSliceVol::TConstSliceVol() : data(0), cols(0), cspan(0), rows(0), rspan(0), slices(0), sspan(0)
{
}

inline TConstSliceVol::TConstSliceVol(int s, int r, int c, int ss, int rs, int cs, const TElt d[]) :
    data(d), cols(c), cspan(cs), rows(r), rspan(rs), slices(s), sspan(ss)
{
}

inline int TConstSliceVol::Slices() const
{
    return slices;
}

inline int TConstSliceVol::Rows() const
{
    return rows;
}

inline int TConstSliceVol::Cols() const
{
    return cols;
}

inline int TConstSliceVol::Elts() const
{
    return slices * rows * cols;
}

inline TConstSliceMat TConstSliceVol::operator [] (int i) const
{
    VL_RANGE_MSG(i, 0, slices, "(SliceVol::[i]) index out of range");

    return TConstSliceMat(rows, cols, rspan, cspan, data + i * sspan);
}

inline const TElt& TConstSliceVol::operator () (int i, int j, int k) const
{
    VL_RANGE_MSG(i, 0, slices, "(SliceVol::(i,j,k)) i index out of range");
    VL_RANGE_MSG(j, 0, rows,   "(SliceVol::(i,j,k)) j index out of range");
    VL_RANGE_MSG(k, 0, cols,   "(SliceVol::(i,j,k)) k index out of range");

    return data[i * sspan + j * rspan + k * cspan];
}

inline bool TConstSliceVol::IsNull() const
{
    return data == 0;
}

inline void TConstSliceVol::ReferTo(TConstSliceVol v)
{
    data   = v.data;
    cols   = v.cols;
    cspan  = v.cspan;
    rows   = v.rows;
    rspan  = v.rspan;
    slices = v.slices;
    sspan  = v.sspan;
}

// TSliceVol

inline TSliceVol::TSliceVol() : data(0), cols(0), cspan(0), rows(0), rspan(0), slices(0), sspan(0)
{
}

inline TSliceVol::TSliceVol(int s, int r, int c, int ss, int rs, int cs, TElt d[]) :
    data(d), cols(c), cspan(cs), rows(r), rspan(rs), slices(s), sspan(ss)
{
}

inline TSliceVol::operator TConstSliceVol() const
{
    return (TConstSliceVol&) *this;
}

inline int TSliceVol::Slices() const
{
    return slices;
}

inline int TSliceVol::Rows() const
{
    return rows;
}

inline int TSliceVol::Cols() const
{
    return cols;
}

inline int TSliceVol::Elts() const
{
    return slices * rows * cols;
}

inline TSliceMat TSliceVol::operator [] (int i) const
{
    VL_INDEX_MSG(i, slices, "(SliceVol::[i]) index out of range");

    return TSliceMat(rows, cols, rspan, cspan, data + i * sspan);
}

inline TElt& TSliceVol::operator () (int i, int j, int k) const
{
    VL_INDEX_MSG(i, slices, "(SliceVol::(i,j,k)) i index out of range");
    VL_INDEX_MSG(j, rows,   "(SliceVol::(i,j,k)) j index out of range");
    VL_INDEX_MSG(k, cols,   "(SliceVol::(i,j,k)) k index out of range");

    return data[i * sspan + j * rspan + k * cspan];
}

inline bool TSliceVol::IsNull() const
{
    return data == 0;
}

inline const TSliceVol& TSliceVol::operator = (VLBlock k) const
{
    MakeBlock(TElt(k));
    return *this;
}

template<class T, class U> inline const TSliceVol& TSliceVol::operator = (const T& v) const
{
    VL_ASSERT_MSG(v.Slices() == slices || v.Slices() == VL_REPEAT, "(SliceVol::=) Volume slices don't match");

    for (int i = 0; i < slices; i++)
        (*this)[i] = v[i];

    return *this;
}

inline void TSliceVol::ReferTo(TSliceVol v)
{
    data   = v.data;
    cols   = v.cols;
    cspan  = v.cspan;
    rows   = v.rows;
    rspan  = v.rspan;
    slices = v.slices;
    sspan  = v.sspan;
}

// Comparison Operators

inline bool operator != (TConstSliceVol a, TConstSliceVol b)
{
    return !(a == b);
}

inline bool is_cubic(TConstSliceVol v)
{
    return v.slices == v.rows && v.slices == v.cols;
}

inline bool same_size(TConstSliceVol a, TConstSliceVol b)
{
    return a.cols == b.cols && a.rows == b.rows && a.slices == b.slices;
}

inline bool compatible(TConstSliceVol a, TConstSliceVol b)
{
    bool slicesOk = (a.slices == VL_REPEAT) ? (b.slices != VL_REPEAT) : (a.slices == b.slices || b.slices == VL_REPEAT);
    bool rowsOk   = (a.rows   == VL_REPEAT) ? (b.rows   != VL_REPEAT) : (a.rows   == b.rows   || b.rows   == VL_REPEAT);
    bool colsOk   = (a.cols   == VL_REPEAT) ? (b.cols   != VL_REPEAT) : (a.cols   == b.cols   || b.cols   == VL_REPEAT);

    return slicesOk && rowsOk && colsOk;
}

inline int repeat_slices(TConstSliceVol a, TConstSliceVol b)
{
    VL_ASSERT_MSG(a.slices != VL_REPEAT || b.slices != VL_REPEAT, "(SliceVol) both volumes have VL_REPEAT slices, no slice count");

    return a.slices != VL_REPEAT ? a.slices : b.slices;
}

// Arithmetic Operators

inline TConstSliceVol operator + (TConstSliceVol v)
{
    return v;
}

inline TElt sum(TConstSliceVol v)
{
    return Sum(v);
}

inline TElt sumsqr(TConstSliceVol v)
{
    return InnerProduct(v, v);
}

#ifndef VL_NO_REAL
inline TElt frob(TConstSliceVol v)
{
    return sqrt(InnerProduct(v, v));
}
#endif

#endif
