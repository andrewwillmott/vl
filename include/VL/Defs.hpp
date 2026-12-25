/*
    File:       Defs.hpp

    Function:   Various top-level definitions for VL.

    Copyright:  Andrew Willmott
*/

#ifndef VL_DEFS_H
#define VL_DEFS_H

#ifdef VL_NS
    #define VL_NS_BEGIN namespace VL_NS {
    #define VL_NS_END   }
#else
    #define VL_NS_BEGIN
    #define VL_NS_END
#endif

// Used to allow repeated elements with a stride of zero -- see repeat()
#define VL_REPEAT 0x7FFFFFFF

#define VL_PREFIX_(PREFIX, NAME) PREFIX ## _ ## NAME
#define VL_PREFIX(PREFIX, NAME) VL_PREFIX_(PREFIX, NAME)

// Assertions

#ifndef VL_ASSERT_FULL
    #ifdef VL_DEBUG
        #include <assert.h>
        #define VL_ASSERT_FULL(M_TYPE, M_B, ...) assert(M_B)
    #else
        #define VL_ASSERT_FULL(M_TYPE, M_B, ...)
    #endif
    #define VL_EXPECT_FULL(M_TYPE, M_B, ...) (void)(M_B)
#endif

#define VL_ASSERT_MSG(M_B, ...) VL_ASSERT_FULL("Assert Error", M_B, __VA_ARGS__)
#define VL_EXPECT_MSG(M_B, ...) VL_EXPECT_FULL("Warning", M_B, __VA_ARGS__)
#define VL_INDEX_MSG(M_I, M_N, ...) VL_ASSERT_FULL("Index Error", (unsigned int)(M_I) < (unsigned int)(M_N), __VA_ARGS__)
#define VL_RANGE_MSG(M_I, M_MIN, M_MAX, ...) VL_ASSERT_FULL("Range Error", ((M_MIN) <= (M_I) && (M_I) < (M_MAX)), __VA_ARGS__)
#define VL_ERROR(...) VL_ASSERT_FULL("Error", false, __VA_ARGS__)
#define VL_WARNING(...) VL_EXPECT_FULL("Warning", false, __VA_ARGS__)

#define VL_ASSERT(M_B) VL_ASSERT_MSG(M_B, #M_B)
#define VL_EXPECT(M_B) VL_EXPECT_MSG(M_B, #M_B)
#define VL_INDEX(M_I, M_N) VL_INDEX_MSG(M_I, M_N, "0 <= " #M_I " < " #M_N)
#define VL_RANGE(M_I, M_MIN, M_MAX) VL_RANGE_MSG(M_I, M_MIN, M_MAX, #M_MIN " <= " #M_I " < " #M_MAX)

// Memory

#ifndef VL_NEW
    #define VL_NEW new
    #define VL_DELETE delete
#endif

// GCC anon struct workaround

#if defined(__GNUC__) && !defined(__clang__)
    // When gcc added c++11-style non-POD support in unions, they forgot(?)
    // to extend it to anon structs. Still the case as of gcc 16.
    #define VL_ANON_STRUCT_POD
#endif

#ifdef VL_ANON_STRUCT_POD
    #define VL_ASP_DECL(X) X
#else
    #define VL_ASP_DECL(X)
#endif

// Shared typedefs and compile constraints on assign/construct interop

// These declare class types and optionally compile-time dimension.
#define VL_VEC_TYPE(ELT, N) const static int kVDim = N; typedef ELT Elt;
#define VL_MAT_TYPE(VEC, N) const static int kMDim = N; typedef VEC::Elt Elt; typedef VEC Vec;
#define VL_VOL_TYPE(MAT, N) const static int kLDim = N; typedef MAT::Elt Elt; typedef MAT::Vec Vec; typedef MAT Mat;

#define VL_VECN_TYPE(ELT) VL_VEC_TYPE(ELT, 0);  // 0 means dimension only known at run-time
#define VL_MATN_TYPE(VEC) VL_MAT_TYPE(VEC, 0);
#define VL_VOLN_TYPE(MAT) VL_VOL_TYPE(MAT, 0);

// Template SFINAE machinery for checking if dimensions match. Ensures that
// dimension mismatches are caught at compile time where possible, even
// when element types are different.
template<int NA, int NB> struct VLDim { typedef void NoMatch;};
template<int N> struct VLDim<N, N> { typedef void RTMatch; typedef void CTMatch; };
template<int N> struct VLDim<N, 0> { typedef void RTMatch; };
template<int N> struct VLDim<0, N> { typedef void RTMatch; };
template<>      struct VLDim<0, 0> { typedef void RTMatch; };

// Codify this so it's easier to change in one place. We allow a template with
// these tags to be enabled as long as there's no mismatch detectable at compile
// time. This same check also rules out different entity types. (No assigning
// vectors to matrices etc.)
#define VL_V_DIM class U = typename VLDim<kVDim, T::kVDim>::RTMatch
#define VL_M_DIM class U = typename VLDim<kMDim, T::kMDim>::RTMatch
#define VL_L_DIM class U = typename VLDim<kLDim, T::kLDim>::RTMatch

#define VL_PREFIX_(PREFIX, NAME) PREFIX ## _ ## NAME
#define VL_PREFIX(PREFIX, NAME) VL_PREFIX_(PREFIX, NAME)

#endif
