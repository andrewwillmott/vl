/*
    File:       TestQuat.inl

    Function:   Tests for the quaternion utilities in VL/Quat.hpp.

                Conventions under test: Quat = Vec4 with xyz the vector part
                and w the scalar part; QuatMult(a, b) means "apply a, then b";
                MakeQuat(a, b) for quats is the relative rotation, so
                QuatMult(a, MakeQuat(a, b)) = b.

                Comparisons use VLT_CHECK_QUAT_NEAR where the result is only
                defined up to sign (double cover).

    Copyright:  Andrew Willmott
*/

namespace
{
    // A spread of unit quaternions, including ones that exercise each branch
    // of the matrix -> quaternion conversion (large x, y, z, or w).
    const int kNumTestQuats = 8;

    TQuat TestQuat(int i)
    {
        switch (i)
        {
        case 0: return TQuat(vl_w);
        case 1: return MakeQuatX(TElt(0.3));
        case 2: return MakeQuat(norm(TVec3(1, 2, 3)), TElt(1.1));
        case 3: return MakeQuat(norm(TVec3(1, 0.1, 0.2)), TElt(3.0));    // ~180 about ~x
        case 4: return MakeQuat(norm(TVec3(0.1, 1, -0.2)), TElt(3.0));   // ~180 about ~y
        case 5: return MakeQuat(norm(TVec3(0.2, -0.1, 1)), TElt(3.0));   // ~180 about ~z
        case 6: return MakeQuat(norm(TVec3(-1, 1, 1)), TElt(-2.0));
        default: return MakeQuatZ(TElt(-0.7));
        }
    }

    TVec3 TestPoint()
    {
        return TVec3(0.5, -1.25, 2);
    }
}

VLT_TEST(VL_VS(TestQuatConstruct))
{
    TElt theta = TElt(0.8);
    TElt s = std::sin(theta / 2);
    TElt c = std::cos(theta / 2);

    VLT_CHECK_VEC_NEAR(MakeQuatX(theta), TQuat(s, 0, 0, c), TEST_EPS);
    VLT_CHECK_VEC_NEAR(MakeQuatY(theta), TQuat(0, s, 0, c), TEST_EPS);
    VLT_CHECK_VEC_NEAR(MakeQuatZ(theta), TQuat(0, 0, s, c), TEST_EPS);

    VLT_CHECK_VEC_NEAR(MakeQuat(TVec3(vl_x), theta), MakeQuatX(theta), TEST_EPS);
    VLT_CHECK_VEC_NEAR(MakeQuat(TVec3(vl_y), theta), MakeQuatY(theta), TEST_EPS);
    VLT_CHECK_VEC_NEAR(MakeQuat(TVec3(vl_z), theta), MakeQuatZ(theta), TEST_EPS);

    VLT_CHECK_VEC_NEAR(MakeQuat(TVec3(vl_x), 0), TQuat(vl_w), TEST_EPS);

    for (int i = 0; i < kNumTestQuats; i++)
        VLT_CHECK_NEAR(len(TestQuat(i)), 1, TEST_EPS);

    VLT_CHECK_VEC_EQUAL(MakeQuat(TVec3(1, 2, 3)), TQuat(1, 2, 3, 1));
    VLT_CHECK_VEC_EQUAL(MakeQuat(TElt(2)), TQuat(0, 0, 0, 2));
}

VLT_TEST(VL_VS(TestQuatApply))
{
    TElt hp = VL_CS(halfPi);

    // Right-handed, CCW rotations
    VLT_CHECK_VEC_NEAR(QuatApply(TVec3(vl_x), MakeQuatZ(hp)), TVec3(vl_y), TEST_EPS);
    VLT_CHECK_VEC_NEAR(QuatApply(TVec3(vl_y), MakeQuatX(hp)), TVec3(vl_z), TEST_EPS);
    VLT_CHECK_VEC_NEAR(QuatApply(TVec3(vl_z), MakeQuatY(hp)), TVec3(vl_x), TEST_EPS);
    VLT_CHECK_VEC_NEAR(QuatApply(TVec3(vl_x), MakeQuatZ(VL_CS(pi))), TVec3(vl_minus_x), TEST_EPS);

    TVec3 p = TestPoint();
    VLT_CHECK_VEC_EQUAL(QuatApply(p, TQuat(vl_w)), p);

    for (int i = 0; i < kNumTestQuats; i++)
    {
        TQuat q = TestQuat(i);

        // Rotation preserves length, and the rotation axis is fixed
        VLT_CHECK_NEAR(len(QuatApply(p, q)), len(p), TEST_EPS * 10);

        // q and -q are the same rotation
        VLT_CHECK_VEC_NEAR(QuatApply(p, -q), QuatApply(p, q), TEST_EPS * 10);

        // Axis frames
        VLT_CHECK_VEC_NEAR(XFromQuat(q), QuatApply(TVec3(vl_x), q), TEST_EPS);
        VLT_CHECK_VEC_NEAR(YFromQuat(q), QuatApply(TVec3(vl_y), q), TEST_EPS);
        VLT_CHECK_VEC_NEAR(ZFromQuat(q), QuatApply(TVec3(vl_z), q), TEST_EPS);
    }

    TVec3 axis = norm(TVec3(1, 2, 3));
    VLT_CHECK_VEC_NEAR(QuatApply(axis, MakeQuat(axis, TElt(1.3))), axis, TEST_EPS);
}

