/*
    File:       VolRef.hpp

    Function:   Defines a generic volume reference.

    Copyright:  Andrew Willmott
 */

#ifndef VL_VOL_REF_H
#define VL_VOL_REF_H

#include "VolSlice.hpp"
#include "MatRef.hpp"


// --- RefVol Classes ---------------------------------------------------------

class TConstRefVol
// Reference to a constant volume -- use this rather than const Vol&
{
public:
    VL_VOLN_TYPE(TConstRefMat);

    // Constructors
                                  TConstRefVol();
                                  TConstRefVol(int slices, int rows, int cols, const TElt data[]);  // Create reference volume
    template<int S, int R, int C> TConstRefVol(const TElt (&array)[S][R][C]); // Convenience C array wrapper

    operator TConstSliceVol() const;

    // Accessor methods
    int           Slices() const;
    int           Rows()   const;
    int           Cols()   const;
    int           Elts()   const;                           // Total element count = slices x rows x cols

    TConstRefMat  operator [] (int i) const;                // Indexing by slice
    const TElt&   operator () (int i, int j, int k) const;  // Indexing by element

    const TElt*   Ref() const;                  // Return pointer to data
    bool          IsNull() const;               // True if we've not been initialised
    TConstRefVec  AsVec() const;                // Represent as vector of size 'Elts()'
    TConstRefMat  AsMat() const;                // Represent as matrix of (slices x rows) x cols.

    // Updating
    void          ReferTo(TConstRefVol v);      // Replace current reference with 'v'

    // Data
    const TElt*   data;
    int           cols;
    int           rows;
    int           slices;

    // Prevent assignment
    void operator = (TConstRefVol) = delete;
};


class TRefVol
// Reference to a writable volume -- use this rather than Vol& or Vol*
{
public:
    VL_VOLN_TYPE(TRefMat);

    // Constructors
                                  TRefVol();
                                  TRefVol(int slices, int rows, int cols, TElt data[]); // Initialise reference to 'data'
    template<int S, int R, int C> TRefVol(TElt (&array)[S][R][C]);                       // Convenience C array wrapper

    operator TConstRefVol() const;
    operator TSliceVol() const;

    // Accessor methods
    int            Slices() const;
    int            Rows()   const;
    int            Cols()   const;
    int            Elts()   const;                           // Total element count = slices x rows x cols

    TRefMat        operator [] (int i) const;                // Indexing by slice
    TElt&          operator () (int i, int j, int k) const;  // Indexing by element

    TElt*          Ref() const;                    // Return pointer to data
    bool           IsNull() const;                 // True if we've not been initialised
    TRefVec        AsVec() const;                  // Represent as vector
    TRefMat        AsMat() const;                  // Represent as matrix of (slices x rows) x cols.

    // Assignment operators
    const TRefVol& operator =  (const TRefVol& v) const; // Necessary to avoid default shallow copy behaviour
    const TRefVol& operator =  (TConstRefVol   v) const; // Assign from dense volume
    const TRefVol& operator =  (TConstSliceVol v) const; // Assign from volume slice

    const TRefVol& operator =  (VLBlock k) const;        // Set to a block volume (vl_0, vl_1 ...)

    template<class T, VL_L_DIM> const TRefVol& operator = (const T& v) const;

    // In-Place Operators
    const TRefVol& operator += (TConstRefVol v) const;
    const TRefVol& operator -= (TConstRefVol v) const;
    const TRefVol& operator *= (TConstRefVol v) const;   // Component-wise multiply
    const TRefVol& operator /= (TConstRefVol v) const;   // Component-wise divide
    const TRefVol& operator *= (TElt s) const;
    const TRefVol& operator /= (TElt s) const;

    // Volume initialisers
    void           MakeZero() const;
    void           MakeBlock(TElt k = vl_one) const;

    // Updating
    void           ReferTo(TRefVol v);             // Replace current reference with 'v'

    // Data
    TElt*          data;
    int            cols;
    int            rows;
    int            slices;
};


// --- RefVol Comparison Operators --------------------------------------------

bool    operator == (TConstRefVol a, TConstRefVol b); // All a_ijk == b_ijk?
bool    operator != (TConstRefVol a, TConstRefVol b); // Any a_ijk != b_ijk?
bool    operator <  (TConstRefVol a, TConstRefVol b); // All a_ijk <  b_ijk?
bool    operator >  (TConstRefVol a, TConstRefVol b); // All a_ijk >  b_ijk?
bool    operator <= (TConstRefVol a, TConstRefVol b); // All a_ijk <= b_ijk?
bool    operator >= (TConstRefVol a, TConstRefVol b); // All a_ijk >= b_ijk?

