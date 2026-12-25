/*
    File:       TestTransform.inl

    Function:   Tests for the 2/3/4D transformation matrices in
                VL/Transform.hpp. 'C' variants act on column vectors
                (M * v), 'R' variants on row vectors (v * M), and the two
                should always be transposes of each other.

    Copyright:  Andrew Willmott
*/

VLT_TEST(VL_VS(TestTransformScale))
{
    TVec2 p2(3, -2);
    TVec3 p3(3, -2, 5);

    VLT_CHECK_VEC_EQUAL(Scale2(TElt(2)) * p2, p2 * TElt(2));
    VLT_CHECK_VEC_EQUAL(Scale2(TVec2(2, 3)) * p2, TVec2(6, -6));
    VLT_CHECK_VEC_EQUAL(p2 * Scale2(TVec2(2, 3)), TVec2(6, -6));

    VLT_CHECK_VEC_EQUAL(Scale3(TElt(2)) * p3, p3 * TElt(2));
    VLT_CHECK_VEC_EQUAL(Scale3(TVec3(2, 3, 4)) * p3, TVec3(6, -6, 20));

    VLT_CHECK_VEC_EQUAL(HApply(HScale3(TElt(2)), p2), p2 * TElt(2));
    VLT_CHECK_VEC_EQUAL(HApply(HScale3(TVec2(2, 3)), p2), TVec2(6, -6));
    VLT_CHECK_VEC_EQUAL(HApply(HScale4(TElt(2)), p3), p3 * TElt(2));
    VLT_CHECK_VEC_EQUAL(HApply(HScale4(TVec3(2, 3, 4)), p3), TVec3(6, -6, 20));
    VLT_CHECK_VEC_EQUAL(HApply(p3, HScale4(TVec3(2, 3, 4))), TVec3(6, -6, 20));
    VLT_CHECK_EQUAL(HScale4(TElt(5))(3, 3), 1);
}

VLT_TEST(VL_VS(TestTransformRot2))
{
    TElt theta = TElt(0.6);
    TElt c = std::cos(theta);
    TElt s = std::sin(theta);

    VLT_CHECK_VEC_NEAR(CRot2(theta) * TVec2(vl_x), TVec2(c, s), TEST_EPS);
    VLT_CHECK_VEC_NEAR(TVec2(vl_x) * RRot2(theta), TVec2(c, s), TEST_EPS);
    VLT_CHECK_VEC_NEAR(CRot2(VL_CS(halfPi)) * TVec2(vl_x), TVec2(vl_y), TEST_EPS);
    VLT_CHECK_MAT_EQUAL(RRot2(theta), trans(CRot2(theta)));
    VLT_CHECK_MAT_NEAR(CRot2(theta) * CRot2(TElt(0.3)), CRot2(TElt(0.9)), TEST_EPS);
    VLT_CHECK_NEAR(det(CRot2(theta)), 1, TEST_EPS);

    VLT_CHECK_MAT_NEAR(InvRot2(CRot2(theta)), CRot2(-theta), TEST_EPS);
    VLT_CHECK_MAT_NEAR(InvRot2(CRot2(theta)) * CRot2(theta), TMat2(vl_I), TEST_EPS);

    // Homogeneous versions act on the xy part
    TVec2 p(2, 1);
    VLT_CHECK_VEC_NEAR(HApply(HCRot3(theta), p), CRot2(theta) * p, TEST_EPS);
    VLT_CHECK_VEC_NEAR(HApply(p, HRRot3(theta)), p * RRot2(theta), TEST_EPS);
    VLT_CHECK_MAT_EQUAL(HRRot3(theta), trans(HCRot3(theta)));
    VLT_CHECK_MAT_EQUAL(HRot3(CRot2(theta)), TMat3(CRot2(theta), 1));
}

