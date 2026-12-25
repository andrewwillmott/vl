/*
    File:       Mat3.hpp

    Function:   Defines a 3 x 3 matrix.

    Copyright:  Andrew Willmott
*/

#ifndef VL_MAT3_H
#define VL_MAT3_H

#include "Vec3.hpp"


// --- Mat3 Class -------------------------------------------------------------

class TVec4;

class TMat3
{
public:
    VL_MAT_TYPE(TVec3, 3);

    // Constructors
    TMat3();
    TMat3(TElt a, TElt b, TElt c,
          TElt d, TElt e, TElt f,
          TElt g, TElt h, TElt i);
    TMat3(TVec3 v0, TVec3 v1, TVec3 v2);
    TMat3(const TMat3& m);

    TMat3(VLDiag k);
    TMat3(VLBlock k);

    explicit TMat3(TVec3 diagonal);  // diag(M) = diagonal
    explicit TMat3(const TMat2& m, TElt scale = TElt(vl_1));
    explicit TMat3(const TElt m[9]);

    template<class T, VL_M_DIM> explicit TMat3(const T& v);

    // Accessor functions
    int          Elts() const { return 9; };
    int          Rows() const { return 3; };
    int          Cols() const { return 3; };

    TVec3&       operator [] (int i);
    const TVec3& operator [] (int i) const;

    TElt&        operator () (int i, int j);
    TElt         operator () (int i, int j) const;

    TElt*        Ref();
    const TElt*  Ref() const;

    // Assignment operators
    TMat3&       operator =  (const TMat3& m);
    TMat3&       operator =  (VLDiag k);
    TMat3&       operator =  (VLBlock k);

    template<class T, VL_M_DIM> TMat3& operator = (const T& m);

    TMat3&       operator += (const TMat3& m);
    TMat3&       operator -= (const TMat3& m);
    TMat3&       operator *= (const TMat3& m);
    TMat3&       operator *= (TElt s);
    TMat3&       operator /= (TElt s);

    // Comparison operators
    bool         operator == (const TMat3& m) const; // M == N?
    bool         operator != (const TMat3& m) const; // M != N?
    bool         operator <  (const TMat3& a) const; // All m_ij <  a_ij?
    bool         operator >  (const TMat3& a) const; // All m_ij >  a_ij?
    bool         operator <= (const TMat3& a) const; // All m_ij <= a_ij?
    bool         operator >= (const TMat3& a) const; // All m_ij >= a_ij?

    // Arithmetic operators
    TMat3        operator + (const TMat3& m) const;  // M + N
    TMat3        operator - (const TMat3& m) const;  // M - N
    const TMat3& operator + () const;                // +M
    TMat3        operator - () const;                // -M
    TMat3        operator * (const TMat3& m) const;  // M * N
    TMat3        operator * (TElt s) const;          // M * s
    TMat3        operator / (TElt s) const;          // M / s

    // Initialisers
    void         MakeZero();                         // Zero matrix
    void         MakeIdentity();                     // Identity matrix
    void         MakeDiag (TVec3 d);                 // Diagonal = d, 0 otherwise
    void         MakeDiag (TElt k = vl_one);         // Diagonal = k, 0 otherwise
    void         MakeBlock(TElt k = vl_one);         // all elts = k

    // Conversion
    TMat2        AsMat2() const;

    // Data
#ifdef VL_ANON_STRUCT_POD
    TVec3 x;
    TVec3 y;
    TVec3 z;
#else
    union
    {
        TElt  elt[9];
        TVec3 row[3];
        struct { TVec3 x; TVec3 y; TVec3 z; };
        struct { TVec3 r; TVec3 g; TVec3 b; };
    };
#endif
};


// --- Matrix operators -------------------------------------------------------

TVec3& operator *= (TVec3& v, const TMat3& m);        // v *= m
TVec3  operator *  (const TMat3& m, const TVec3& v);  // m * v
TVec3  operator *  (const TVec3& v, const TMat3& m);  // v * m
TMat3  operator *  (const TElt   s, const TMat3& m);  // s * m

