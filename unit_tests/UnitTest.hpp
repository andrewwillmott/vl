/*
    File:       UnitTest.hpp

    Function:   Minimal self-contained unit test framework for the VL unit
                tests. No dependencies beyond stdio/math.

                VLT_TEST(Name) { ... } defines and registers a test.
                Checks record a failure and continue, so one run reports
                every broken check.

    Copyright:  Andrew Willmott
*/

#ifndef VL_UNIT_TEST_H
#define VL_UNIT_TEST_H

#include <math.h>
#include <stdio.h>

// --- Registration -----------------------------------------------------------

typedef void (*UnitTestFunc)();

struct UnitTestInfo
{
    const char*   mName;
    const char*   mFile;
    UnitTestFunc  mFunc;
    UnitTestInfo* mNext;
};

struct UnitTestRegistrar
{
    UnitTestRegistrar(UnitTestInfo* info);
};

// The extra level of indirection means NAME is macro-expanded first, so
// VLT_TEST(VL_VS(Foo)) yields Foof/Food.
#define VLT_TEST(M_NAME) VLT_TEST_IMPL(M_NAME)
#define VLT_TEST_IMPL(M_NAME)                                               \
    static void M_NAME();                                                   \
    static UnitTestInfo M_NAME##Info = { #M_NAME, __FILE__, M_NAME, 0 };    \
    static UnitTestRegistrar M_NAME##Registrar(&M_NAME##Info);              \
    static void M_NAME()


// --- Reporting --------------------------------------------------------------

void NoteCheck();                                                   // Counts a check
void ReportFailure(const char* file, int line, const char* format, ...);  // Records a failed check against the current test

void BeginExpectAssert();   // VL asserts after this are expected, rather than test failures
int  EndExpectAssert();     // Returns the number of VL asserts since BeginExpectAssert()


// --- Checks -----------------------------------------------------------------

