/*
    File:       LibVLNfd.cpp

    Purpose:    Compiles mixed float/double code.

    Copyright:  Andrew Willmott
*/

#include "VLd.hpp"

#define VL_V_ELT float
#define VL_VS(X) X ## f
#define VL_M_ELT double
#define VL_MS(X) X ## d
#define VL_MIXED

#include "VL/Begin.hpp"

#include "VL/Mixed.cpp"
#include "VL/Solve.cpp"
#include "VL/Factor.cpp"

#include "VL/End.hpp"
