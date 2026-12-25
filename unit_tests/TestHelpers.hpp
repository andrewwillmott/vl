/*
    File:       TestHelpers.hpp

    Function:   Type-generic reference implementations used to check VL
                results independently of the library's own code paths.

    Copyright:  Andrew Willmott
*/

#ifndef VL_TEST_HELPERS_H
#define VL_TEST_HELPERS_H

// Naive triple-loop product for the fixed-size Mat2/3/4 types.
template<class T_M> T_M RefMatMul(const T_M& a, const T_M& b)
{
    T_M result(vl_0);

    for (int i = 0; i < a.Rows(); i++)
        for (int j = 0; j < b.Cols(); j++)
            for (int k = 0; k < a.Cols(); k++)
                result(i, j) += a(i, k) * b(k, j);

    return result;
}

// Naive m * v for the fixed-size types.
template<class T_M, class T_V> T_V RefMatVecMul(const T_M& m, const T_V& v)
{
    T_V result(vl_0);

    for (int i = 0; i < m.Rows(); i++)
        for (int j = 0; j < m.Cols(); j++)
            result[i] += m(i, j) * v[j];

    return result;
}

// True if every element below the diagonal is within eps of zero.
template<class T_M> bool IsUpperTriangular(const T_M& m, double eps)
{
    for (int i = 0; i < m.Rows(); i++)
        for (int j = 0; j < i && j < m.Cols(); j++)
            if (!(fabs(double(m(i, j))) <= eps))
                return false;

    return true;
}

// True if every element above the diagonal is within eps of zero.
template<class T_M> bool IsLowerTriangular(const T_M& m, double eps)
{
    for (int i = 0; i < m.Rows(); i++)
        for (int j = i + 1; j < m.Cols(); j++)
            if (!(fabs(double(m(i, j))) <= eps))
                return false;

    return true;
}

#endif
