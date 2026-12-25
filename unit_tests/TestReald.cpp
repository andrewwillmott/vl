/*
    File:       TestReald.cpp

    Function:   Instantiates the real-valued VL tests for double.

    Copyright:  Andrew Willmott
*/

#include "VLd.hpp"
#include "UnitTest.hpp"
#include "TestHelpers.hpp"

#define TEST_EPS        1e-12   // single ops on O(1) values
#define TEST_EPS_LOOSE  1e-9    // accumulated ops: inverses, factorisations, solvers
#define TEST_EPS_REG    1e-6    // functions using a +1e-8 style regulariser: norm_safe, Log, ExpUnit...
#define TEST_EPS_SQRT   1e-6    // results via acos near 1, accurate to ~sqrt(eps)
#define TEST_SOLVE_EPS  1e-20   // squared-residual target for iterative solvers

#define VL_V_ELT double
#define VL_VS(X) X ## d
#include "VL/Begin.hpp"

#include "Test234.inl"
#include "TestQuat.inl"
#include "TestTransform.inl"
#include "TestVecN.inl"
#include "TestMatN.inl"
#include "TestVol.inl"
#include "TestSolveFactor.inl"

#include "VL/End.hpp"