VLT_TEST(VL_VS(TestTransformRot3))
{
    TElt theta = TElt(0.75);
    TVec3 p(1, 2, -0.5);

    VLT_CHECK_VEC_NEAR(CRot3(vl_z, VL_CS(halfPi)) * TVec3(vl_x), TVec3(vl_y), TEST_EPS);
    VLT_CHECK_VEC_NEAR(CRot3(vl_x, VL_CS(halfPi)) * TVec3(vl_y), TVec3(vl_z), TEST_EPS);
    VLT_CHECK_VEC_NEAR(CRot3(vl_y, VL_CS(halfPi)) * TVec3(vl_z), TVec3(vl_x), TEST_EPS);

    // Axis-enum and axis-vector forms agree
    VLT_CHECK_MAT_NEAR(CRot3(vl_x, theta), CRot3(TVec3(vl_x), theta), TEST_EPS);
    VLT_CHECK_MAT_NEAR(CRot3(vl_y, theta), CRot3(TVec3(vl_y), theta), TEST_EPS);
    VLT_CHECK_MAT_NEAR(CRot3(vl_z, theta), CRot3(TVec3(vl_z), theta), TEST_EPS);
    VLT_CHECK_MAT_NEAR(RRot3(vl_y, theta), RRot3(TVec3(vl_y), theta), TEST_EPS);

    TVec3 axis = norm(TVec3(1, -1, 2));
    TMat3 cr = CRot3(axis, theta);
    TMat3 rr = RRot3(axis, theta);

    VLT_CHECK_MAT_NEAR(rr, trans(cr), TEST_EPS);
    VLT_CHECK_MAT_NEAR(cr * trans(cr), TMat3(vl_I), TEST_EPS);
    VLT_CHECK_NEAR(det(cr), 1, TEST_EPS);
    VLT_CHECK_VEC_NEAR(cr * axis, axis, TEST_EPS);
    VLT_CHECK_VEC_NEAR(cr * p, p * rr, TEST_EPS);
    VLT_CHECK_VEC_NEAR(cr * p, QuatApply(p, MakeQuat(axis, theta)), TEST_EPS);

    // Quaternion forms
    TQuat q = MakeQuat(axis, theta);
    VLT_CHECK_MAT_NEAR(CRot3(q), cr, TEST_EPS);
    VLT_CHECK_MAT_NEAR(RRot3(q), rr, TEST_EPS);

    VLT_CHECK_MAT_NEAR(InvRot3(cr), CRot3(axis, -theta), TEST_EPS);
    VLT_CHECK_MAT_NEAR(InvRot3(cr) * cr, TMat3(vl_I), TEST_EPS);
}

VLT_TEST(VL_VS(TestTransformRotFromTo))
{
    TVec3 from = norm(TVec3(1, 2, 3));
    TVec3 to   = norm(TVec3(-2, 0.5, 1));

    TMat3 cr = CRot3(from, to);
    TMat3 rr = RRot3(from, to);

    VLT_CHECK_VEC_NEAR(cr * from, to, TEST_EPS);
    VLT_CHECK_VEC_NEAR(from * rr, to, TEST_EPS);
    VLT_CHECK_MAT_NEAR(rr, trans(cr), TEST_EPS);
    VLT_CHECK_MAT_NEAR(cr * trans(cr), TMat3(vl_I), TEST_EPS);
    VLT_CHECK_NEAR(det(cr), 1, TEST_EPS);

    // Rotation axis (from x to) is fixed
    TVec3 axis = norm(cross(from, to));
    VLT_CHECK_VEC_NEAR(cr * axis, axis, TEST_EPS);

    // Identical: identity
    VLT_CHECK_MAT_NEAR(CRot3(from, from), TMat3(vl_I), TEST_EPS);

    // Opposite: some valid 180 degree rotation
    TMat3 flip = CRot3(from, -from);
    VLT_CHECK_VEC_NEAR(flip * from, -from, TEST_EPS);
    VLT_CHECK_MAT_NEAR(flip * trans(flip), TMat3(vl_I), TEST_EPS);

    TMat3 flipX = CRot3(TVec3(vl_x), TVec3(vl_minus_x));
    VLT_CHECK_VEC_NEAR(flipX * TVec3(vl_x), TVec3(vl_minus_x), TEST_EPS);

    // 4x4 versions
    VLT_CHECK_MAT_NEAR(HCRot4(from, to), TMat4(cr), TEST_EPS);
    VLT_CHECK_MAT_NEAR(HRRot4(from, to), TMat4(rr), TEST_EPS);
}

