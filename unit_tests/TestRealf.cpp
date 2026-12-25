/*
    File:       TestRealf.cpp

    Function:   Instantiates the real-valued VL tests for float.

    Copyright:  Andrew Willmott
*/

#include "VLf.hpp"
#include "UnitTest.hpp"
#include "TestHelpers.hpp"

#define TEST_EPS        1e-5    // single ops on O(1) values
#define TEST_EPS_LOOSE  2e-4    // accumulated ops: inverses, factorisations, solvers
#define TEST_EPS_REG    2e-5    // functions using a +1e-8 style regulariser: norm_safe, Log, ExpUnit...
#define TEST_EPS_SQRT   3e-3    // results via acos near 1, accurate to ~sqrt(eps)
#define TEST_SOLVE_EPS  1e-8    // squared-residual target for iterative solvers

#define VL_V_ELT float
#define VL_VS(X) X ## f
#include "VL/Begin.hpp"

#include "Test234.inl"
#include "TestQuat.inl"
#include "TestTransform.inl"
#include "TestVecN.inl"
#include "TestMatN.inl"
#include "TestVol.inl"
#include "TestSolveFactor.inl"

#include "VL/End.hpp"