bool    is_cubic (TConstRefVol v);                    // True if volume is cubic
bool    same_size(TConstRefVol a, TConstRefVol b);    // True if volumes have same size
bool    can_alias(TConstRefVol a, TConstRefVol b);    // True if volumes can reference the same memory

// --- RefVol Arithmetic Operators --------------------------------------------

TConstRefVol operator + (TConstRefVol v);

TElt    sum    (TConstRefVol v);                           // ∑ v_i_j_k
TElt    sumsqr (TConstRefVol v);                           // Sum of elements squared

#ifndef VL_NO_REAL
TElt    frob   (TConstRefVol v);                           // Frobenius norm: sqrt(sumsqr(v))
#endif

// Arbitrary per-element function application. E.g., sin(v) = transformed(v, std::sin)
void    transform  (     TRefVol v, TElt op(TElt));        // Applies 'op' to each element of v
TElt    reduced    (TConstRefVol v, TElt op(TElt, TElt));  // Returns op applied cumulatively to each element of v: op(v000, op(v001, op(v002, ...)
TElt    reduced    (TConstRefVol v, TElt op(TElt, TElt), TElt pre(TElt));  // As above, but pre() is applied to each element first.

// --- Sub-volume functions ---------------------------------------------------

TConstRefVol  sub      (TConstRefVol v, int i, int slices);  // returns sub volume (slices only)
TConstRefVol  first    (TConstRefVol v, int slices);         // returns first (top) slices of volume
TConstRefVol  last     (TConstRefVol v, int slices);         // returns last (bottom) slices of volume

TRefVol       sub      (TRefVol      v, int i, int slices);  // returns sub volume (slices only)
TRefVol       first    (TRefVol      v, int slices);         // returns first (top) slices of volume
TRefVol       last     (TRefVol      v, int slices);         // returns last (bottom) slices of volume

// --- RefVol Functions -------------------------------------------------------

void    Add          (TConstRefVol a, TConstRefVol b, TRefVol result);
void    Subtract     (TConstRefVol a, TConstRefVol b, TRefVol result);
void    Multiply     (TConstRefVol a, TConstRefVol b, TRefVol result);  // Component-wise
void    Divide       (TConstRefVol a, TConstRefVol b, TRefVol result);

void    Negate       (TConstRefVol v,         TRefVol result);
void    Multiply     (TConstRefVol v, TElt s, TRefVol result);
void    MultiplyAccum(TConstRefVol v, TElt s, TRefVol result);
void    Divide       (TConstRefVol v, TElt s, TRefVol result);

TElt    Sum            (TConstRefVol v);
TElt    InnerProduct   (TConstRefVol a, TConstRefVol b);
void    OuterProduct   (TConstRefVec a, TConstRefVec b, TConstRefVec c, TRefVol result);
void    HadamardProduct(TConstRefVol a, TConstRefVol b, TRefVol result);

void    Absolute (TConstRefVol v, TRefVol result);
void    Clamp    (TRefVol      v, TElt eps = TElt(1e-7));  // Clamp |elt| < eps to zero
int     Compare  (TConstRefVol a, TConstRefVol b);  // Lexicographic compare: -1/0/+1 = less/equal/greater. Note: </> operators are strict element-wise compare, this is for e.g. sorting.


// --- RefVol Inlines ---------------------------------------------------------

// TConstRefVol

inline TConstRefVol::TConstRefVol() : data(0), cols(0), rows(0), slices(0)
{
}

inline TConstRefVol::TConstRefVol(int s, int r, int c, const TElt d[]) :
    data(d), cols(c), rows(r), slices(s)
{
}

template<int SLICES, int ROWS, int COLS> inline TConstRefVol::TConstRefVol(const TElt (&array)[SLICES][ROWS][COLS]) :
    data(array[0][0]), cols(COLS), rows(ROWS), slices(SLICES)
{
}

inline TConstRefVol::operator TConstSliceVol() const
{
    return TConstSliceVol(slices, rows, cols, rows * cols, cols, 1, data);
}

inline int TConstRefVol::Slices() const
{
    return slices;
}

inline int TConstRefVol::Rows() const
{
    return rows;
}

inline int TConstRefVol::Cols() const
{
    return cols;
}

inline int TConstRefVol::Elts() const
{
    return slices * rows * cols;
}

