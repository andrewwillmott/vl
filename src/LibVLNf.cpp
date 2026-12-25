/*
    File:       LibVLNf.cpp

    Purpose:    Compiles all code necessary for VLNf.hpp.

    Copyright:  Andrew Willmott
*/


#define VL_V_ELT float
#define VL_VS(X) X ## f

#include "VL/Begin.hpp"

#include "VL/Vec.cpp"
#include "VL/VecRef.cpp"
#include "VL/VecSlice.cpp"

#include "VL/Mat.cpp"
#include "VL/MatRef.cpp"
#include "VL/MatSlice.cpp"

#include "VL/Solve.cpp"
#include "VL/Factor.cpp"

#include "VL/End.hpp"