VLT_TEST(VL_VS(TestQuatMult))
{
    TVec3 p = TestPoint();
    TQuat id(vl_w);

    for (int i = 0; i < kNumTestQuats; i++)
    {
        TQuat a = TestQuat(i);
        TQuat b = TestQuat((i + 3) % kNumTestQuats);

        // "apply a then b"
        VLT_CHECK_VEC_NEAR(QuatApply(p, QuatMult(a, b)), QuatApply(QuatApply(p, a), b), TEST_EPS * 10);

        VLT_CHECK_VEC_NEAR(QuatMult(a, id), a, TEST_EPS);
        VLT_CHECK_VEC_NEAR(QuatMult(id, a), a, TEST_EPS);
        VLT_CHECK_NEAR(len(QuatMult(a, b)), 1, TEST_EPS);

        // Inverse and conjugate
        VLT_CHECK_VEC_EQUAL(QuatConj(a), TQuat(-a.x, -a.y, -a.z, a.w));
        VLT_CHECK_VEC_NEAR(QuatMult(a, QuatInv(a)), id, TEST_EPS);
        VLT_CHECK_VEC_NEAR(QuatMult(QuatInv(a), a), id, TEST_EPS);
        VLT_CHECK_VEC_NEAR(QuatInv(a), QuatConj(a), TEST_EPS);   // unit quaternion

        // Associativity
        TQuat c = TestQuat((i + 5) % kNumTestQuats);
        VLT_CHECK_VEC_NEAR(QuatMult(QuatMult(a, b), c), QuatMult(a, QuatMult(b, c)), TEST_EPS * 10);

        // Relative rotation
        VLT_CHECK_QUAT_NEAR(QuatMult(a, MakeQuat(a, b)), b, TEST_EPS * 10);
        VLT_CHECK_VEC_NEAR(MakeQuat(a, b), QuatMult(QuatInv(a), b), TEST_EPS * 10);
    }

    // Non-unit quaternion inverse
    TQuat s(1, 2, 3, 4);
    VLT_CHECK_VEC_NEAR(QuatMult(s, QuatInv(s)), id, TEST_EPS);

    // Rotations about the same axis add angles
    VLT_CHECK_VEC_NEAR(QuatMult(MakeQuatZ(TElt(0.2)), MakeQuatZ(TElt(0.5))), MakeQuatZ(TElt(0.7)), TEST_EPS);
}

VLT_TEST(VL_VS(TestQuatMatrices))
{
    TVec3 p = TestPoint();

    for (int i = 0; i < kNumTestQuats; i++)
    {
        TQuat q = TestQuat(i);
        TMat3 cr = CRotFromQuat(q);
        TMat3 rr = RRotFromQuat(q);

        VLT_CHECK_VEC_NEAR(cr * p, QuatApply(p, q), TEST_EPS * 10);
        VLT_CHECK_VEC_NEAR(p * rr, QuatApply(p, q), TEST_EPS * 10);
        VLT_CHECK_MAT_NEAR(rr, trans(cr), TEST_EPS);

        // Proper orthogonal
        VLT_CHECK_MAT_NEAR(cr * trans(cr), TMat3(vl_I), TEST_EPS);
        VLT_CHECK_NEAR(det(cr), 1, TEST_EPS);

        // Matrix -> quaternion round trip, only defined up to sign
        VLT_CHECK_QUAT_NEAR(MakeQuatFromCRot(cr), q, TEST_EPS * 10);
        VLT_CHECK_QUAT_NEAR(MakeQuatFromRRot(rr), q, TEST_EPS * 10);

        // Matrix product corresponds to quaternion product
        TQuat b = TestQuat((i + 1) % kNumTestQuats);
        VLT_CHECK_MAT_NEAR(CRotFromQuat(QuatMult(q, b)), CRotFromQuat(b) * cr, TEST_EPS * 10);
        VLT_CHECK_MAT_NEAR(RRotFromQuat(QuatMult(q, b)), rr * RRotFromQuat(b), TEST_EPS * 10);
    }

    VLT_CHECK_MAT_NEAR(CRotFromQuat(TQuat(vl_w)), TMat3(vl_I), TEST_EPS);
}