inline TConstRefMat TConstRefVol::operator [] (int i) const
{
    VL_INDEX_MSG(i, slices, "(Vol::[i]) i index out of range");

    return TConstRefMat(rows, cols, data + i * rows * cols);
}

inline const TElt& TConstRefVol::operator () (int i, int j, int k) const
{
    VL_INDEX_MSG(i, slices, "(Vol::(i,j,k)) i index out of range");
    VL_INDEX_MSG(j, rows,   "(Vol::(i,j,k)) j index out of range");
    VL_INDEX_MSG(k, cols,   "(Vol::(i,j,k)) k index out of range");

    return data[(i * rows + j) * cols + k];
}

inline const TElt* TConstRefVol::Ref() const
{
    return data;
}

inline bool TConstRefVol::IsNull() const
{
    return data == 0;
}

inline TConstRefVec TConstRefVol::AsVec() const
{
    return TConstRefVec(Elts(), data);
}

inline TConstRefMat TConstRefVol::AsMat() const
{
    return TConstRefMat(slices * rows, cols, data);
}

inline void TConstRefVol::ReferTo(TConstRefVol v)
{
    data   = v.data;
    cols   = v.cols;
    rows   = v.rows;
    slices = v.slices;
}


// TRefVol

inline TRefVol::TRefVol() : data(0), cols(0), rows(0), slices(0)
{
}

inline TRefVol::TRefVol(int s, int r, int c, TElt d[]) :
    data(d), cols(c), rows(r), slices(s)
{
}

template<int SLICES, int ROWS, int COLS> inline TRefVol::TRefVol(TElt (&array)[SLICES][ROWS][COLS]) :
    data(array[0][0]), cols(COLS), rows(ROWS), slices(SLICES)
{
}

inline TRefVol::operator TConstRefVol() const
{
    return (TConstRefVol&) *this;
}

inline TRefVol::operator TSliceVol() const
{
    return TSliceVol(slices, rows, cols, rows * cols, cols, 1, data);
}

inline int TRefVol::Slices() const
{
    return slices;
}

inline int TRefVol::Rows() const
{
    return rows;
}

inline int TRefVol::Cols() const
{
    return cols;
}

inline int TRefVol::Elts() const
{
    return slices * rows * cols;
}

inline TRefMat TRefVol::operator [] (int i) const
{
    VL_INDEX_MSG(i, slices, "(Vol::[i]) i index out of range");

    return TRefMat(rows, cols, data + i * rows * cols);
}

inline TElt& TRefVol::operator () (int i, int j, int k) const
{
    VL_INDEX_MSG(i, slices, "(Vol::(i,j,k)) i index out of range");
    VL_INDEX_MSG(j, rows,   "(Vol::(i,j,k)) j index out of range");
    VL_INDEX_MSG(k, cols,   "(Vol::(i,j,k)) k index out of range");

    return data[(i * rows + j) * cols + k];
}

inline TElt* TRefVol::Ref() const
{
    return data;
}

inline bool TRefVol::IsNull() const
{
    return data == 0;
}

inline TRefVec TRefVol::AsVec() const
{
    return TRefVec(Elts(), data);
}

inline TRefMat TRefVol::AsMat() const
{
    return TRefMat(slices * rows, cols, data);
}

inline const TRefVol& TRefVol::operator = (VLBlock k) const
{
    MakeBlock(TElt(k));
    return *this;
}

template<class T, class U> inline const TRefVol& TRefVol::operator = (const T& v) const
{
    VL_ASSERT_MSG(v.Slices() == slices || v.Slices() == VL_REPEAT, "(Vol::=) Volume slices don't match");

    for (int i = 0; i < slices; i++)
        (*this)[i] = v[i];

    return *this;
}

inline void TRefVol::ReferTo(TRefVol v)
{
    data   = v.data;
    cols   = v.cols;
    rows   = v.rows;
    slices = v.slices;
}


// Comparison Operators

inline bool operator == (TConstRefVol a, TConstRefVol b)
{
    VL_ASSERT_MSG(same_size(a, b), "(Vol::==) Volume dimensions don't match");

    return a.AsVec() == b.AsVec();
}

inline bool operator != (TConstRefVol a, TConstRefVol b)
{
    VL_ASSERT_MSG(same_size(a, b), "(Vol::!=) Volume dimensions don't match");

    return a.AsVec() != b.AsVec();
}

inline bool operator <  (TConstRefVol a, TConstRefVol b)
{
    VL_ASSERT_MSG(same_size(a, b), "(Vol::<) Volume dimensions don't match");

    return a.AsVec() < b.AsVec();
}