TVec3  col(const TMat3& m, int j);                // Return column i of 'm'
TVec3  row(const TMat3& m, int i);                // Return row i of 'm' (same as m[i])

void   set_col(TMat3& m, int j, const TVec3& v);  // Set column i of 'm'
void   set_row(TMat3& m, int i, const TVec3& v);  // Set row i of 'm' (same as m[i] = v)

TMat3  trans(const TMat3& m);                  // Transpose
TElt   trace(const TMat3& m);                  // Trace
TMat3  adj  (const TMat3& m);                  // Adjoint
TElt   det  (const TMat3& m);                  // Determinant
#ifndef VL_NO_REAL
TMat3  inv  (const TMat3& m);                  // Inverse
#endif
TMat3  abs  (const TMat3& m);                  // abs(m_ij)
TMat3  oprod(const TVec3& a, const TVec3& b);  // Outer product


// --- Inlines ----------------------------------------------------------------

inline TMat3::TMat3()
{
}

inline TMat3::TMat3
(
    TElt a, TElt b, TElt c,
    TElt d, TElt e, TElt f,
    TElt g, TElt h, TElt i
) :
    x(a, b, c),
    y(d, e, f),
    z(g, h, i)
{
}

inline TMat3::TMat3(TVec3 v0, TVec3 v1, TVec3 v2) :
    x(v0),
    y(v1),
    z(v2)
{
}

inline TMat3::TMat3(const TMat3& m) :
    x(m.x),
    y(m.y),
    z(m.z)
{
}

inline TMat3::TMat3(VLDiag k)
{
    MakeDiag(TElt(k));
}

inline TMat3::TMat3(VLBlock k)
{
    MakeBlock(TElt(k));
}

inline TMat3::TMat3(TVec3 d)
{
    MakeDiag(d);
}

inline TMat3::TMat3(const TElt ma[9])
{
    VL_ASP_DECL(Elt* elt = &x.x);
    for (int i = 0; i < 9; i++)
        elt[i] = ma[i];
}

template<class T, class U> inline TMat3::TMat3(const T& m)
{
    VL_ASSERT_MSG(m.Rows() == kMDim || m.Rows() == VL_REPEAT, "(Mat3) Matrix rows don't match");

    VL_ASP_DECL(Vec* row = &x);
    for (int i = 0; i < kMDim; i++)
        row[i] = m[i];
}

inline TVec3& TMat3::operator [] (int i)
{
    VL_RANGE_MSG(i, 0, 3, "(Mat3::[i]) index out of range");

    VL_ASP_DECL(Vec* row = &x);
    return row[i];
}

inline const TVec3& TMat3::operator [] (int i) const
{
    VL_RANGE_MSG(i, 0, 3, "(Mat3::[i]) index out of range");

    VL_ASP_DECL(const Vec* row = &x);
    return row[i];
}

inline TElt& TMat3::operator () (int i, int j)
{
    VL_RANGE_MSG(i, 0, 3, "(Mat2::(i,j)) index out of range");
    VL_RANGE_MSG(j, 0, 3, "(Mat2::(i,j)) index out of range");

    VL_ASP_DECL(Vec* row = &x);
    return row[i][j];
}

inline TElt TMat3::operator () (int i, int j) const
{
    VL_RANGE_MSG(i, 0, 3, "(Mat2::(i,j)) index out of range");
    VL_RANGE_MSG(j, 0, 3, "(Mat2::(i,j)) index out of range");

    VL_ASP_DECL(const Vec* row = &x);
    return row[i][j];
}

inline TElt* TMat3::Ref()
{
    VL_ASP_DECL(Elt* elt = &x.x);
    return elt;
}

inline const TElt* TMat3::Ref() const
{
    VL_ASP_DECL(const Elt* elt = &x.x);
    return elt;
}

inline void TMat3::MakeZero()
{
    x.x = vl_zero; x.y = vl_zero; x.z = vl_zero;
    y.x = vl_zero; y.y = vl_zero; y.z = vl_zero;
    z.x = vl_zero; z.y = vl_zero; z.z = vl_zero;
}