VLT_TEST(VL_VS(TestQuatFromVectors))
{
    TVec3 a = norm(TVec3(1, 2, -1));
    TVec3 b = norm(TVec3(-3, 0.5, 2));

    TQuat q = MakeQuat(a, b);
    VLT_CHECK_NEAR(len(q), 1, TEST_EPS_REG);
    VLT_CHECK_VEC_NEAR(QuatApply(a, q), b, TEST_EPS_REG);

    // The shortest-arc rotation leaves a x b fixed
    TVec3 axis = norm(cross(a, b));
    VLT_CHECK_VEC_NEAR(QuatApply(axis, q), axis, TEST_EPS_REG);

    // Identical vectors: identity
    VLT_CHECK_QUAT_NEAR(MakeQuat(a, a), TQuat(vl_w), TEST_EPS_REG);

    // Opposite vectors: some 180 degree rotation
    TVec3 x(vl_x);
    TQuat qo = MakeQuat(x, -x);
    VLT_CHECK_NEAR(len(qo), 1, TEST_EPS_REG);
    VLT_CHECK_VEC_NEAR(QuatApply(x, qo), -x, TEST_EPS_REG);

    TQuat qa = MakeQuat(a, -a);
    VLT_CHECK_VEC_NEAR(QuatApply(a, qa), -a, TEST_EPS_REG);
}

VLT_TEST(VL_VS(TestQuatAxisAngle))
{
    TVec3 axis = norm(TVec3(2, -1, 0.5));
    TElt angles[3] = { TElt(0.25), TElt(1.5), TElt(3.0) };

    for (int i = 0; i < 3; i++)
    {
        TVec4 aa = AxisAngleFromQuat(MakeQuat(axis, angles[i]));

        VLT_CHECK_VEC_NEAR(aa.AsVec3(), axis, 1e-4);   // AxisAngleFromQuat divides by sin + 1e-6
        VLT_CHECK_NEAR(aa.w, angles[i], TEST_EPS * 10);
    }

    // Non-normalised input is normalised first
    TVec4 aa = AxisAngleFromQuat(MakeQuat(axis, TElt(1)) * TElt(3));
    VLT_CHECK_NEAR(aa.w, 1, TEST_EPS * 10);
}