inline bool operator >  (TConstRefVol a, TConstRefVol b)
{
    VL_ASSERT_MSG(same_size(a, b), "(Vol::>) Volume dimensions don't match");

    return a.AsVec() > b.AsVec();
}

inline bool operator <= (TConstRefVol a, TConstRefVol b)
{
    VL_ASSERT_MSG(same_size(a, b), "(Vol::<=) Volume dimensions don't match");

    return a.AsVec() <= b.AsVec();
}

inline bool operator >= (TConstRefVol a, TConstRefVol b)
{
    VL_ASSERT_MSG(same_size(a, b), "(Vol::>=) Volume dimensions don't match");

    return a.AsVec() >= b.AsVec();
}

inline bool is_cubic(TConstRefVol v)
{
    return v.slices == v.rows && v.slices == v.cols;
}

inline bool same_size(TConstRefVol a, TConstRefVol b)
{
    return a.cols == b.cols && a.rows == b.rows && a.slices == b.slices;
}

inline bool can_alias(TConstRefVol a, TConstRefVol b)
{
    if (a.IsNull() || b.IsNull())
        return false;

    return a.data < b.data + b.Elts() && b.data < a.data + a.Elts();
}

// Arithmetic Operators

inline TConstRefVol operator + (TConstRefVol v)
{
    return v;
}

inline TElt sum(TConstRefVol v)
{
    return Sum(v.AsVec());
}

inline TElt sumsqr(TConstRefVol v)
{
    return InnerProduct(v.AsVec(), v.AsVec());
}

#ifndef VL_NO_REAL
inline TElt frob(TConstRefVol v)
{
    return sqrt(InnerProduct(v.AsVec(), v.AsVec()));
}
#endif

inline void transform(TRefVol v, TElt f(TElt))
{
    for (int i = 0, n = v.Elts(); i < n; i++)
        v.data[i] = f(v.data[i]);
}

inline TElt reduced(TConstRefVol v, TElt f(TElt, TElt))
{
    return reduced(v.AsVec(), f);
}

inline TElt reduced(TConstRefVol v, TElt f(TElt, TElt), TElt pre(TElt))
{
    return reduced(v.AsVec(), f, pre);
}

// Sub-volume functions

inline TConstRefVol sub(TConstRefVol v, int i, int slices)
{
    VL_ASSERT_MSG(i >= 0 && slices >= 0 && i + slices <= v.slices, "(sub(Vol)) illegal subset of volume");

    return TConstRefVol(slices, v.rows, v.cols, v.data + i * v.rows * v.cols);
}

inline TConstRefVol first(TConstRefVol v, int slices)
{
    VL_ASSERT_MSG(slices >= 0 && slices <= v.slices, "(first(Vol)) illegal subset of volume");

    return TConstRefVol(slices, v.rows, v.cols, v.data);
}

inline TConstRefVol last(TConstRefVol v, int slices)
{
    VL_ASSERT_MSG(slices >= 0 && slices <= v.slices, "(last(Vol)) illegal subset of volume");

    return TConstRefVol(slices, v.rows, v.cols, v.data + (v.slices - slices) * v.rows * v.cols);
}

inline TRefVol sub(TRefVol v, int i, int slices)
{
    VL_ASSERT_MSG(i >= 0 && slices >= 0 && i + slices <= v.slices, "(sub(Vol)) illegal subset of volume");

    return TRefVol(slices, v.rows, v.cols, v.data + i * v.rows * v.cols);
}

inline TRefVol first(TRefVol v, int slices)
{
    VL_ASSERT_MSG(slices >= 0 && slices <= v.slices, "(first(Vol)) illegal subset of volume");

    return TRefVol(slices, v.rows, v.cols, v.data);
}

inline TRefVol last(TRefVol v, int slices)
{
    VL_ASSERT_MSG(slices >= 0 && slices <= v.slices, "(last(Vol)) illegal subset of volume");

    return TRefVol(slices, v.rows, v.cols, v.data + (v.slices - slices) * v.rows * v.cols);
}

// Interop

#include "Ops.hpp"

inline TConstSliceVol gen(TConstRefVol v) { return TConstSliceVol(v); }
inline      TSliceVol gen(     TRefVol v) { return      TSliceVol(v); }

VL_OPS_INTEROP1(TSliceVol, TConstRefVol, TSliceVol, TConstSliceVol)
VL_OPS_INTEROP1(TRefVol, TConstSliceVol, TSliceVol, TConstSliceVol)

#endif
