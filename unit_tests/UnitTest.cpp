/*
    File:       UnitTest.cpp

    Function:   Test registry, failure reporting, VL assert hook, and the
                test runner's main().

                Usage: vl_unit_tests [-v] [-l] [filter ...]
                    -v      print each test name as it runs
                    -l      list tests and exit
                    filter  only run tests whose name contains one of these

    Copyright:  Andrew Willmott
*/

#include "UnitTest.hpp"

#include <stdarg.h>
#include <string.h>

namespace
{
    UnitTestInfo*       sFirstTest = 0;
    UnitTestInfo*       sLastTest = 0;
    const UnitTestInfo* sCurrentTest = 0;

    int  sNumChecks = 0;
    int  sNumFailures = 0;      // failures in the current test
    bool sExpectingAssert = false;
    int  sNumExpectedAsserts = 0;
}

UnitTestRegistrar::UnitTestRegistrar(UnitTestInfo* info)
{
    // Append, so tests run in definition order within a file.
    info->mNext = 0;

    if (sLastTest)
        sLastTest->mNext = info;
    else
        sFirstTest = info;

    sLastTest = info;
}

void NoteCheck()
{
    sNumChecks++;
}

void ReportFailure(const char* file, int line, const char* format, ...)
{
    sNumFailures++;

    const char* fileName = strrchr(file, '/');
    fileName = fileName ? fileName + 1 : file;

    printf("  FAIL %s:%d [%s] ", fileName, line, sCurrentTest ? sCurrentTest->mName : "?");

    va_list args;
    va_start(args, format);
    vprintf(format, args);
    va_end(args);

    printf("\n");
}

bool CheckScalarNear(double a, double b, double eps, const char* file, int line, const char* exprA, const char* exprB)
{
    NoteCheck();

    double d = fabs(a - b);

    if (d <= eps)
        return true;

    ReportFailure(file, line, "CHECK_NEAR(%s, %s): %.9g vs %.9g, diff = %g, eps = %g", exprA, exprB, a, b, d, eps);
    return false;
}

void BeginExpectAssert()
{
    sExpectingAssert = true;
    sNumExpectedAsserts = 0;
}

int EndExpectAssert()
{
    sExpectingAssert = false;
    return sNumExpectedAsserts;
}

// Target of VL_ASSERT_FULL in debug builds -- see VLConfig.hpp.
void VLTestAssert(const char* file, int line, const char* type, const char* message, ...)
{
    if (sExpectingAssert)
    {
        sNumExpectedAsserts++;
        return;
    }

    ReportFailure(file, line, "unexpected VL %s: %s", type, message);
}

namespace
{
    bool MatchesFilter(const char* name, int numFilters, char** filters)
    {
        if (numFilters == 0)
            return true;

        for (int i = 0; i < numFilters; i++)
            if (strstr(name, filters[i]))
                return true;

        return false;
    }
}

int main(int argc, char** argv)
{
    bool verbose = false;
    bool listOnly = false;
    char* filters[64];
    int numFilters = 0;

    for (int i = 1; i < argc; i++)
    {
        if (strcmp(argv[i], "-v") == 0)
            verbose = true;
        else if (strcmp(argv[i], "-l") == 0)
            listOnly = true;
        else if (numFilters < 64)
            filters[numFilters++] = argv[i];
    }

#ifdef VL_DEBUG
    printf("VL unit tests (VL_DEBUG: asserts checked)\n");
#else
    printf("VL unit tests (release)\n");
#endif

    int numTests = 0;
    int numFailedTests = 0;
    int numFailedChecks = 0;

    for (UnitTestInfo* test = sFirstTest; test; test = test->mNext)
    {
        if (!MatchesFilter(test->mName, numFilters, filters))
            continue;

        if (listOnly)
        {
            printf("  %s\n", test->mName);
            continue;
        }

        if (verbose)
            printf("  %s\n", test->mName);

        sCurrentTest = test;
        sNumFailures = 0;

        test->mFunc();

        numTests++;

        if (sNumFailures > 0)
        {
            numFailedTests++;
            numFailedChecks += sNumFailures;
        }
    }

    sCurrentTest = 0;

    if (listOnly)
        return 0;

    if (numFailedTests == 0)
        printf("PASSED: %d tests, %d checks\n", numTests, sNumChecks);
    else
        printf("FAILED: %d of %d tests failed, %d failed checks (of %d)\n", numFailedTests, numTests, numFailedChecks, sNumChecks);

    return numFailedTests == 0 ? 0 : 1;
}