VLT_TEST(VL_VS(TestTransformTrans))
{
    TVec2 p2(1, 2);
    TVec2 t2(-3, 0.5);
    TVec3 p3(1, 2, 3);
    TVec3 t3(-3, 0.5, 4);

    VLT_CHECK_VEC_EQUAL(HApply(HCTrans3(t2), p2), p2 + t2);
    VLT_CHECK_VEC_EQUAL(HApply(p2, HRTrans3(t2)), p2 + t2);
    VLT_CHECK_VEC_EQUAL(HCTrans3(t2) * TVec3(p2, 1), TVec3(p2 + t2, 1));
    VLT_CHECK_VEC_EQUAL(TVec3(p2, 1) * HRTrans3(t2), TVec3(p2 + t2, 1));
    VLT_CHECK_VEC_EQUAL(HCTrans3(t2) * TVec3(p2, 0), TVec3(p2, 0));    // directions are unaffected
    VLT_CHECK_MAT_EQUAL(HRTrans3(t2), trans(HCTrans3(t2)));

    VLT_CHECK_VEC_EQUAL(HApply(HCTrans4(t3), p3), p3 + t3);
    VLT_CHECK_VEC_EQUAL(HApply(p3, HRTrans4(t3)), p3 + t3);
    VLT_CHECK_VEC_EQUAL(HCTrans4(t3) * TVec4(p3, 1), TVec4(p3 + t3, 1));
    VLT_CHECK_VEC_EQUAL(TVec4(p3, 1) * HRTrans4(t3), TVec4(p3 + t3, 1));
    VLT_CHECK_MAT_EQUAL(HRTrans4(t3), trans(HCTrans4(t3)));
    VLT_CHECK_MAT_EQUAL(HCTrans4(t3) * HCTrans4(-t3), TMat4(vl_I));
}

VLT_TEST(VL_VS(TestTransformCompose3))
{
    TElt s = 2;
    TElt theta = TElt(0.4);
    TVec2 t(1, -3);
    TVec2 p(0.5, 2);

    TMat3 csrt = VL_MS(HCScaleRotTrans3)(s, CRot2(theta), t);
    TMat3 rsrt = VL_MS(HRScaleRotTrans3)(s, RRot2(theta), t);

    VLT_CHECK_VEC_NEAR(HApply(csrt, p), s * (CRot2(theta) * p) + t, TEST_EPS);
    VLT_CHECK_VEC_NEAR(HApply(p, rsrt), s * (p * RRot2(theta)) + t, TEST_EPS);
    VLT_CHECK_MAT_NEAR(rsrt, trans(csrt), TEST_EPS);

    // Equivalent to composing separate matrices
    VLT_CHECK_MAT_NEAR(csrt, HCTrans3(t) * HCRot3(theta) * HScale3(s), TEST_EPS);
    VLT_CHECK_MAT_NEAR(rsrt, HScale3(s) * HRRot3(theta) * HRTrans3(t), TEST_EPS);

    TMat3 crt = VL_MS(HCRotTrans3)(CRot2(theta), t);
    VLT_CHECK_VEC_NEAR(HApply(crt, p), CRot2(theta) * p + t, TEST_EPS);
    TMat3 rrt = VL_MS(HRRotTrans3)(RRot2(theta), t);
    VLT_CHECK_VEC_NEAR(HApply(p, rrt), p * RRot2(theta) + t, TEST_EPS);

    // Rotation about a pivot leaves the pivot fixed
    TVec2 pivot(3, 4);
    TMat3 cAbout = VL_MS(HCAbout3)(CRot2(theta), pivot);
    TMat3 rAbout = VL_MS(HRAbout3)(RRot2(theta), pivot);
    VLT_CHECK_VEC_NEAR(HApply(cAbout, pivot), pivot, TEST_EPS * 10);
    VLT_CHECK_VEC_NEAR(HApply(cAbout, pivot + p), pivot + CRot2(theta) * p, TEST_EPS * 10);
    VLT_CHECK_VEC_NEAR(HApply(pivot, rAbout), pivot, TEST_EPS * 10);
    VLT_CHECK_VEC_NEAR(HApply(pivot + p, rAbout), pivot + p * RRot2(theta), TEST_EPS * 10);

    // Row and column HApply are consistent through a transpose
    VLT_CHECK_VEC_NEAR(HApply(p, trans(csrt)), HApply(csrt, p), TEST_EPS);
}

