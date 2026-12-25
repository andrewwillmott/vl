/*
    File:       Mixed.hpp

    Function:   Provides 'mixed' operations that allow matrices of one type to
                be used to transform vectors of another. This can be useful if
                you want to keep your data in a lower precision format (e.g.,
                float) for space reasons, but use a high-precision format (e.g.,
                double) for transformations for accuracy.

                The operations defined here are the various flavours of
                matrix/vector multiplication, and the necessary dot
                products to implement those.

    Copyright:  Andrew Willmott
*/

#ifdef VL_VEC2_H
    // matrix-vector multiplications
    TVec2&  operator *= (TVec2& v, const TMat2& m);
    TVec2   operator *  (const TMat2& m, const TVec2& v);
    TVec2   operator *  (const TVec2& v, const TMat2& m);

    TVec3&  operator *= (TVec3& v, const TMat3& m);
    TVec3   operator *  (const TMat3& m, const TVec3& v);
    TVec3   operator *  (const TVec3& v, const TMat3& m);

    TVec4   operator *  (const TMat4& m, const TVec4& v);
    TVec4   operator *  (const TVec4& v, const TMat4& m);
    TVec4&  operator *= (TVec4& a, const TMat4& m);
#endif

#ifdef VL_VEC_H
    TMElt dot(TMConstRefVec a, TConstRefVec b);  // v . a

    TVec    operator *  (TConstRefMat m, TConstRefVec v);
    TVec    operator *  (TConstRefVec v, TConstRefMat m);
    TRefVec operator *= (TRefVec      v, TConstRefMat m);

    void Multiply     (TConstRefMat  m, TConstRefVec v, TRefVec result);
    void Multiply     (TConstRefVec  v, TConstRefMat m, TRefVec result);
    void MultiplyAccum(TMConstRefVec v, const TElt s, TRefVec result);
    void OuterProduct (TConstRefVec  a, TConstRefVec b, TRefMat result);

    TVec      operator *  (TConstSliceMat m, TConstSliceVec v);
    TVec      operator *  (TConstSliceVec v, TConstSliceMat m);
    TSliceVec operator *= (TSliceVec      v, TConstSliceMat m);
#endif


// --- Inlines ----------------------------------------------------------------

#ifdef VL_VEC2_H

inline TVec2 operator * (const TMat2& m, const TVec2& v)
{
    TVec2 result;

    result.x = TElt(m.x.x * v.x + m.x.y * v.y);
    result.y = TElt(m.y.x * v.x + m.y.y * v.y);

    return result;
}

inline TVec2 operator * (const TVec2& v, const TMat2& m)
{
    TVec2 result;

    result.x = TElt(v.x * m.x.x + v.y * m.y.x);
    result.y = TElt(v.x * m.x.y + v.y * m.y.y);

    return result;
}

inline TVec2& operator *= (TVec2& v, const TMat2& m)
{
    TElt t;

    t   = TElt(v.x * m.x.x + v.y * m.y.x);
    v.y = TElt(v.x * m.x.y + v.y * m.y.y);
    v.x = t;

    return v;
}

inline TVec3 operator * (const TMat3& m, const TVec3& v)
{
    TVec3 result;

    result.x = TElt(v.x * m.x.x + v.y * m.x.y + v.z * m.x.z);
    result.y = TElt(v.x * m.y.x + v.y * m.y.y + v.z * m.y.z);
    result.z = TElt(v.x * m.z.x + v.y * m.z.y + v.z * m.z.z);

    return result;
}

inline TVec3 operator * (const TVec3& v, const TMat3& m)
{
    TVec3 result;

    result.x = TElt(v.x * m.x.x + v.y * m.y.x + v.z * m.z.x);
    result.y = TElt(v.x * m.x.y + v.y * m.y.y + v.z * m.z.y);
    result.z = TElt(v.x * m.x.z + v.y * m.y.z + v.z * m.z.z);

    return result;
}

inline TVec3& operator *= (TVec3& v, const TMat3& m)
{
    TElt t0, t1;

    t0  = TElt(v.x * m.x.x + v.y * m.y.x + v.z * m.z.x);
    t1  = TElt(v.x * m.x.y + v.y * m.y.y + v.z * m.z.y);
    v.z = TElt(v.x * m.x.z + v.y * m.y.z + v.z * m.z.z);
    v.x = t0;
    v.y = t1;

    return v;
}

#endif
