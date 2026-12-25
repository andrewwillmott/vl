/*
    File:       VLConfig.hpp

    Function:   VL configuration for the unit tests. This is found before
                ../include/VLConfig.hpp via the include path.

                In VL_DEBUG builds, VL asserts are routed to the test
                framework, so an unexpected assert is reported as a test
                failure (and the run continues), and VLT_CHECK_ASSERTS can
                verify that bad usage is caught.

    Copyright:  Andrew Willmott
*/

#ifndef VL_UNIT_TEST_CONFIG_H
#define VL_UNIT_TEST_CONFIG_H

#ifdef VL_DEBUG
    void VLTestAssert(const char* file, int line, const char* type, const char* message, ...);

    #define VL_ASSERT_FULL(M_TYPE, M_B, ...) ((M_B) ? (void) 0 : VLTestAssert(__FILE__, __LINE__, M_TYPE, __VA_ARGS__))
    #define VL_EXPECT_FULL(M_TYPE, M_B, ...) (void)(M_B)
#endif

#endif