VLT_TEST(VL_VS(TestTransformCompose4))
{
    TElt s = TElt(0.5);
    TVec3 axis = norm(TVec3(0, 1, 1));
    TElt theta = TElt(1.1);
    TVec3 t(2, -1, 3);
    TVec3 p(1, 2, 3);

    TMat3 cr = CRot3(axis, theta);
    TMat3 rr = RRot3(axis, theta);

    TMat4 csrt = VL_MS(HCScaleRotTrans4)(s, cr, t);
    TMat4 rsrt = VL_MS(HRScaleRotTrans4)(s, rr, t);

    VLT_CHECK_VEC_NEAR(HApply(csrt, p), s * (cr * p) + t, TEST_EPS);
    VLT_CHECK_VEC_NEAR(HApply(p, rsrt), s * (p * rr) + t, TEST_EPS);
    VLT_CHECK_MAT_NEAR(rsrt, trans(csrt), TEST_EPS);
    VLT_CHECK_MAT_NEAR(csrt, HCTrans4(t) * HCRot4(axis, theta) * HScale4(s), TEST_EPS);
    VLT_CHECK_MAT_NEAR(rsrt, HScale4(s) * HRRot4(axis, theta) * HRTrans4(t), TEST_EPS);

    VLT_CHECK_VEC_NEAR(HApply(VL_MS(HCRotTrans4)(cr, t), p), cr * p + t, TEST_EPS);
    VLT_CHECK_VEC_NEAR(HApply(p, VL_MS(HRRotTrans4)(rr, t)), p * rr + t, TEST_EPS);

    // The various ways of building a 4x4 rotation agree
    TQuat q = MakeQuat(axis, theta);
    VLT_CHECK_MAT_NEAR(HCRot4(axis, theta), TMat4(cr), TEST_EPS);
    VLT_CHECK_MAT_NEAR(HRRot4(axis, theta), TMat4(rr), TEST_EPS);
    VLT_CHECK_MAT_NEAR(HCRot4(q), TMat4(cr), TEST_EPS);
    VLT_CHECK_MAT_NEAR(HRRot4(q), TMat4(rr), TEST_EPS);
    VLT_CHECK_MAT_NEAR(HCRot4(vl_y, theta), TMat4(CRot3(vl_y, theta)), TEST_EPS);
    VLT_CHECK_MAT_NEAR(HRRot4(vl_y, theta), TMat4(RRot3(vl_y, theta)), TEST_EPS);
    VLT_CHECK_MAT_EQUAL(HRot4(cr), TMat4(cr, 1));

    // Pivot
    TVec3 pivot(-1, 0, 5);
    VLT_CHECK_VEC_NEAR(HApply(VL_MS(HCAbout4)(cr, pivot), pivot), pivot, TEST_EPS * 10);
    VLT_CHECK_VEC_NEAR(HApply(VL_MS(HCAbout4)(cr, pivot), pivot + p), pivot + cr * p, TEST_EPS * 10);
    VLT_CHECK_VEC_NEAR(HApply(pivot, VL_MS(HRAbout4)(rr, pivot)), pivot, TEST_EPS * 10);
    VLT_CHECK_VEC_NEAR(HApply(pivot + p, VL_MS(HRAbout4)(rr, pivot)), pivot + p * rr, TEST_EPS * 10);

    // HApply agrees with the full homogeneous multiply
    VLT_CHECK_VEC_NEAR(HApply(csrt, p), proj(csrt * TVec4(p, 1)), TEST_EPS);
    VLT_CHECK_VEC_NEAR(HApply(p, rsrt), proj(TVec4(p, 1) * rsrt), TEST_EPS);
}

