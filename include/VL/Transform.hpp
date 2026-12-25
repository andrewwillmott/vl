/*
    File:       Transform.hpp

    Function:   Provides 2/3/4D transformation matrices.

    Copyright:  Andrew Willmott
*/

#ifndef VL_TRANSFORM_H
#define VL_TRANSFORM_H

// Vector transforms. Note: all rotations are right-handed.
TMat2 Scale2  (TElt         s);  // Scale 2D row or column vector by 's'
TMat2 Scale2  (const TVec2& s);  // Scale 2D row or column vector by 's'
TMat2 CRot2   (TElt theta);      // Rotate 2D column vector by 'theta' in radians: v' = CRot2() * v
TMat2 RRot2   (TElt theta);      // Rotate 2D row vector by 'theta' in radians: v' = v * RRot2()

TMat3 Scale3  (TElt         s);                     // Scale 3D row or col vector by 's'
TMat3 Scale3  (const TVec3& s);                     // Scale 3D row or col vector by 's'
TMat3 CRot3   (const TVec3& axis, TElt theta);      // Rotate col vector around 'axis' by 'theta' in radians
TMat3 RRot3   (const TVec3& axis, TElt theta);      // Rotate row vector around 'axis' by 'theta' in radians
TMat3 CRot3   (VLAxis       axis, TElt theta);      // Rotate col vector around 'axis' by 'theta' in radians
TMat3 RRot3   (VLAxis       axis, TElt theta);      // Rotate row vector around 'axis' by 'theta' in radians
TMat3 CRot3   (const TVec4& q);                     // Rotate col vector by quaternion 'q'
TMat3 RRot3   (const TVec4& q);                     // Rotate row vector by quaternion 'q'
TMat3 CRot3   (const TVec3& from, const TVec3& to); // Rotate col vector 'from' to vector 'to'
TMat3 RRot3   (const TVec3& from, const TVec3& to); // Rotate row vector 'from' to vector 'to'

// Point transforms via N+1-dim homogeneous transform matrices
TMat3 HScale3 (TElt          s);                    // Scale2 as 3x3 homogeneous matrix
TMat3 HScale3 (const TVec2& s2);                    // Scale2 as 3x3 homogeneous matrix
TMat3 HCRot3  (TElt theta);                         // Rot2 as 3x3 homogeneous matrix on col vectors
TMat3 HRRot3  (TElt theta);                         // Rot2 as 3x3 homogeneous matrix on row vectors
TMat3 HRot3   (const TMat2& rot);                   // [CR]Rot2 as 3x3 homogeneous matrix
TMat3 HCTrans3(const TVec2& t);                     // Given 2d translation as 3x3 homogeneous matrix on col vectors
TMat3 HRTrans3(const TVec2& t);                     // Given 2d translation as 3x3 homogeneous matrix on row vectors

TMat3 VL_MS(HCScaleRotTrans3)(TElt s, const TMat2& cr, const TVec2& t);  // Classic scale/rotate/translate in one transform.
TMat3 VL_MS(HRScaleRotTrans3)(TElt s, const TMat2& rr, const TVec2& t);  // Classic scale/rotate/translate in one transform.
TMat3 VL_MS(HCRotTrans3)     (        const TMat2& cr, const TVec2& t);  // Rotate/translate in one transform.
TMat3 VL_MS(HRRotTrans3)     (        const TMat2& rr, const TVec2& t);  // Rotate/translate in one transform.
TMat3 VL_MS(HCAbout3)        (        const TMat2& ct, const TVec2& t);  // Scale/rotate col vector about 't'. E.g., HCAbout3(CRot2(..), pivot)
TMat3 VL_MS(HRAbout3)        (        const TMat2& rt, const TVec2& t);  // Scale/rotate row vector about 't'. E.g., HRAbout3(RRot2(..), pivot)

TMat4 HScale4 (TElt         s);                     // Scale3 as 4x4 homogeneous matrix
TMat4 HScale4 (const TVec3& s3);                    // Scale3 as 4x4 homogeneous matrix
TMat4 HCRot4  (const TVec3& axis, TElt theta);      // CRot3 as 4x4 homogeneous matrix
TMat4 HRRot4  (const TVec3& axis, TElt theta);      // RRot3 as 4x4 homogeneous matrix
TMat4 HCRot4  (VLAxis       axis, TElt theta);      // CRot3 as 4x4 homogeneous matrix
TMat4 HRRot4  (VLAxis       axis, TElt theta);      // RRot3 as 4x4 homogeneous matrix
TMat4 HCRot4  (const TVec4& q);                     // CRot3 as 4x4 homogeneous matrix
TMat4 HRRot4  (const TVec4& q);                     // RRot3 as 4x4 homogeneous matrix
TMat4 HCRot4  (const TVec3& from, const TVec3& to); // CRot3 as 4x4 homogeneous matrix
TMat4 HRRot4  (const TVec3& from, const TVec3& to); // RRot3 as 4x4 homogeneous matrix
TMat4 HRot4   (const TMat3& rot);                   // [CR]Rot3 as 4x4 homogeneous matrix
TMat4 HCTrans4(const TVec3& t);                     // Given 3d translation as 4x4 homogeneous matrix on col vectors
TMat4 HRTrans4(const TVec3& t);                     // Given 3d translation as 4x4 homogeneous matrix on row vectors

