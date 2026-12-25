/*
    File:       TestSolveFactor.inl

    Function:   Tests for the iterative solvers (VL/Solve.hpp) and the
                factorisation routines (VL/Factor.hpp).

    Copyright:  Andrew Willmott
*/

namespace
{
    // Symmetric, diagonally dominant, hence positive definite
    TMat TestSPD()
    {
        return TMat(4, 4,
                    29.0,  2.0,  3.0,  0.0,
                     2.0, 29.0,  0.0,  5.0,
                     3.0,  0.0, 29.0,  6.0,
                     0.0,  5.0,  6.0, 29.0);
    }

    // General well-conditioned 5 x 3
    TMat TestTall()
    {
        return TMat(5, 3,
                    2.0, -1.0,  0.5,
                    1.0,  3.0,  1.0,
                    0.0,  1.0,  4.0,
                    1.5,  0.0, -1.0,
                   -1.0,  2.0,  1.0);
    }

    bool IsColumnOrthonormal(TConstRefMat m, double eps)
    {
        TMat mtm = trans(m) * m;
        TMat id(m.Cols(), m.Cols(), vl_I);

        for (int i = 0; i < mtm.Rows(); i++)
            for (int j = 0; j < mtm.Cols(); j++)
                if (!(fabs(double(mtm(i, j) - id(i, j))) <= eps))
                    return false;

        return true;
    }
}

VLT_TEST(VL_VS(TestSolveOverRelax))
{
    TMat A = TestSPD();
    TVec xTrue({ 1, 2, 3, 4 });
    TVec b = A * xTrue;

    // Gauss-Seidel (omega = 1)
    TVec x(b);
    int steps = 1000;
    TElt error = TElt(SolveOverRelax(A, x, b, TElt(TEST_SOLVE_EPS), 1, &steps));
    VLT_CHECK(steps > 0 && steps < 1000);
    VLT_CHECK_VEC_NEAR(x, xTrue, TEST_EPS_LOOSE);
    VLT_CHECK(error <= TElt(TEST_SOLVE_EPS) * 10);

    // Over-relaxation converges to the same answer
    x = b;
    steps = 1000;
    SolveOverRelax(A, x, b, TElt(TEST_SOLVE_EPS), TElt(1.1), &steps);
    VLT_CHECK(steps < 1000);
    VLT_CHECK_VEC_NEAR(x, xTrue, TEST_EPS_LOOSE);

    // Without a step count
    x = vl_0;
    SolveOverRelax(A, x, b, TElt(TEST_SOLVE_EPS));
    VLT_CHECK_VEC_NEAR(x, xTrue, TEST_EPS_LOOSE);

    // Limited steps: we get back exactly the number asked for. The returned
    // value is the squared residual accumulated during the last sweep, so is
    // an estimate that lags the final residual, but it decreases with steps.
    x = vl_0;
    steps = 2;
    TElt error2 = TElt(SolveOverRelax(A, x, b, 0, 1, &steps));
    VLT_CHECK(steps == 2);
    TElt residual2 = sqrlen(A * x - b);
    x = vl_0;
    steps = 4;
    TElt error4 = TElt(SolveOverRelax(A, x, b, 0, 1, &steps));
    VLT_CHECK(steps == 4);
    VLT_CHECK(error4 < error2);
    VLT_CHECK(sqrlen(A * x - b) < residual2);
}

