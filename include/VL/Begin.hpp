/*
    File:       Begin.hpp

    Function:   Initial header file for the VL library. Provides macro
                definitions such that the library can be templated by type.

    Copyright:  Andrew Willmott
 */

#ifndef VL_H
#define VL_H

#define VL_VERSION "3.2.0"
#define VL_VER_NUM 30200

/*
    This header file is included before any other when compiling VL. Its purpose
    is to translate the types that VL is templated on (TElt, TVec2, TVec3,
    etc.), replacing them with real types. In this way the same code can be used
    to compile float-based, double-based, and other type-based versions of the
    vector and matrix routines.

    VL.hpp expects VL_V_ELT and VL_M_ELT to be set to the element types for
    vectors and matrices respectively, and the VL_VS and VL_MS macros to
    append a suffix indicating the vector or matrix type to their arguments.

    See VLf.hpp, and VLfd.hpp for examples of how this facility is used.
*/

#include <VLConfig.hpp>  // angle brackets to work around MSVC looking up in parent directories.
#include "Defs.hpp"

#include <cmath>  // TODO: could use tgmath.hpp instead to work around MSVC

#ifndef VL_V_ELT
    #error "VL base type not defined!"
#endif

#ifndef VL_VS
    #define VL_VS(X) X
#endif

#ifndef VL_M_ELT
    #define VL_M_ELT VL_V_ELT
    #define VL_MS(X) VL_VS(X)
#endif

#define VL_CS(NAME) VL_PREFIX(VL_VS(vl), NAME)

#define TElt            VL_V_ELT
#define TMElt           VL_M_ELT

#define TVec2           VL_VS(Vec2)
#define TMat2           VL_MS(Mat2)

#define TVec3           VL_VS(Vec3)
#define TMat3           VL_MS(Mat3)

#define TVec4           VL_VS(Vec4)
#define TQuat           VL_VS(Quat)
#define TMat4           VL_MS(Mat4)

#define TVec            VL_VS(Vec)
#define TRefVec         VL_VS(RefVec)
#define TSliceVec       VL_VS(SliceVec)
#define TConstVec       VL_VS(ConstVec)
#define TConstRefVec    VL_VS(ConstRefVec)
#define TConstSliceVec  VL_VS(ConstSliceVec)

#define TMVec           VL_MS(Vec)
#define TMRefVec        VL_MS(RefVec)
#define TMSliceVec      VL_MS(SliceVec)
#define TMConstVec      VL_MS(ConstVec)
#define TMConstRefVec   VL_MS(ConstRefVec)
#define TMConstSliceVec VL_MS(ConstSliceVec)

#define TMat            VL_MS(Mat)
#define TRefMat         VL_MS(RefMat)
#define TSliceMat       VL_MS(SliceMat)
#define TConstMat       VL_MS(ConstMat)
#define TConstRefMat    VL_MS(ConstRefMat)
#define TConstSliceMat  VL_MS(ConstSliceMat)

#define TVol            VL_MS(Vol)
#define TRefVol         VL_MS(RefVol)
#define TSliceVol       VL_MS(SliceVol)
#define TConstVol       VL_MS(ConstVol)
#define TConstRefVol    VL_MS(ConstRefVol)
#define TConstSliceVol  VL_MS(ConstSliceVol)

#define Scale2          VL_MS(Scale2)
#define CRot2           VL_MS(CRot2 )
#define RRot2           VL_MS(RRot2 )

#define Scale3          VL_MS(Scale3)
#define CRot3           VL_MS(CRot3 )
#define RRot3           VL_MS(RRot3 )
#define Rot3            VL_MS(Rot3  )

#define HScale3         VL_MS(HScale3 )
#define HCRot3          VL_MS(HCRot3  )
#define HRRot3          VL_MS(HRRot3  )
#define HRot3           VL_MS(HRot3   )
#define HCTrans3        VL_MS(HCTrans3)
#define HRTrans3        VL_MS(HRTrans3)

#define HScale4         VL_MS(HScale4 )
#define HCRot4          VL_MS(HCRot4  )
#define HRRot4          VL_MS(HRRot4  )
#define HRot4           VL_MS(HRot4   )
#define HCTrans4        VL_MS(HCTrans4)
#define HRTrans4        VL_MS(HRTrans4)

#include "Math.hpp"

VL_NS_BEGIN

#endif