TMat4 VL_MS(HCScaleRotTrans4)(TElt s, const TMat3& cr, const TVec3& t);  // Classic scale/rotate/translate in one.
TMat4 VL_MS(HRScaleRotTrans4)(TElt s, const TMat3& rr, const TVec3& t);  // Classic scale/rotate/translate in one.
TMat4 VL_MS(     HCRotTrans4)(        const TMat3& cr, const TVec3& t);  // Rotate/translate in one.
TMat4 VL_MS(     HRRotTrans4)(        const TMat3& rr, const TVec3& t);  // Rotate/translate in one.
TMat4 VL_MS(     HCAbout4)   (        const TMat3& sr, const TVec3& t);  // Scale/rotate col vector about 't'. E.g., HCAbout4(CRot3(..), pivot)
TMat4 VL_MS(     HRAbout4)   (        const TMat3& sr, const TVec3& t);  // Scale/rotate row vector about 't'. E.g., HRAbout4(RRot3(..), pivot)

TMat4 VL_MS(HCPersp4)(TElt fovDegH, TElt fovDegV, TElt near, TElt far);  // Returns col-vector perspective transform from horiz/vert fields of view, and near/far clip planes. Classic Y-up/X-right/Z-towards RHS coordinate system.
TMat4 VL_MS(HRPersp4)(TElt fovDegH, TElt fovDegV, TElt near, TElt far);  // Returns row-vector perspective transform from horiz/vert fields of view, and near/far clip planes. Classic Y-up/X-right/Z-towards RHS coordinate system.


// Fast inverses
TMat2 InvRot2(const TMat2& R);     // Returns inverse assuming R is a rotation
TMat3 InvRot3(const TMat3& R);     // Returns inverse assuming R is a rotation

// Fast inverses for rigid transforms: combinations of rotations, translations, and uniform scalings. (Strictly speaking, scale makes it a similarity transform, but in graphics work 'rigid' is more familiar.)
// Note: these will also work with non-uniform scale, but only if it is the first transform in the chain.
TMat3 InvHCRigid(const TMat3& M);  // Returns inverse assuming M is a rigid transform of col vectors
TMat3 InvHRRigid(const TMat3& M);  // Returns inverse assuming M is a rigid transform of row vectors
TMat4 InvHCRigid(const TMat4& M);  // Returns inverse assuming M is a rigid transform of col vectors
TMat4 InvHRRigid(const TMat4& M);  // Returns inverse assuming M is a rigid transform of row vectors

// Inverses for homogenous transforms that include arbitrary non-uniform scales, shears, and reflections
TMat3 InvHCAffine(const TMat3& M); // Returns inverse assuming M is an affine transform of col vectors
TMat3 InvHRAffine(const TMat3& M); // Returns inverse assuming M is an affine transform of row vectors
TMat4 InvHCAffine(const TMat4& M); // Returns inverse assuming M is an affine transform of col vectors
TMat4 InvHRAffine(const TMat4& M); // Returns inverse assuming M is an affine transform of row vectors

TMat4 InvHPersp (const TMat4& P);  // Returns inverse assuming P is a classic perspective matrix: only xx, yy, zw, wz and potentially zz are non-zero.
                                   // Use on the direct result of H[CR]Persp, but not when combined with any other transform.

// Convenience routines for transforming points: Apply = affine (S/R/T), Proj = full perspective transform.
TVec2 HApply(TVec2 v, const TMat3& m);  // Apply affine transform 'm' to row-vector 'v'
TVec3 HApply(TVec3 v, const TMat4& m);  // Apply affine transform 'm' to row-vector 'v'
TVec2 HApply(const TMat3& m, TVec2 v);  // Apply affine transform 'm' to col-vector 'v'
TVec3 HApply(const TMat4& m, TVec3 v);  // Apply affine transform 'm' to col-vector 'v'

TVec2 HProj(TVec2 v, const TMat3& m);   // Apply projective transform 'm' to row-vector 'v'
TVec3 HProj(TVec3 v, const TMat4& m);   // Apply projective transform 'm' to row-vector 'v'
TVec2 HProj(const TMat3& m, TVec2 v);   // Apply projective transform 'm' to col-vector 'v'
TVec3 HProj(const TMat4& m, TVec3 v);   // Apply projective transform 'm' to col-vector 'v'


// --- Inlines ----------------------------------------------------------------

inline TMat2 Scale2(TElt s)
{
    return TMat2(TVec2(s));
}

inline TMat2 Scale2(const TVec2& sv)
{
    return TMat2(sv);
}

inline TMat3 CRot3(const TQuat& q)
{
    return CRotFromQuat(q);
}

inline TMat3 RRot3(const TQuat& q)
{
    return RRotFromQuat(q);
}