VLT_TEST(VL_VS(TestSolveConjGrad))
{
    TMat A = TestSPD();
    TVec xTrue({ 1, -2, 3, 0.5 });
    TVec b = A * xTrue;

    TVec x(4, vl_0);
    int steps = 100;
    TElt error = TElt(SolveConjGrad(A, x, b, TElt(TEST_SOLVE_EPS), &steps));

    // Exact arithmetic converges in n steps
    VLT_CHECK(steps <= 4 + 2);
    VLT_CHECK_VEC_NEAR(x, xTrue, TEST_EPS_LOOSE);
    VLT_CHECK(error <= TElt(TEST_SOLVE_EPS) * 10);

    x = b;
    SolveConjGrad(A, x, b, TElt(TEST_SOLVE_EPS));
    VLT_CHECK_VEC_NEAR(x, xTrue, TEST_EPS_LOOSE);

    // A single step reduces the residual
    x = vl_0;
    steps = 1;
    error = TElt(SolveConjGrad(A, x, b, 0, &steps));
    VLT_CHECK(steps == 1);
    VLT_CHECK(sqrlen(A * x - b) < sqrlen(b));

    // Larger SPD system: A = M^T M + I
    int n = 12;
    TMat M(n, n);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            M(i, j) = TElt(std::sin(TElt(i * n + j + 1)));
    TMat big = trans(M) * M + TMat(n, n, vl_I);
    TVec bigTrue(n);
    for (int i = 0; i < n; i++)
        bigTrue[i] = TElt(i % 3) - 1;
    TVec bigB = big * bigTrue;
    TVec bigX(n, vl_0);
    steps = 1000;
    SolveConjGrad(big, bigX, bigB, TElt(TEST_SOLVE_EPS * 1e-2), &steps);
    VLT_CHECK_VEC_NEAR(bigX, bigTrue, TEST_EPS_LOOSE * 10);
}

VLT_TEST(VL_VS(TestSolveConjGradAtA))
{
    // Consistent over-determined system: least squares solution is exact
    TMat A = TestTall();
    TVec xTrue({ 0.5, -1, 2 });
    TVec b = A * xTrue;

    TVec x(3, vl_0);
    int steps = 100;
    SolveConjGrad_AtA(A, x, b, TElt(TEST_SOLVE_EPS * 1e-2), &steps);
    VLT_CHECK_VEC_NEAR(x, xTrue, TEST_EPS_LOOSE);

    // Inconsistent system: solution satisfies the normal equations A^T (A x - b) = 0
    TVec bn(b);
    bn[0] += 1;
    bn[3] -= 2;
    x = vl_0;
    steps = 100;
    SolveConjGrad_AtA(A, x, bn, TElt(TEST_SOLVE_EPS * 1e-2), &steps);
    VLT_CHECK_VEC_NEAR(trans(A) * (A * x - bn), TVec(3, vl_0), TEST_EPS_LOOSE * 10);
}

VLT_TEST(VL_VS(TestQRFactorization))
{
    TMat A = TestTall();
    TMat Q;
    TMat R;

    TMElt normAcc = QRFactorization(A, Q, R);

    VLT_CHECK(Q.Rows() == 5 && Q.Cols() == 3);
    VLT_CHECK(R.Rows() == 3 && R.Cols() == 3);
    VLT_CHECK_MAT_NEAR(Q * R, A, TEST_EPS_LOOSE);
    VLT_CHECK(IsColumnOrthonormal(Q, TEST_EPS_LOOSE));
    VLT_CHECK(IsUpperTriangular(R, TEST_EPS_LOOSE));

    // The return value is the largest |R_ii|
    TElt maxDiag = 0;
    for (int i = 0; i < 3; i++)
        maxDiag = vl_max(maxDiag, abs(R(i, i)));
    VLT_CHECK_NEAR(normAcc, maxDiag, TEST_EPS_LOOSE);

    // Input is preserved by the allocating variants
    VLT_CHECK_MAT_EQUAL(A, TestTall());

    // Square case, via ConstRefMat
    TMat S = TestSPD();
    TMat Qs;
    TMat Rs;
    QRFactorization(TConstRefMat(S), Qs, Rs);
    VLT_CHECK_MAT_NEAR(Qs * Rs, S, TEST_EPS_LOOSE * 100);
    VLT_CHECK(IsColumnOrthonormal(Qs, TEST_EPS_LOOSE));
    VLT_CHECK(IsUpperTriangular(Rs, TEST_EPS_LOOSE * 100));

    // Destructive, non-allocating variant
    TMat scratch(A);
    TMat Q2(5, 3);
    TMat R2(3, 3);
    QRFactorization(TRefMat(scratch), TRefMat(Q2), TRefMat(R2));
    VLT_CHECK_MAT_NEAR(Q2 * R2, A, TEST_EPS_LOOSE);
}

