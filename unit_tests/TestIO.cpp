/*
    File:       TestIO.cpp

    Function:   Tests for VL's stdio-style printing (VL/Print*.hpp) and
                iostream support (VL/Stream*.hpp), using the float variant.

    Copyright:  Andrew Willmott
*/

#define _CRT_SECURE_NO_WARNINGS

#include "VLf.hpp"
#include "UnitTest.hpp"

#include <sstream>
#include <string>
#include <string.h>

namespace
{
    // Reads back everything written to 'file'.
    std::string ReadAll(FILE* file)
    {
        std::string result;
        char buffer[256];

        rewind(file);

        size_t n;
        while ((n = fread(buffer, 1, sizeof(buffer), file)) > 0)
            result.append(buffer, n);

        return result;
    }

    bool Contains(const std::string& s, const char* sub)
    {
        return s.find(sub) != std::string::npos;
    }
}

VLT_TEST(TestPrintVec)
{
    char buffer[256];

    int n = vl_snprintf(buffer, sizeof(buffer), VL_FMT_VF, Vec3f(1, 2, 3));
    VLT_CHECK(strcmp(buffer, "[1.000 2.000 3.000]") == 0);
    VLT_CHECK(n == int(strlen(buffer)));

    // Prefix/suffix gluing, as documented
    vl_snprintf(buffer, sizeof(buffer), "Result: " VL_FMT_VF "\n", Vec4f(1.1f));
    VLT_CHECK(strcmp(buffer, "Result: [1.100 1.100 1.100 1.100]\n") == 0);

    // Width and precision
    vl_snprintf(buffer, sizeof(buffer), VL_FMT_VF, Vec2f(1.5f, -2), 6, 1);
    VLT_CHECK(strcmp(buffer, "[   1.5   -2.0]") == 0);

    vl_snprintf(buffer, sizeof(buffer), VL_FMT_VF_ROUND, Vec2f(1, 2), 1, 0);
    VLT_CHECK(strcmp(buffer, "(1 2)") == 0);
    vl_snprintf(buffer, sizeof(buffer), VL_FMT_VF_C, Vec2f(1, 2), 1, 1);
    VLT_CHECK(strcmp(buffer, "{ 1.0f, 2.0f }") == 0);
    vl_snprintf(buffer, sizeof(buffer), VL_FMT_VD_C, Vec2f(1, 2), 1, 1);
    VLT_CHECK(strcmp(buffer, "{ 1.0, 2.0 }") == 0);
    vl_snprintf(buffer, sizeof(buffer), VL_FMT_VF_PY, Vec2f(1, 2), 1, 1);
    VLT_CHECK(strcmp(buffer, "[1.0, 2.0]") == 0);
    vl_snprintf(buffer, sizeof(buffer), VL_FMT_VF_COL, Vec2f(1, 2), 1, 1);
    VLT_CHECK(strcmp(buffer, "[ 1.0 ]\n[ 2.0 ]\n") == 0);

    // Generic vectors
    vl_snprintf(buffer, sizeof(buffer), VL_FMT_VF, Vecf({ 1, 2, 3, 4, 5 }), 1, 0);
    VLT_CHECK(strcmp(buffer, "[1 2 3 4 5]") == 0);

    // Custom format
    vl_snprintf(buffer, sizeof(buffer), VL_FORMAT("<", "|", ">", "%*.*f"), Vec3f(1, 2, 3), 1, 0);
    VLT_CHECK(strcmp(buffer, "<1|2|3>") == 0);
}