VLT_TEST(VL_VS(TestTransformPersp))
{
    TElt fovH = 90;
    TElt fovV = 60;
    TElt zNear = TElt(0.5);
    TElt zFar = 100;

    TMat4 cp = VL_MS(HCPersp4)(fovH, fovV, zNear, zFar);
    TMat4 rp = VL_MS(HRPersp4)(fovH, fovV, zNear, zFar);

    VLT_CHECK_MAT_EQUAL(rp, trans(cp));

    // Looking down -z: near plane maps to z = -1, far plane to z = +1
    VLT_CHECK_VEC_NEAR(HProj(cp, TVec3(0, 0, -zNear)), TVec3(0, 0, -1), TEST_EPS * 10);
    VLT_CHECK_VEC_NEAR(HProj(cp, TVec3(0, 0, -zFar)),  TVec3(0, 0,  1), TEST_EPS_LOOSE);
    VLT_CHECK_VEC_NEAR(HProj(TVec3(0, 0, -zNear), rp), TVec3(0, 0, -1), TEST_EPS * 10);

    // Points on the edge of the field of view map to +-1 in x and y
    TElt d = 7;
    TElt halfW = d * std::tan(fovH * VL_CS(pi) / 360);
    TElt halfH = d * std::tan(fovV * VL_CS(pi) / 360);
    TVec3 corner = HProj(cp, TVec3(halfW, -halfH, -d));
    VLT_CHECK_NEAR(corner.x,  1, TEST_EPS * 10);
    VLT_CHECK_NEAR(corner.y, -1, TEST_EPS * 10);

    // HProj agrees with the explicit homogeneous divide
    TVec3 p(1, 2, -3);
    VLT_CHECK_VEC_NEAR(HProj(cp, p), proj(cp * TVec4(p, 1)), TEST_EPS);
    VLT_CHECK_VEC_NEAR(HProj(p, rp), proj(TVec4(p, 1) * rp), TEST_EPS);

    // Specialised inverse
    VLT_CHECK_MAT_NEAR(InvHPersp(cp) * cp, TMat4(vl_I), TEST_EPS * 10);
    VLT_CHECK_MAT_NEAR(InvHPersp(cp), inv(cp), TEST_EPS_LOOSE);

    // 2D projective version
    TMat3 p3(1, 0, 0,
             0, 1, 0,
             0, 1, 1);
    TVec2 q(2, 3);
    VLT_CHECK_VEC_NEAR(HProj(p3, q), proj(p3 * TVec3(q, 1)), TEST_EPS);
    VLT_CHECK_VEC_NEAR(HProj(q, trans(p3)), proj(p3 * TVec3(q, 1)), TEST_EPS);
}

VLT_TEST(VL_VS(TestTransformInverses))
{
    TElt theta = TElt(0.9);
    TVec2 t2(3, -1);
    TVec3 t3(3, -1, 2);
    TVec3 axis = norm(TVec3(1, 2, 2));

    // Rigid
    TMat3 cRigid3 = VL_MS(HCRotTrans3)(CRot2(theta), t2);
    TMat3 rRigid3 = VL_MS(HRRotTrans3)(RRot2(theta), t2);
    TMat4 cRigid4 = VL_MS(HCRotTrans4)(CRot3(axis, theta), t3);
    TMat4 rRigid4 = VL_MS(HRRotTrans4)(RRot3(axis, theta), t3);

    VLT_CHECK_MAT_NEAR(InvHCRigid(cRigid3) * cRigid3, TMat3(vl_I), TEST_EPS * 10);
    VLT_CHECK_MAT_NEAR(rRigid3 * InvHRRigid(rRigid3), TMat3(vl_I), TEST_EPS * 10);
    VLT_CHECK_MAT_NEAR(InvHCRigid(cRigid4) * cRigid4, TMat4(vl_I), TEST_EPS * 10);
    VLT_CHECK_MAT_NEAR(rRigid4 * InvHRRigid(rRigid4), TMat4(vl_I), TEST_EPS * 10);

    // Affine: non-uniform scale and shear
    TMat2 l2(2, 0.5, -0.3, 1.5);
    TMat3 l3(2, 0.5, 0, -0.3, 1.5, 0.2, 0.1, 0, 0.7);
    TMat3 cAff3 = VL_MS(HCRotTrans3)(l2, t2);
    TMat3 rAff3 = VL_MS(HRRotTrans3)(l2, t2);
    TMat4 cAff4 = VL_MS(HCRotTrans4)(l3, t3);
    TMat4 rAff4 = VL_MS(HRRotTrans4)(l3, t3);

    VLT_CHECK_MAT_NEAR(InvHCAffine(cAff3) * cAff3, TMat3(vl_I), TEST_EPS * 10);
    VLT_CHECK_MAT_NEAR(rAff3 * InvHRAffine(rAff3), TMat3(vl_I), TEST_EPS * 10);
    VLT_CHECK_MAT_NEAR(InvHCAffine(cAff4) * cAff4, TMat4(vl_I), TEST_EPS * 10);
    VLT_CHECK_MAT_NEAR(rAff4 * InvHRAffine(rAff4), TMat4(vl_I), TEST_EPS * 10);
    VLT_CHECK_MAT_NEAR(InvHCAffine(cAff4), inv(cAff4), TEST_EPS * 10);

    TVec3 p(1, 1, 1);
    VLT_CHECK_VEC_NEAR(HApply(InvHCAffine(cAff4), HApply(cAff4, p)), p, TEST_EPS * 10);
}