VLT_TEST(VL_VS(TestSVDFactorization))
{
    // Build A = U0 diag(5, 3, 1) V0^T from known orthogonal factors.
    TMat3 u3 = CRot3(norm(TVec3(1, 2, 3)), TElt(0.7));
    TMat3 v3 = CRot3(norm(TVec3(-1, 0, 2)), TElt(1.9));
    TMat U0(5, 3, vl_0);
    sub(TSliceMat(U0), 1, 0, 3, 3) = u3;     // embed: rows 1-3 orthonormal columns
    TMat V0(v3);
    TVec d0({ 5, 3, 1 });

    TMat A = U0 * TMat(d0) * trans(V0);

    TMat U;
    TMat V;
    TMVec d;
    SVDFactorization(A, U, V, d);

    VLT_CHECK(U.Rows() == 5 && U.Cols() == 3);
    VLT_CHECK(V.Rows() == 3 && V.Cols() == 3);
    VLT_CHECK(d.Elts() == 3);

    TMat D(3, 3, vl_0);
    diag(D) = d;
    VLT_CHECK_MAT_NEAR(U * D * trans(V), A, TEST_EPS_LOOSE * 10);
    VLT_CHECK(IsColumnOrthonormal(U, TEST_EPS_LOOSE * 10));
    VLT_CHECK(IsColumnOrthonormal(V, TEST_EPS_LOOSE * 10));

    // Singular values, up to sign and order
    TElt sv[3] = { abs(TElt(d[0])), abs(TElt(d[1])), abs(TElt(d[2])) };
    for (int i = 0; i < 3; i++)
        for (int j = i + 1; j < 3; j++)
            if (sv[j] > sv[i])
            {
                TElt t = sv[i];
                sv[i] = sv[j];
                sv[j] = t;
            }
    VLT_CHECK_NEAR(sv[0], 5, TEST_EPS_LOOSE * 10);
    VLT_CHECK_NEAR(sv[1], 3, TEST_EPS_LOOSE * 10);
    VLT_CHECK_NEAR(sv[2], 1, TEST_EPS_LOOSE * 10);

    // Square, rank-deficient
    TMat S = oprod(TVec({ 1, 2, 3 }), TVec({ 1, -1, 2 }));
    TMat Us;
    TMat Vs;
    TMVec ds;
    SVDFactorization(TConstRefMat(S), Us, Vs, ds);
    TMat Ds(3, 3, vl_0);
    diag(Ds) = ds;
    VLT_CHECK_MAT_NEAR(Us * Ds * trans(Vs), S, TEST_EPS_LOOSE * 10);
    int numZero = 0;
    for (int i = 0; i < 3; i++)
        if (abs(TElt(ds[i])) < TEST_EPS_LOOSE * 10)
            numZero++;
    VLT_CHECK(numZero == 2);
}

VLT_TEST(VL_VS(TestCholesky))
{
    TMat A = TestSPD();
    TMat L(4, 4);

    VLT_CHECK(Cholesky(A, L));
    VLT_CHECK(IsLowerTriangular(L, 0));
    VLT_CHECK_MAT_NEAR(L * trans(L), A, TEST_EPS_LOOSE * 10);
    for (int i = 0; i < 4; i++)
        VLT_CHECK(L(i, i) > 0);

    TVec xTrue({ 1, -1, 2, -2 });
    TVec x(4);
    BacksolveLLt(L, x, A * xTrue);
    VLT_CHECK_VEC_NEAR(x, xTrue, TEST_EPS_LOOSE);

    // Not positive definite
    TMat indefinite(2, 2, 1.0, 2.0, 2.0, 1.0);
    TMat L2(2, 2);
    VLT_CHECK(!Cholesky(indefinite, L2));

    TMat negative(2, 2, -1.0, 0.0, 0.0, 1.0);
    VLT_CHECK(!Cholesky(negative, L2));
}