VLT_TEST(TestPrintMat)
{
    char buffer[256];

    vl_snprintf(buffer, sizeof(buffer), VL_FMT_MF, Mat2f(1, 2, 3, 4), 1, 1);
    VLT_CHECK(strcmp(buffer, "[1.0 2.0]\n[3.0 4.0]\n") == 0);
    vl_snprintf(buffer, sizeof(buffer), VL_FMT_MF_INLINE, Mat2f(1, 2, 3, 4), 1, 0);
    VLT_CHECK(strcmp(buffer, "[[1 2] [3 4]]") == 0);
    vl_snprintf(buffer, sizeof(buffer), VL_FMT_MF_PY_INLINE, Mat2f(1, 2, 3, 4), 1, 0);
    VLT_CHECK(strcmp(buffer, "[[1, 2], [3, 4]]") == 0);
    vl_snprintf(buffer, sizeof(buffer), VL_FMT_MF_PY, Mat2f(1, 2, 3, 4), 1, 0);
    VLT_CHECK(strcmp(buffer, "[[1, 2],\n [3, 4]]\n") == 0);
    vl_snprintf(buffer, sizeof(buffer), VL_FMT_MF_C_INLINE, Mat2f(1, 2, 3, 4), 1, 0);
    VLT_CHECK(strcmp(buffer, "{ { 1f, 2f }, { 3f, 4f } }") == 0);

    vl_snprintf(buffer, sizeof(buffer), VL_FMT_MF_INLINE, Matf(2, 3, vl_1), 1, 0);
    VLT_CHECK(strcmp(buffer, "[[1 1 1] [1 1 1]]") == 0);

    // Volumes
    Volf v(2, 1, 2, vl_0);
    v(1, 0, 1) = 5;
    vl_snprintf(buffer, sizeof(buffer), VL_FMT_LF_INLINE, v, 1, 0);
    VLT_CHECK(strcmp(buffer, "[[[0 0]] [[0 5]]]") == 0);
}

VLT_TEST(TestPrintBuffers)
{
    // Truncation behaves like snprintf: returns the full length, writes a terminated prefix
    char small[8];
    int n = vl_snprintf(small, sizeof(small), VL_FMT_VF, Vec3f(1, 2, 3));
    VLT_CHECK(n == int(strlen("[1.000 2.000 3.000]")));
    VLT_CHECK(strlen(small) == sizeof(small) - 1);
    VLT_CHECK(strncmp(small, "[1.000 ", 7) == 0);

    // The _adv variant advances through a buffer for appending
    char buffer[64];
    char* cursor = buffer;
    size_t remaining = sizeof(buffer);
    vl_snprintf_adv(cursor, remaining, VL_FMT_VF, Vec2f(1, 2), 1, 0);
    vl_snprintf_adv(cursor, remaining, VL_FMT_VF, Vec2f(3, 4), 1, 0);
    VLT_CHECK(strcmp(buffer, "[1 2][3 4]") == 0);
    VLT_CHECK(remaining == sizeof(buffer) - strlen(buffer));

    // String container adapters
    std::string s;
    vl_ssprintf(s, VL_FMT_VF, Vec2f(1, 2), 1, 0);
    VLT_CHECK(s == "[1 2]");
    vl_ssprintf_append(s, " + " VL_FMT_VF, Vec2f(3, 4), 1, 0);
    VLT_CHECK(s == "[1 2] + [3 4]");
    vl_ssprintf(s, VL_FMT_MF_INLINE, Mat2f(vl_I), 1, 0);
    VLT_CHECK(s == "[[1 0] [0 1]]");
}

VLT_TEST(TestPrintFile)
{
    FILE* file = tmpfile();
    VLT_CHECK(file != 0);

    if (!file)
        return;

    int n = vl_fprint(file, Vec3f(1, 2, 3));
    VLT_CHECK(n > 0);
    std::string out = ReadAll(file);
    VLT_CHECK(Contains(out, "1.000") && Contains(out, "3.000"));
    // Returned length should match what was written
    VLT_CHECK(int(out.size()) == n);
    fclose(file);

    file = tmpfile();
    vl_fprintf(file, VL_FMT_MF_INLINE, Mat2f(1, 2, 3, 4), 1, 0);
    VLT_CHECK(ReadAll(file) == "[[1 2] [3 4]]");
    fclose(file);

    file = tmpfile();
    vl_fprint_as_c(file, "myVec", Vec3f(1, 2, 3), 1, 1);
    out = ReadAll(file);
    VLT_CHECK(Contains(out, "myVec"));
    VLT_CHECK(Contains(out, "1.0f") && Contains(out, "3.0f"));
    fclose(file);

    file = tmpfile();
    vl_fprint_as_c(file, "myMat", Matf(2, 2, vl_I), 1, 0);
    out = ReadAll(file);
    VLT_CHECK(Contains(out, "myMat"));
    VLT_CHECK(Contains(out, "{"));
    fclose(file);
}