#define VLT_CHECK(M_COND)                                                   \
    do                                                                      \
    {                                                                       \
        NoteCheck();                                                        \
        if (!(M_COND))                                                      \
            ReportFailure(__FILE__, __LINE__, "CHECK(%s)", #M_COND);        \
    } while (0)

#define VLT_CHECK_EQUAL(M_A, M_B)        CheckScalarNear(double(M_A), double(M_B), 0.0,           __FILE__, __LINE__, #M_A, #M_B)
#define VLT_CHECK_NEAR(M_A, M_B, M_EPS)  CheckScalarNear(double(M_A), double(M_B), double(M_EPS), __FILE__, __LINE__, #M_A, #M_B)

// Works with anything with Elts() and [i]: Vec2/3/4, Vec, RefVec, SliceVec...
#define VLT_CHECK_VEC_EQUAL(M_A, M_B)       CheckVecNear((M_A), (M_B), 0.0,           __FILE__, __LINE__, #M_A, #M_B)
#define VLT_CHECK_VEC_NEAR(M_A, M_B, M_EPS) CheckVecNear((M_A), (M_B), double(M_EPS), __FILE__, __LINE__, #M_A, #M_B)

// Works with anything with Rows(), Cols() and (i, j): Mat2/3/4, Mat, RefMat, SliceMat...
#define VLT_CHECK_MAT_EQUAL(M_A, M_B)       CheckMatNear((M_A), (M_B), 0.0,           __FILE__, __LINE__, #M_A, #M_B)
#define VLT_CHECK_MAT_NEAR(M_A, M_B, M_EPS) CheckMatNear((M_A), (M_B), double(M_EPS), __FILE__, __LINE__, #M_A, #M_B)

// Works with anything with Slices(), Rows(), Cols() and (i, j, k)
#define VLT_CHECK_VOL_EQUAL(M_A, M_B)       CheckVolNear((M_A), (M_B), 0.0,           __FILE__, __LINE__, #M_A, #M_B)
#define VLT_CHECK_VOL_NEAR(M_A, M_B, M_EPS) CheckVolNear((M_A), (M_B), double(M_EPS), __FILE__, __LINE__, #M_A, #M_B)

// Quaternions: q and -q represent the same rotation, so either matches.
#define VLT_CHECK_QUAT_NEAR(M_A, M_B, M_EPS) CheckQuatNear((M_A), (M_B), double(M_EPS), __FILE__, __LINE__, #M_A, #M_B)

// Checks that M_STMT triggers at least one VL assert. Only meaningful in
// VL_DEBUG builds, where VLConfig.hpp routes asserts to the test framework.
#define VLT_CHECK_ASSERTS(M_STMT)                                                       \
    do                                                                                  \
    {                                                                                   \
        NoteCheck();                                                                    \
        BeginExpectAssert();                                                            \
        M_STMT;                                                                         \
        if (EndExpectAssert() == 0)                                                     \
            ReportFailure(__FILE__, __LINE__, "expected a VL assert from: %s", #M_STMT); \
    } while (0)


// --- Implementation ---------------------------------------------------------

bool CheckScalarNear(double a, double b, double eps, const char* file, int line, const char* exprA, const char* exprB);

template<class T_V> void PrintVecValues(const char* label, const T_V& v)
{
    printf("    %s: [", label);

    for (int i = 0; i < v.Elts(); i++)
        printf(" %.9g", double(v[i]));

    printf(" ]\n");
}

template<class T_M> void PrintMatValues(const char* label, const T_M& m)
{
    printf("    %s:\n", label);

    for (int i = 0; i < m.Rows(); i++)
    {
        printf("      [");

        for (int j = 0; j < m.Cols(); j++)
            printf(" %.9g", double(m(i, j)));

        printf(" ]\n");
    }
}

template<class T_A, class T_B> bool CheckVecNear(const T_A& a, const T_B& b, double eps, const char* file, int line, const char* exprA, const char* exprB)
{
    NoteCheck();

    if (a.Elts() != b.Elts())
    {
        ReportFailure(file, line, "CHECK_VEC(%s, %s): sizes differ, %d vs %d", exprA, exprB, a.Elts(), b.Elts());
        return false;
    }

    bool ok = true;

    for (int i = 0; i < a.Elts(); i++)
    {
        double d = fabs(double(a[i]) - double(b[i]));

        if (!(d <= eps))    // also catches NaN
            ok = false;
    }

    if (!ok)
    {
        ReportFailure(file, line, "CHECK_VEC(%s, %s) failed, eps = %g", exprA, exprB, eps);
        PrintVecValues("lhs", a);
        PrintVecValues("rhs", b);
    }

    return ok;
}

template<class T_A, class T_B> bool CheckMatNear(const T_A& a, const T_B& b, double eps, const char* file, int line, const char* exprA, const char* exprB)
{
    NoteCheck();

    if (a.Rows() != b.Rows() || a.Cols() != b.Cols())
    {
        ReportFailure(file, line, "CHECK_MAT(%s, %s): sizes differ, %dx%d vs %dx%d", exprA, exprB, a.Rows(), a.Cols(), b.Rows(), b.Cols());
        return false;
    }

    bool ok = true;

    for (int i = 0; i < a.Rows(); i++)
        for (int j = 0; j < a.Cols(); j++)
        {
            double d = fabs(double(a(i, j)) - double(b(i, j)));

            if (!(d <= eps))
                ok = false;
        }

    if (!ok)
    {
        ReportFailure(file, line, "CHECK_MAT(%s, %s) failed, eps = %g", exprA, exprB, eps);
        PrintMatValues("lhs", a);
        PrintMatValues("rhs", b);
    }

    return ok;
}

template<class T_A, class T_B> bool CheckVolNear(const T_A& a, const T_B& b, double eps, const char* file, int line, const char* exprA, const char* exprB)
{
    NoteCheck();

    if (a.Slices() != b.Slices() || a.Rows() != b.Rows() || a.Cols() != b.Cols())
    {
        ReportFailure(file, line, "CHECK_VOL(%s, %s): sizes differ", exprA, exprB);
        return false;
    }

    double maxDiff = 0.0;
    bool ok = true;

    for (int i = 0; i < a.Slices(); i++)
        for (int j = 0; j < a.Rows(); j++)
            for (int k = 0; k < a.Cols(); k++)
            {
                double d = fabs(double(a(i, j, k)) - double(b(i, j, k)));

                if (!(d <= eps))
                    ok = false;
                if (d > maxDiff)
                    maxDiff = d;
            }

    if (!ok)
        ReportFailure(file, line, "CHECK_VOL(%s, %s) failed, eps = %g, max diff = %g", exprA, exprB, eps, maxDiff);

    return ok;
}

template<class T_A, class T_B> bool CheckQuatNear(const T_A& a, const T_B& b, double eps, const char* file, int line, const char* exprA, const char* exprB)
{
    NoteCheck();

    bool okPlus = true;
    bool okMinus = true;

    for (int i = 0; i < 4; i++)
    {
        double dPlus  = fabs(double(a[i]) - double(b[i]));
        double dMinus = fabs(double(a[i]) + double(b[i]));

        if (!(dPlus <= eps))
            okPlus = false;
        if (!(dMinus <= eps))
            okMinus = false;
    }

    if (!okPlus && !okMinus)
    {
        ReportFailure(file, line, "CHECK_QUAT(%s, %s) failed (either sign), eps = %g", exprA, exprB, eps);
        PrintVecValues("lhs", a);
        PrintVecValues("rhs", b);
        return false;
    }

    return true;
}

#endif