inline TMat3 Scale3(TElt s)
{
    return TMat3(TVec3(s));
}

inline TMat3 Scale3(const TVec3& sv)
{
    return TMat3(sv);
}

inline TMat3 HScale3(TElt s)
{
    return TMat3(TVec3(s, s, TElt(1)));
}

inline TMat3 HScale3(const TVec2& sv)
{
    return TMat3(TVec3(sv, TElt(1)));
}

inline TMat3 HRot3(const TMat2& rot)
{
    return TMat3(rot, TElt(1));
}

inline TMat4 HScale4(TElt s)
{
    return TMat4(TVec4(s, s, s, TElt(1)));
}

inline TMat4 HScale4(const TVec3& sv)
{
    return TMat4(TVec4(sv, TElt(1)));
}

inline TMat4 HCRot4(const TQuat& q)
{
    return TMat4(CRotFromQuat(q));
}

inline TMat4 HRRot4(const TQuat& q)
{
    return TMat4(RRotFromQuat(q));
}

inline TMat4 HRot4(const TMat3& rot)
{
    return TMat4(rot, TElt(1));
}

inline TMat3 VL_MS(HCScaleRotTrans3)(TElt s, const TMat2& cr, const TVec2& t)
{
    TMat3 result(s * cr);
    result.x.z = t.x;
    result.y.z = t.y;
    return result;
}

inline TMat3 VL_MS(HRScaleRotTrans3)(TElt s, const TMat2& rr, const TVec2& t)
{
    TMat3 result(s * rr);
    result.z.xy = t;
    return result;
}

inline TMat3 VL_MS(HCRotTrans3)(const TMat2& cr, const TVec2& t)
{
    TMat3 result(cr);
    result.x.z = t.x;
    result.y.z = t.y;
    return result;
}

inline TMat3 VL_MS(HRRotTrans3)(const TMat2& rr, const TVec2& t)
{
    TMat3 result(rr);
    result.z.xy = t;
    return result;
}

inline TMat4 VL_MS(HCScaleRotTrans4)(TElt s, const TMat3& cr, const TVec3& t)
{
    TMat4 result(s * cr);
    result.x.w = t.x;
    result.y.w = t.y;
    result.z.w = t.z;
    return result;
}

inline TMat4 VL_MS(HRScaleRotTrans4)(TElt s, const TMat3& rr, const TVec3& t)
{
    TMat4 result(s * rr);
    result.w.xyz = t;
    return result;
}

inline TMat4 VL_MS(HCRotTrans4)(const TMat3& cr, const TVec3& t)
{
    TMat4 result(cr);
    result.x.w = t.x;
    result.y.w = t.y;
    result.z.w = t.z;
    return result;
}

inline TMat4 VL_MS(HRRotTrans4)(const TMat3& rr, const TVec3& t)
{
    TMat4 result(rr);
    result.w.xyz = t;
    return result;
}

inline TMat2 InvRot2(const TMat2& M)
{
    return trans(M);
}

inline TMat3 InvRot3(const TMat3& M)
{
    return trans(M);
}

inline TVec2 HApply(TVec2 v, const TMat3& m)
{
    return v.x * m.x.AsVec2() + v.y * m.y.AsVec2() + m.z.AsVec2();
}

inline TVec3 HApply(TVec3 v, const TMat4& m)
{
    return v.x * m.x.AsVec3() + v.y * m.y.AsVec3() + v.z * m.z.AsVec3() + m.w.AsVec3();
}

inline TVec2 HApply(const TMat3& m, TVec2 v)
{
    return TVec2(dot(m.x.AsVec2(), v) + m.x.z, dot(m.y.AsVec2(), v) + m.y.z);
}

inline TVec3 HApply(const TMat4& m, TVec3 v)
{
    return TVec3(dot(m.x.AsVec3(), v) + m.x.w, dot(m.y.AsVec3(), v) + m.y.w, dot(m.z.AsVec3(), v) + m.z.w);
}

inline TVec2 HProj(TVec2 v, const TMat3& m)
{
    TVec3 hv = v.x * m.x + v.y * m.y + m.z;
    return proj(hv);
}

inline TVec3 HProj(TVec3 v, const TMat4& m)
{
    TVec4 hv = v.x * m.x + v.y * m.y + v.z * m.z + m.w;
    return proj(hv);
}

inline TVec2 HProj(const TMat3& m, TVec2 v)
{
    TVec3 hv(dot(m.x.AsVec2(), v) + m.x.z, dot(m.y.AsVec2(), v) + m.y.z, dot(m.z.AsVec2(), v) + m.z.z);
    return proj(hv);
}

inline TVec3 HProj(const TMat4& m, TVec3 v)
{
    TVec4 hv(dot(m.x.AsVec3(), v) + m.x.w, dot(m.y.AsVec3(), v) + m.y.w, dot(m.z.AsVec3(), v) + m.z.w, dot(m.w.AsVec3(), v) + m.w.w);
    return proj(hv);
}

#endif