VLT_TEST(TestStream234)
{
    std::ostringstream os;
    os << Vec3f(1, 2, 3);
    VLT_CHECK(os.str() == "[1 2 3]");

    os.str("");
    os << Vec3f(vl_1) << 2.0f * Vec3f(vl_1);
    VLT_CHECK(os.str() == "[1 1 1][2 2 2]");    // documented example

    // Round trips
    Vec2f v2;
    Vec4f v4;
    std::istringstream is2("[1.5 -2]");
    is2 >> v2;
    VLT_CHECK_VEC_EQUAL(v2, Vec2f(1.5f, -2));
    std::istringstream is4("[1 2 3 4]");
    is4 >> v4;
    VLT_CHECK_VEC_EQUAL(v4, Vec4f(1, 2, 3, 4));

    Mat3f m(1, 2, 3, 4, 5, 6, 7, 8, 9);
    std::ostringstream om;
    om << m;
    Mat3f m2(vl_0);
    std::istringstream im(om.str());
    im >> m2;
    VLT_CHECK_MAT_EQUAL(m2, m);

    Mat2f n(0.5f, -1, 2, 3.25f);
    std::ostringstream on;
    on << n;
    Mat2f n2(vl_0);
    std::istringstream in(on.str());
    in >> n2;
    VLT_CHECK_MAT_EQUAL(n2, n);

    Mat4f p(vl_I);
    p(1, 3) = 7;
    std::ostringstream op;
    op << p;
    Mat4f p2(vl_0);
    std::istringstream ip(op.str());
    ip >> p2;
    VLT_CHECK_MAT_EQUAL(p2, p);
}

VLT_TEST(TestStreamN)
{
    std::ostringstream os;
    os << Vecf({ 1, 2, 3, 4, 5 });
    VLT_CHECK(os.str() == "[1 2 3 4 5]");

    // Reading a generic vector determines its size, as it does for Mat and Vol
    Vecf v;
    std::istringstream is("[1 2 3 4 5 6]");
    is >> v;
    VLT_CHECK(v.Elts() == 6);
    VLT_CHECK_VEC_EQUAL(v, Vecf({ 1, 2, 3, 4, 5, 6 }));

    // Slices
    Matf m(3, 3, vl_I);
    std::ostringstream oc;
    oc << col(m, 1);
    VLT_CHECK(oc.str() == "[0 1 0]");

    // Matrix round trip, including sizing
    Matf a(2, 3, 1.0, 2.0, 3.0, 4.0, 5.0, 6.0);
    std::ostringstream om;
    om << a;
    Matf b;
    std::istringstream im(om.str());
    im >> b;
    VLT_CHECK(b.Rows() == 2 && b.Cols() == 3);
    VLT_CHECK_MAT_EQUAL(b, a);

    // Volume round trip
    Volf vol(2, 2, 2, vl_0);
    vol(0, 1, 0) = 3;
    vol(1, 1, 1) = -4;
    std::ostringstream ov;
    ov << vol;
    Volf vol2;
    std::istringstream iv(ov.str());
    iv >> vol2;
    VLT_CHECK(vol2.Slices() == 2 && vol2.Rows() == 2 && vol2.Cols() == 2);
    VLT_CHECK_VOL_EQUAL(vol2, vol);
}