VLT_TEST(VL_VS(TestQuatInterpolate))
{
    TQuat id(vl_w);

    for (int i = 0; i < kNumTestQuats; i++)
    {
        TQuat a = TestQuat(i);
        TQuat b = QuatConstrain(a, TestQuat((i + 2) % kNumTestQuats));

        VLT_CHECK(dot(a, b) >= 0);

        VLT_CHECK_VEC_NEAR(SLerp(a, b, 0), a, TEST_EPS);
        VLT_CHECK_VEC_NEAR(SLerp(a, b, 1), b, TEST_EPS * 10);
        VLT_CHECK_NEAR(len(SLerp(a, b, TElt(0.3))), 1, TEST_EPS);

        VLT_CHECK_VEC_NEAR(NLerp(a, b, 0), a, TEST_EPS);
        VLT_CHECK_VEC_NEAR(NLerp(a, b, 1), b, TEST_EPS);
        // NLerp's FastRenormalize is only accurate for nearby quats, but the
        // direction is always that of the plain lerp
        VLT_CHECK_VEC_NEAR(norm(NLerp(a, b, TElt(0.5))), norm(lerp(a, b, TElt(0.5))), TEST_EPS * 10);

        TQuat nearby = QuatMult(a, MakeQuatZ(TElt(0.2)));
        VLT_CHECK_NEAR(len(NLerp(a, nearby, TElt(0.5))), 1, 1e-4);

        // Midpoint is equidistant from both ends
        TQuat mid = SLerp(a, b, TElt(0.5));
        VLT_CHECK_NEAR(ArcLength(a, mid), ArcLength(mid, b), TEST_EPS_SQRT);

        // Tangent-space SLerp
        TVec3 wd = QuatDiff3(a, b);
        VLT_CHECK_QUAT_NEAR(SLerp(a, wd, 1), b, TEST_EPS_REG);
        VLT_CHECK_QUAT_NEAR(SLerp(a, wd, TElt(0.5)), mid, TEST_EPS_REG);
        VLT_CHECK_VEC_NEAR(SLerp(a, wd, 0), a, TEST_EPS);

        // Axis/angle variant agrees with the combined one
        TElt w = len(wd);
        if (w > TElt(1e-3))
            VLT_CHECK_VEC_NEAR(SLerp(a, wd / w, w, TElt(0.7)), SLerp(a, wd, TElt(0.7)), TEST_EPS_REG);
    }

    // Interpolating about a fixed axis is linear in angle
    VLT_CHECK_VEC_NEAR(SLerp(id, MakeQuatZ(TElt(1.2)), TElt(0.25)), MakeQuatZ(TElt(0.3)), TEST_EPS);

    // QuatConstrain flips to the same hemisphere
    TQuat a = TestQuat(2);
    VLT_CHECK_VEC_EQUAL(QuatConstrain(a, -a), a);
    VLT_CHECK_VEC_EQUAL(QuatConstrain(a, a), a);

    // FastRenormalize moves nearly-unit quats closer to unit length
    TQuat off = a * TElt(1.01);
    VLT_CHECK(abs(len(FastRenormalize(off)) - 1) < abs(len(off) - 1));
    VLT_CHECK_NEAR(len(FastRenormalize(off)), 1, 1e-3);
}

VLT_TEST(VL_VS(TestQuatAngles))
{
    TQuat id(vl_w);
    TElt theta = TElt(1.2);
    TQuat q = MakeQuatY(theta);

    VLT_CHECK_NEAR(Angle(id, q), theta, TEST_EPS * 10);
    VLT_CHECK_NEAR(CosAngle(id, q), std::cos(theta), TEST_EPS);
    VLT_CHECK_NEAR(ArcLength(id, q), theta / 2, TEST_EPS * 10);
    VLT_CHECK_NEAR(CosArcLength(id, q), std::cos(theta / 2), TEST_EPS);
    VLT_CHECK_NEAR(Angle(q, q), 0, TEST_EPS_SQRT);

    for (int i = 0; i < kNumTestQuats; i++)
    {
        TQuat a = TestQuat(i);
        TQuat b = TestQuat((i + 1) % kNumTestQuats);

        VLT_CHECK_NEAR(CosAngle(a, b), std::cos(Angle(a, b)), TEST_EPS * 10);
        VLT_CHECK_NEAR(Angle(a, b), Angle(b, a), TEST_EPS * 10);
        VLT_CHECK_NEAR(CosAngle(a, b), CosAngle(a, -b), TEST_EPS);  // double cover
    }
}

VLT_TEST(VL_VS(TestQuatPowers))
{
    TVec3 axis = norm(TVec3(1, -2, 2));
    TQuat q = MakeQuat(axis, TElt(1.4));
    TQuat id(vl_w);

    VLT_CHECK_VEC_NEAR(QuatPower(q, 1), q, TEST_EPS_REG);
    VLT_CHECK_VEC_NEAR(QuatPower(q, 0), id, TEST_EPS_REG);
    VLT_CHECK_VEC_NEAR(QuatPower(q, TElt(0.5)), MakeQuat(axis, TElt(0.7)), TEST_EPS_REG);
    VLT_CHECK_VEC_NEAR(QuatPower(q, 2), MakeQuat(axis, TElt(2.8)), TEST_EPS_REG);
    VLT_CHECK_VEC_NEAR(QuatPower(q, -1), QuatInv(q), TEST_EPS_REG);

    VLT_CHECK_VEC_NEAR(QuatSqrt(q), MakeQuat(axis, TElt(0.7)), TEST_EPS_REG);
    VLT_CHECK_VEC_NEAR(QuatSqr(q), QuatMult(q, q), TEST_EPS_REG);
    VLT_CHECK_VEC_NEAR(QuatSqr(QuatSqrt(q)), q, TEST_EPS_REG);
    VLT_CHECK_VEC_NEAR(QuatSqrt(id), id, TEST_EPS_REG);
}