inline void TMat3::MakeIdentity()
{
    x.x = vl_one;     x.y = vl_zero;    x.z = vl_zero;
    y.x = vl_zero;    y.y = vl_one;     y.z = vl_zero;
    z.x = vl_zero;    z.y = vl_zero;    z.z = vl_one;
}

inline void TMat3::MakeDiag(TVec3 d)
{
    x.x = d.x;        x.y = vl_zero;    x.z = vl_zero;
    y.x = vl_zero;    y.y = d.y;        y.z = vl_zero;
    z.x = vl_zero;    z.y = vl_zero;    z.z = d.z;
}

inline void TMat3::MakeDiag(TElt k)
{
    x.x = k;          x.y = vl_zero;    x.z = vl_zero;
    y.x = vl_zero;    y.y = k;          y.z = vl_zero;
    z.x = vl_zero;    z.y = vl_zero;    z.z = k;
}

inline void TMat3::MakeBlock(TElt k)
{
    x.x = k; x.y = k; x.z = k;
    y.x = k; y.y = k; y.z = k;
    z.x = k; z.y = k; z.z = k;
}

inline TMat2 TMat3::AsMat2() const
{
    return TMat2(x.AsVec2(), y.AsVec2());
}

inline TMat3& TMat3::operator = (VLDiag k)
{
    MakeDiag(TElt(k));
    return *this;
}

inline TMat3& TMat3::operator = (VLBlock k)
{
    MakeBlock(TElt(k));
    return *this;
}

template<class T, class U> inline TMat3& TMat3::operator = (const T& m)
{
    VL_ASSERT_MSG(m.Rows() == kMDim || m.Rows() == VL_REPEAT, "(Mat3::=) Matrix rows don't match");

    VL_ASP_DECL(Vec* row = &x);
    for (int i = 0; i < kMDim; i++)
        row[i] = m[i];

   return *this;
}

inline const TMat3& TMat3::operator + () const
{
    return *this;
}

inline TMat3 operator *  (const TElt s, const TMat3& m)
{
    return m * s;
}

inline TVec3 operator * (const TMat3& m, const TVec3& v)
{
    TVec3 result;

    result.x = v.x * m.x.x + v.y * m.x.y + v.z * m.x.z;
    result.y = v.x * m.y.x + v.y * m.y.y + v.z * m.y.z;
    result.z = v.x * m.z.x + v.y * m.z.y + v.z * m.z.z;

    return result;
}

inline TVec3 operator * (const TVec3& v, const TMat3& m)
{
    TVec3 result;

    result.x = v.x * m.x.x + v.y * m.y.x + v.z * m.z.x;
    result.y = v.x * m.x.y + v.y * m.y.y + v.z * m.z.y;
    result.z = v.x * m.x.z + v.y * m.y.z + v.z * m.z.z;

    return result;
}

inline TVec3& operator *= (TVec3& v, const TMat3& m)
{
    TElt t0, t1;

    t0  = v.x * m.x.x + v.y * m.y.x + v.z * m.z.x;
    t1  = v.x * m.x.y + v.y * m.y.y + v.z * m.z.y;
    v.z = v.x * m.x.z + v.y * m.y.z + v.z * m.z.z;
    v.x = t0;
    v.y = t1;

    return v;
}

inline TVec3 col(const TMat3& m, int j)
{
    VL_INDEX(j, 3);
    return TVec3(m.x[j], m.y[j], m.z[j]);
}

inline TVec3 row(const TMat3& m, int i)
{
    VL_INDEX(i, 3);
    return m[i];
}

inline void set_col(TMat3& m, int j, const TVec3& v)
{
    VL_INDEX(j, 3);
    m.x[j] = v.x; m.y[j] = v.y; m.z[j] = v.z;
}

inline void set_row(TMat3& m, int i, const TVec3& v)
{
    VL_INDEX(i, 3);
    m[i] = v;
}

#endif