VLT_TEST(VL_VS(TestGramSchmidt))
{
    TMat M(3, 4,
           1.0,  1.0, 0.0, 2.0,
           1.0,  0.0, 1.0, 1.0,
           0.0, -1.0, 2.0, 3.0);

    // Rows become mutually orthogonal, first row unchanged
    TMat G = GramSchmidt(M);
    VLT_CHECK_VEC_EQUAL(G[0], M[0]);
    VLT_CHECK_NEAR(dot(G[0], G[1]), 0, TEST_EPS_LOOSE);
    VLT_CHECK_NEAR(dot(G[0], G[2]), 0, TEST_EPS_LOOSE);
    VLT_CHECK_NEAR(dot(G[1], G[2]), 0, TEST_EPS_LOOSE);

    // Same span: each original row is reproduced by projecting onto the result rows
    for (int i = 0; i < 3; i++)
    {
        TVec p(4, vl_0);
        for (int j = 0; j < 3; j++)
            p += G[j] * (dot(M[i], G[j]) / dot(G[j], G[j]));
        VLT_CHECK_VEC_NEAR(p, M[i], TEST_EPS_LOOSE);
    }

    // Modified GS should give orthonormal rows spanning the same space
    TMat Q = ModifiedGramSchmidt(M);
    VLT_CHECK(Q.Rows() == 3 && Q.Cols() == 4);
    VLT_CHECK_NEAR(dot(Q[0], Q[1]), 0, TEST_EPS_LOOSE);
    VLT_CHECK_NEAR(dot(Q[0], Q[2]), 0, TEST_EPS_LOOSE);
    VLT_CHECK_NEAR(dot(Q[1], Q[2]), 0, TEST_EPS_LOOSE);
    for (int i = 0; i < 3; i++)
        VLT_CHECK_NEAR(len(Q[i]), 1, TEST_EPS_LOOSE);
}

VLT_TEST(VL_VS(TestRowEchelon))
{
    // Augmented [A | I]: reduced row echelon form gives [I | inv(A)]
    TMat A = TestSPD();
    TMat aug(4, 8, vl_0);
    sub(TSliceMat(aug), 0, 0, 4, 4) = A;
    sub(TSliceMat(aug), 0, 4, 4, 4) = TMat(4, 4, vl_I);

    TMat work(aug);
    ReducedRowEchelonForm(work, TElt(1e-6));
    VLT_CHECK_MAT_NEAR(sub(TSliceMat(work), 0, 0, 4, 4), TMat(4, 4, vl_I), TEST_EPS_LOOSE);
    VLT_CHECK_MAT_NEAR(sub(TSliceMat(work), 0, 4, 4, 4), inv(A), TEST_EPS_LOOSE);

    // Gaussian elimination gives an upper-triangular (row echelon) left block
    work = aug;
    VLT_CHECK(GaussianEliminate(work, TElt(1e-6)));
    VLT_CHECK(IsUpperTriangular(TMat(sub(TSliceMat(work), 0, 0, 4, 4)), TEST_EPS_LOOSE));
    BackSubstitute(work, TElt(1e-6));
    VLT_CHECK_MAT_NEAR(sub(TSliceMat(work), 0, 4, 4, 4), inv(A), TEST_EPS_LOOSE);

    // RowEchelonForm is a synonym for GaussianEliminate
    TMat work2(aug);
    RowEchelonForm(work2, TElt(1e-6));
    work = aug;
    GaussianEliminate(work, TElt(1e-6));
    VLT_CHECK_MAT_NEAR(work2, work, TEST_EPS);

    // Rank-deficient: rank 1 matrix reduces to a single non-zero row
    TMat r1 = oprod(TVec({ 1, 2, 3 }), TVec({ 2, 0, 1, 4 }));
    ReducedRowEchelonForm(r1, TElt(1e-6));
    VLT_CHECK_VEC_NEAR(r1[0], TVec4(1, 0, 0.5, 2), TEST_EPS_LOOSE);
    VLT_CHECK_VEC_NEAR(r1[1], TVec4(vl_0), TEST_EPS_LOOSE);
    VLT_CHECK_VEC_NEAR(r1[2], TVec4(vl_0), TEST_EPS_LOOSE);
}