VLT_TEST(VL_VS(TestQuatLogExp))
{
    TVec3 axis = norm(TVec3(3, 1, -1));
    TElt theta = TElt(1.6);
    TQuat q = MakeQuat(axis, theta);

    // Log of a unit quaternion is (axis * theta / 2, 0)
    VLT_CHECK_VEC_NEAR(LogUnit(q), TQuat(axis * (theta / 2), 0), TEST_EPS_REG);
    VLT_CHECK_VEC_NEAR(Log(q), LogUnit(q), TEST_EPS_REG);
    VLT_CHECK_VEC_NEAR(LogUnit3(q), axis * (theta / 2), TEST_EPS_REG);

    VLT_CHECK_VEC_NEAR(ExpUnit(LogUnit(q)), q, TEST_EPS_REG);
    VLT_CHECK_VEC_NEAR(ExpUnit3(LogUnit3(q)), q, TEST_EPS_REG);
    VLT_CHECK_VEC_NEAR(Exp(Log(q)), q, TEST_EPS_REG);

    // Identity <-> zero
    VLT_CHECK_VEC_NEAR(LogUnit(TQuat(vl_w)), TQuat(vl_0), TEST_EPS_REG);
    VLT_CHECK_VEC_NEAR(ExpUnit3(TVec3(vl_0)), TQuat(vl_w), TEST_EPS_REG);

    // Non-unit: w part of Log is log(|q|)
    TQuat s = q * TElt(2.5);
    VLT_CHECK_NEAR(Log(s).w, std::log(TElt(2.5)), TEST_EPS_REG);
    VLT_CHECK_VEC_NEAR(Exp(Log(s)), s, TEST_EPS_REG);  // Exp regularises with vlf_eps, even for doubles

    // QuatDiff3 is the log of the relative rotation
    TQuat b = TestQuat(2);
    VLT_CHECK_VEC_NEAR(QuatDiff3(q, b), LogUnit3(MakeQuat(q, b)), TEST_EPS_REG);
    VLT_CHECK_VEC_NEAR(QuatDiff3(q, q), TVec3(vl_0), TEST_EPS_SQRT);
}

VLT_TEST(VL_VS(TestQuatDecompose))
{
    TVec3 axis(vl_z);

    for (int i = 0; i < kNumTestQuats; i++)
    {
        TQuat q = TestQuat(i);
        TQuat noTwist;
        TQuat twist;

        DecomposeTwist(q, axis, &noTwist, &twist);

        TVec3 rotAxis = QuatApply(axis, q);

        // q = noTwist then twist; noTwist takes axis to its rotated position,
        // twist is then a rotation about that rotated axis.
        VLT_CHECK_QUAT_NEAR(QuatMult(noTwist, twist), q, TEST_EPS_REG);

        if (dot(rotAxis, axis) > TElt(-0.99))   // away from the singular case
        {
            VLT_CHECK_VEC_NEAR(QuatApply(axis, noTwist), rotAxis, TEST_EPS_REG);
            VLT_CHECK_VEC_NEAR(QuatApply(rotAxis, twist), rotAxis, TEST_EPS_REG);
        }
    }

    // ClosestAxialRotTo leaves a pure axial rotation alone...
    TQuat qz = MakeQuatZ(TElt(0.9));
    VLT_CHECK_VEC_NEAR(ClosestAxialRotTo(vl_z, qz), qz, TEST_EPS_REG);

    // ...and strips off rotation about other axes, returning a unit quaternion
    TQuat mixed = QuatMult(MakeQuatX(TElt(0.1)), qz);
    TQuat closest = ClosestAxialRotTo(vl_z, mixed);
    VLT_CHECK(closest.x == 0 && closest.y == 0);
    VLT_CHECK_NEAR(len(closest), 1, TEST_EPS_REG);
    VLT_CHECK(dot(closest, mixed) > dot(TQuat(vl_w), mixed));

    // ClosestRotXYTo leaves a rotation of the form X * Y alone
    TQuat xy = QuatMult(MakeQuatY(TElt(0.3)), MakeQuatX(TElt(0.5)));
    VLT_CHECK_QUAT_NEAR(ClosestRotXYTo(xy), xy, TEST_EPS_REG);
    VLT_CHECK_NEAR(len(ClosestRotXYTo(TestQuat(2))), 1, TEST_EPS_REG);
}
