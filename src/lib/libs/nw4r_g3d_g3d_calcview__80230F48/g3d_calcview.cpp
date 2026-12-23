/* lib/libs/nw4r_g3d_g3d_calcview__80230F48/g3d_calcview.cpp. Whole file, kept in src_hand/units/g3d_calcview.cpp */
/* wb-unit: 80230F48 80232B1C */
/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_game -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
/* wb-raw: the file uses an unnamed namespace, and the compiler writes the file name into the names of its contents */
#include "wb/ogws_g3d.h"
#include <algorithm>

/* From the world to the camera: the view matrices of a model, and the billboards.
 *
 * A billboard is a part of a model that always turns to the viewer, such as a flame or a glow made of one flat
 * picture. There are six kinds:
 *     Std, PerspStd    turn completely
 *     Rot, PerspRot    the same, but keep the rotation of the node about the line of sight
 *     Y, PerspY        only turn about their own y axis, like a tree
 * The plain ones face the plane of the screen, the "Persp" ones the position of the camera.
 *
 * Based on nw4r/g3d/g3d_calcview.cpp of doldecomp/ogws (CC0), changed to what this game does. */

typedef nw4r::math::MTX34 Matrix34;
extern "C" {
Matrix34* nw4r_g3d_detail_workmem_GetBillboardMtxTemporary(void);
void nw4r_ut_LC_LoadBlocks(void* dst, void* src, u32 blocks);
}

namespace nw4r {
namespace g3d {

namespace detail {
void CalcViewNrmMtx(math::MTX33* viewNrm, const math::MTX34* viewPos);
void CalcViewTexMtx(math::MTX34* viewTex, const math::MTX34* viewPos);
u32 CalcInvWorldMtx(math::MTX34* inverse, const math::MTX34* world);
}

namespace {

/* The assembly below names the parts of the structures. */
using math::MTX34;
using math::VEC3;

/* a determinant smaller than this counts as 0 */
extern const f32 norm_epsilon[2];

/* a direction shorter than this cannot be brought to length 1; the matrix is cleared instead and nothing is seen */
const f32 MIN_LENGTH = 1.0e-18f;

/* Finds the y axis of a node as its parent sees it: outAxis = inverse(parentMtx) * (y axis of modelMtx).
 * Only x and y are calculated, z is 0; that is enough for a plane that faces the screen.
 *
 * This is assembly in the library too. It works on two numbers at a time with the "paired single" instructions of the
 * processor. The first half calculates the needed part of the inverse and the determinant. If that is almost 0, the
 * parent has no usable direction and the result is 0. fres only gives a rough 1 / determinant; the ps_nmsub line
 * makes it exact. */
asm void GetModelLocalAxisY2(register math::VEC3* outAxis, register const math::MTX34* modelMtx,
                             register const math::MTX34* parentMtx) {
    nofralloc

    psq_l      f0, MTX34._00(parentMtx), 1, 0
    psq_l      f1, MTX34._01(parentMtx), 0, 0
    psq_l      f2, MTX34._10(parentMtx), 1, 0
    ps_merge10 f6, f1, f0
    psq_l      f3, MTX34._11(parentMtx), 0, 0
    psq_l      f4, MTX34._20(parentMtx), 1, 0
    ps_merge10 f7, f3, f2
    psq_l      f5, MTX34._21(parentMtx), 0, 0
    ps_mul     f11, f3, f6
    ps_mul     f13, f5, f7
    ps_merge10 f8, f5, f4
    ps_msub    f11, f1, f7, f11
    ps_mul     f12, f1, f8
    ps_msub    f13, f3, f8, f13
    lis        r12, norm_epsilon@ha
    psq_l      f3, MTX34._12(modelMtx), 1, 0
    ps_msub    f12, f5, f6, f12
    addi       r12, r12, norm_epsilon@l
    ps_mul     f7, f0, f13
    ps_mul     f9, f0, f5
    psq_l      f6, 0(r12), 1, 0
    ps_madd    f7, f2, f12, f7
    ps_sub     f13, f13, f13
    psq_l      f2, MTX34._02(modelMtx), 1, 0
    ps_madd    f7, f4, f11, f7
    ps_msub    f9, f1, f4, f9
    psq_l      f1, MTX34._10(modelMtx), 0, 0
    ps_abs     f8, f7
    psq_st     f13, VEC3.z(outAxis), 1, 0
    ps_cmpo0   cr0, f8, f6
    bge        isInvertible
    psq_st     f13, VEC3.x(outAxis), 0, 0
    blr
isInvertible:
    fres       f8, f7
    psq_l      f0, MTX34._00(modelMtx), 0, 0
    ps_add     f11, f8, f8
    ps_mul     f10, f7, f8
    ps_merge00 f4, f0, f1
    ps_nmsub   f8, f8, f10, f11
    ps_merge11 f5, f0, f1
    ps_merge00 f6, f2, f3
    ps_muls0   f12, f12, f8
    ps_muls0   f9, f9, f8
    ps_muls0   f0, f4, f12
    ps_madds1  f0, f5, f12, f0
    ps_madds0  f0, f6, f9, f0
    psq_st     f0, VEC3.x(outAxis), 0, 0
    blr
}

/* The same with all three parts of the axis, for planes that face the camera itself. */
asm void GetModelLocalAxisY3(register math::VEC3* outAxis, register const math::MTX34* modelMtx,
                             register const math::MTX34* parentMtx) {
    nofralloc

    psq_l      f0, MTX34._00(parentMtx), 1, 0
    psq_l      f1, MTX34._01(parentMtx), 0, 0
    psq_l      f2, MTX34._10(parentMtx), 1, 0
    ps_merge10 f6, f1, f0
    psq_l      f3, MTX34._11(parentMtx), 0, 0
    psq_l      f4, MTX34._20(parentMtx), 1, 0
    ps_merge10 f7, f3, f2
    psq_l      f5, MTX34._21(parentMtx), 0, 0
    ps_mul     f11, f3, f6
    ps_mul     f13, f5, f7
    ps_merge10 f8, f5, f4
    ps_msub    f11, f1, f7, f11
    ps_mul     f12, f1, f8
    ps_msub    f13, f3, f8, f13
    lis        r12, norm_epsilon@ha
    psq_l      f3, MTX34._12(modelMtx), 1, 0
    ps_msub    f12, f5, f6, f12
    addi       r12, r12, norm_epsilon@l
    ps_mul     f7, f0, f13
    ps_mul     f9, f0, f5
    psq_l      f6, 0(r12), 1, 0
    ps_madd    f7, f2, f12, f7
    ps_sub     f13, f13, f13
    psq_l      f2, MTX34._02(modelMtx), 1, 0
    ps_madd    f7, f4, f11, f7
    ps_msub    f9, f1, f4, f9
    psq_l      f1, MTX34._10(modelMtx), 0, 0
    ps_abs     f8, f7
    psq_st     f13, VEC3.z(outAxis), 1, 0
    ps_cmpo0   cr0, f8, f6
    bge        isInvertible
    psq_st     f13, VEC3.x(outAxis), 0, 0
    blr
isInvertible:
    fres       f8, f7
    psq_l      f0, MTX34._00(modelMtx), 0, 0
    ps_add     f11, f8, f8
    ps_mul     f10, f7, f8
    ps_merge00 f4, f0, f1
    ps_nmsub   f8, f8, f10, f11
    ps_merge11 f5, f0, f1
    ps_merge00 f6, f2, f3
    ps_muls0   f12, f12, f8
    psq_l      f1, MTX34._20(modelMtx), 0, 0
    ps_muls0   f9, f9, f8
    psq_l      f2, MTX34._22(modelMtx), 1, 0
    ps_muls0   f0, f4, f12
    ps_mul     f1, f1, f9
    ps_madds1  f0, f5, f12, f0
    ps_sum0    f1, f1, f1, f1
    ps_madds0  f0, f6, f9, f0
    fmadds     f1, f2, f9, f1
    psq_st     f0, VEC3.x(outAxis), 0, 0
    psq_st     f1, VEC3.z(outAxis), 1, 0
    blr
}

/* Builds a view matrix from a direction and a scale; the position in the last column stays. This form is for planes
   that face the screen: only the direction of their y axis is needed, x stands at a right angle to it. */
inline void SetMdlViewMtxSR(register math::MTX34* viewPos,
                            register const math::VEC3& axisY, register f32 s) {
    register f32 work0, work1;
    register f32 zero = 0.0f;

    ASM (
        psq_l      work0,  VEC3.x(axisY), 0, 0
        ps_muls0   work0,  work0, s
        ps_merge10 work1,  work0, work0
        psq_st     work1,  MTX34._00(viewPos), 0, 0
        ps_neg     work1,  work0
        ps_merge01 work1,  work1, work0
        psq_st     work1,  MTX34._10(viewPos), 0, 0
        stfs       zero, MTX34._02(viewPos)
        stfs       zero, MTX34._12(viewPos)
        psq_st     zero, MTX34._20(viewPos), 0, 0
        stfs       s,      MTX34._22(viewPos)
    )
}

/* The same with a different scale for each axis. */
inline void SetMdlViewMtxSR(register math::MTX34* viewPos,
                            register const math::VEC3& axisY, register f32 sx,
                            register f32 sy, register f32 sz) {

    register f32 work0, work1, work2, work3;
    register f32 zero = 0.0f;

    ASM (
        ps_merge00 work0,  sx, sy
        psq_l      work1,  VEC3.x(axisY), 0, 0
        ps_merge10 work3,  work1, work1
        ps_mul     work3,  work3, work0
        psq_st     work3,  MTX34._00(viewPos), 0, 0
        ps_neg     work2,  work1
        ps_merge01 work3,  work2, work1
        ps_mul     work3,  work3, work0
        psq_st     work3,  MTX34._10(viewPos), 0, 0
        stfs       zero, MTX34._02(viewPos)
        stfs       zero, MTX34._12(viewPos)
        psq_st     zero, MTX34._20(viewPos), 0, 0
        stfs       sz,     MTX34._22(viewPos)
    )
}

/* The general form with all three axes. */
inline void SetMdlViewMtxSR(register math::MTX34* viewPos,
                            register const math::VEC3& axisX,
                            register const math::VEC3& axisY,
                            register const math::VEC3& axisZ, register f32 sx,
                            register f32 sy, register f32 sz) {

    register f32 work0, work1, work2, work3;

    ASM (
        psq_l      work0, VEC3.x(axisX), 0, 0
        psq_l      work1, VEC3.x(axisY), 0, 0
        ps_muls0   work0, work0, sx
        ps_muls0   work1, work1, sy
        ps_merge00 work2, work0, work1
        ps_merge11 work3, work0, work1
        psq_st     work2, MTX34._00(viewPos), 0, 0
        psq_st     work3, MTX34._10(viewPos), 0, 0
        psq_l      work0, VEC3.x(axisZ),         0, 0
        ps_muls0   work0, work0, sz
        stfs       work0, MTX34._02(viewPos)
        ps_merge11 work0, work0, work0
        stfs       work0, MTX34._12(viewPos)
        lfs        work0, VEC3.z(axisX)
        fmuls      work0, work0, sx
        stfs       work0, MTX34._20(viewPos)
        lfs        work0, VEC3.z(axisY)
        fmuls      work0, work0, sy
        stfs       work0, MTX34._21(viewPos)
        lfs        work0, VEC3.z(axisZ)
        fmuls      work0, work0, sz
        stfs       work0, MTX34._22(viewPos)
    )
}

/* length of one column of a matrix, which is the scale along that axis */
inline f32 GetMtx34Scale(const math::MTX34& mtx, int col) {
    return math::FSqrt(mtx.m[0][col] * mtx.m[0][col] + mtx.m[1][col] * mtx.m[1][col] + mtx.m[2][col] * mtx.m[2][col]);
}

/* One function for each kind of billboard; the kind is the index. */
typedef void (*BillboardFunc)(math::MTX34* viewPos, const math::MTX34* modelMtxArray, bool uniformScale,
                              const math::MTX34* viewMtx, const ResMdl mdl, const u32 mtxID);
extern const BillboardFunc bbFunc[ResNodeData::NUM_BILLBOARD];

} // namespace

extern "C" {

/* the plane faces the screen */
void nw4r_g3d_CalcBillboard_Std(math::MTX34* viewPos, const math::MTX34* modelMtxArray, bool uniformScale,
                                     const math::MTX34* viewMtx, const ResMdl mdl, const u32 id) {
    math::VEC3 vy(viewPos->_01, viewPos->_11, 0.0f);
    if (!(math::FAbs(vy.x) < MIN_LENGTH && math::FAbs(vy.y) < MIN_LENGTH)) {
        math::VEC3Normalize(&vy, &vy);

        if (uniformScale) {
            f32 s = GetMtx34Scale(modelMtxArray[id], 0);
            SetMdlViewMtxSR(viewPos, vy, s);
        } else {
            f32 sx = GetMtx34Scale(modelMtxArray[id], 0);
            f32 sy = GetMtx34Scale(modelMtxArray[id], 1);
            f32 sz = GetMtx34Scale(modelMtxArray[id], 2);
            SetMdlViewMtxSR(viewPos, vy, sx, sy, sz);
        }
        return;
    }
    math::MTX34Zero(viewPos);
}

/* the plane faces the camera */
void nw4r_g3d_CalcBillboard_PerspStd(math::MTX34* viewPos, const math::MTX34* modelMtxArray, bool uniformScale,
                                     const math::MTX34* viewMtx, const ResMdl mdl, const u32 id) {
    math::VEC3 vx;
    math::VEC3 vy(viewPos->_01, viewPos->_11, viewPos->_21);
    math::VEC3 vz(-viewPos->_03, -viewPos->_13, -viewPos->_23);
    if (!(math::FAbs(vz.x) < MIN_LENGTH && math::FAbs(vz.y) < MIN_LENGTH && math::FAbs(vz.z) < MIN_LENGTH)) {
        math::VEC3Normalize(&vz, &vz);
        math::VEC3Cross(&vx, &vy, &vz);
        if (!(math::FAbs(vx.x) < MIN_LENGTH && math::FAbs(vx.y) < MIN_LENGTH && math::FAbs(vx.z) < MIN_LENGTH)) {
            math::VEC3Normalize(&vx, &vx);
            math::VEC3Cross(&vy, &vz, &vx);

            if (uniformScale) {
                f32 s = GetMtx34Scale(modelMtxArray[id], 0);
                SetMdlViewMtxSR(viewPos, vx, vy, vz, s, s, s);
            } else {
                f32 sx = GetMtx34Scale(modelMtxArray[id], 0);
                f32 sy = GetMtx34Scale(modelMtxArray[id], 1);
                f32 sz = GetMtx34Scale(modelMtxArray[id], 2);
                SetMdlViewMtxSR(viewPos, vx, vy, vz, sx, sy, sz);
            }
            return;
        }
    }
    math::MTX34Zero(viewPos);
}

/* faces the screen, keeps the rotation of the node about the view axis */
void nw4r_g3d_CalcBillboard_Rot(math::MTX34* viewPos, const math::MTX34* modelMtxArray, bool uniformScale,
                                     const math::MTX34* viewMtx, const ResMdl mdl, const u32 id) {
    math::VEC3 vy;
    int nodeID = mdl.GetResMdlInfo().GetNodeIDFromMtxID(id);
    if (nodeID >= 0) {
        ResNode node = mdl.GetResNode(nodeID);
        ResNode parent = node.GetParentNode();
        if (parent.IsValid()) {
            u32 parentMtxID = parent.GetMtxID();
            GetModelLocalAxisY2(&vy, &modelMtxArray[id], &modelMtxArray[parentMtxID]);
        } else {
            vy.x = modelMtxArray[id]._01;
            vy.y = modelMtxArray[id]._11;
            vy.z = 0.0f;
        }
    } else {
        vy.x = modelMtxArray[id]._01;
        vy.y = modelMtxArray[id]._11;
        vy.z = 0.0f;
    }

    if (!(math::FAbs(vy.x) < MIN_LENGTH && math::FAbs(vy.y) < MIN_LENGTH)) {
        math::VEC3Normalize(&vy, &vy);

        if (uniformScale) {
            f32 s = GetMtx34Scale(modelMtxArray[id], 0);
            SetMdlViewMtxSR(viewPos, vy, s);
        } else {
            f32 sx = GetMtx34Scale(modelMtxArray[id], 0);
            f32 sy = GetMtx34Scale(modelMtxArray[id], 1);
            f32 sz = GetMtx34Scale(modelMtxArray[id], 2);
            SetMdlViewMtxSR(viewPos, vy, sx, sy, sz);
        }
        return;
    }
    math::MTX34Zero(viewPos);
}

/* faces the camera, keeps the rotation of the node about the view axis */
void nw4r_g3d_CalcBillboard_PerspRot(math::MTX34* viewPos, const math::MTX34* modelMtxArray, bool uniformScale,
                                     const math::MTX34* viewMtx, const ResMdl mdl, const u32 id) {
    math::VEC3 vx;
    math::VEC3 vy;
    math::VEC3 vz(-viewPos->_03, -viewPos->_13, -viewPos->_23);
    int nodeID = mdl.GetResMdlInfo().GetNodeIDFromMtxID(id);
    if (nodeID >= 0) {
        ResNode node = mdl.GetResNode(nodeID);
        ResNode parent = node.GetParentNode();
        if (parent.IsValid()) {
            u32 parentMtxID = parent.GetMtxID();
            GetModelLocalAxisY3(&vy, &modelMtxArray[id], &modelMtxArray[parentMtxID]);
        } else {
            vy.x = modelMtxArray[id]._01;
            vy.y = modelMtxArray[id]._11;
            vy.z = modelMtxArray[id]._21;
        }
    } else {
        vy.x = modelMtxArray[id]._01;
        vy.y = modelMtxArray[id]._11;
        vy.z = modelMtxArray[id]._21;
    }

    if (!(math::FAbs(vz.x) < MIN_LENGTH && math::FAbs(vz.y) < MIN_LENGTH && math::FAbs(vz.z) < MIN_LENGTH)) {
        math::VEC3Normalize(&vz, &vz);
        math::VEC3Cross(&vx, &vy, &vz);
        if (!(math::FAbs(vx.x) < MIN_LENGTH && math::FAbs(vx.y) < MIN_LENGTH && math::FAbs(vx.z) < MIN_LENGTH)) {
            math::VEC3Normalize(&vx, &vx);
            math::VEC3Cross(&vy, &vz, &vx);

            if (uniformScale) {
                f32 s = GetMtx34Scale(modelMtxArray[id], 0);
                SetMdlViewMtxSR(viewPos, vx, vy, vz, s, s, s);
            } else {
                f32 sx = GetMtx34Scale(modelMtxArray[id], 0);
                f32 sy = GetMtx34Scale(modelMtxArray[id], 1);
                f32 sz = GetMtx34Scale(modelMtxArray[id], 2);
                SetMdlViewMtxSR(viewPos, vx, vy, vz, sx, sy, sz);
            }
            return;
        }
    }
    math::MTX34Zero(viewPos);
}

/* turns about its y axis towards the screen */
void nw4r_g3d_CalcBillboard_Y(math::MTX34* viewPos, const math::MTX34* modelMtxArray, bool uniformScale,
                                     const math::MTX34* viewMtx, const ResMdl mdl, const u32 id) {
    math::VEC3 vz;
    math::VEC3 vy(viewPos->_01, viewPos->_11, viewPos->_21);
    math::VEC3 vx(vy.y, -vy.x, 0.0f);
    if (!(math::FAbs(vy.x) < MIN_LENGTH && math::FAbs(vy.y) < MIN_LENGTH && math::FAbs(vy.z) < MIN_LENGTH)) {
        f32 sy = GetMtx34Scale(modelMtxArray[id], 1);
        math::VEC3Scale(&vy, &vy, math::FInv(sy));
        if (!(math::FAbs(vx.x) < MIN_LENGTH && math::FAbs(vx.y) < MIN_LENGTH)) {
            math::VEC3Normalize(&vx, &vx);
            math::VEC3Cross(&vz, &vx, &vy);

            if (uniformScale) {
                SetMdlViewMtxSR(viewPos, vx, vy, vz, sy, sy, sy);
            } else {
                f32 sx = GetMtx34Scale(modelMtxArray[id], 0);
                f32 sz = GetMtx34Scale(modelMtxArray[id], 2);
                SetMdlViewMtxSR(viewPos, vx, vy, vz, sx, sy, sz);
            }
            return;
        }
    }
    math::MTX34Zero(viewPos);
}

/* turns about its y axis towards the camera */
void nw4r_g3d_CalcBillboard_PerspY(math::MTX34* viewPos, const math::MTX34* modelMtxArray, bool uniformScale,
                                     const math::MTX34* viewMtx, const ResMdl mdl, const u32 id) {
    math::VEC3 vx;
    math::VEC3 vy(viewPos->_01, viewPos->_11, viewPos->_21);
    math::VEC3 vz(-viewPos->_03, -viewPos->_13, -viewPos->_23);
    if (!(math::FAbs(vy.x) < MIN_LENGTH && math::FAbs(vy.y) < MIN_LENGTH && math::FAbs(vy.z) < MIN_LENGTH)) {
        f32 sy = GetMtx34Scale(modelMtxArray[id], 1);
        math::VEC3Scale(&vy, &vy, math::FInv(sy));
        math::VEC3Cross(&vx, &vy, &vz);
        if (!(math::FAbs(vx.x) < MIN_LENGTH && math::FAbs(vx.y) < MIN_LENGTH && math::FAbs(vx.z) < MIN_LENGTH)) {
            math::VEC3Normalize(&vx, &vx);
            math::VEC3Cross(&vz, &vx, &vy);

            if (uniformScale) {
                SetMdlViewMtxSR(viewPos, vx, vy, vz, sy, sy, sy);
            } else {
                f32 sx = GetMtx34Scale(modelMtxArray[id], 0);
                f32 sz = GetMtx34Scale(modelMtxArray[id], 2);
                SetMdlViewMtxSR(viewPos, vx, vy, vz, sx, sy, sz);
            }
            return;
        }
    }
    math::MTX34Zero(viewPos);
}

} // extern "C"

/* Calculates the view matrices of a model: world matrix times camera, for positions, normals and (optional)
 * reflections. Billboards, which always face the camera, are turned here as well. */
void CalcView(math::MTX34* viewPosArray, math::MTX33* viewNrmArray,
              const math::MTX34* modelMtxArray,
              const u32* modelMtxAttribArray, u32 numMtx,
              const math::MTX34* viewMtx, const ResMdl mdl,
              math::MTX34* viewTexMtxArray) {

    if (numMtx <= 0) {
        return;
    }

    math::MTX34* vArray;
    math::MTX33* nArray;
    math::MTX34* curTArray;

    u32 sizeVArray = align32(numMtx * sizeof(math::MTX34));
    u32 sizeNArray = align32(numMtx * sizeof(math::MTX33));
    u32 sizeTArray = align32(numMtx * sizeof(math::MTX34));

    vArray = viewPosArray;

    if (numMtx > 1) {
        math::MTX34MultArray(vArray, viewMtx, modelMtxArray, numMtx);
    } else {
        math::MTX34Mult(vArray, viewMtx, modelMtxArray);
    }

    math::MTX34* bbMtxArray = nw4r_g3d_detail_workmem_GetBillboardMtxTemporary();

    for (u32 i = 0; i < numMtx; i++) {
        u32 attr = modelMtxAttribArray[i];

        ResNodeData::Billboard bbType =
            detail::WorldMtxAttr::GetBillboard(attr);

        if (bbType != ResNodeData::BILLBOARD_OFF) {
            math::MTX34& vMtx = vArray[i];

            bbFunc[bbType](&vMtx, modelMtxArray,
                           detail::WorldMtxAttr::IsAllScaleUniform(attr),
                           viewMtx, mdl, i);

            s32 nodeID = mdl.GetResMdlInfo().GetNodeIDFromMtxID(i);
            ResNode node = mdl.GetResNode(static_cast<u32>(nodeID));

            if (node.IsValid() && node.GetChildNode().IsValid()) {
                /* The children of a billboard turn with it, so the way from the normal to the turned matrix is kept
                   for them. */
                math::MTX34 invWorld;

                u32 ret = detail::CalcInvWorldMtx(&invWorld, &modelMtxArray[i]);
                if (ret == TRUE) {
                    math::MTX34Mult(&bbMtxArray[i], &vArray[i], &invWorld);
                } else {
                    math::MTX34Identity(&bbMtxArray[i]);
                    bbMtxArray[i]._03 = viewMtx->_03;
                    bbMtxArray[i]._13 = viewMtx->_13;
                    bbMtxArray[i]._23 = viewMtx->_23;
                }
            }
        } else {
            s32 nodeID = mdl.GetResMdlInfo().GetNodeIDFromMtxID(i);
            if (nodeID < 0) {
                continue;
            }

            ResNode node = mdl.GetResNode(static_cast<u32>(nodeID));
            if (!node.IsValid()) {
                continue;
            }

            /* Only nodes somewhere below a billboard need the correction. */
            if (!(node.ref().flags & ResNodeData::FLAG_BILLBOARD_PARENT)) {
                continue;
            }

            u32 bbMtxID = mdl.GetResNode(node.ref().bbref_nodeid).GetMtxID();

            math::MTX34Mult(&vArray[i], &bbMtxArray[bbMtxID],
                            &modelMtxArray[i]);
        }
    }

    nArray = viewNrmArray;
    curTArray = viewTexMtxArray;

    if (nArray != NULL) {
        for (u32 i = 0; i < numMtx; i++) {
            math::MTX34& vMtx = vArray[i];
            math::MTX33& nMtx = nArray[i];
            u32 attr = modelMtxAttribArray[i];

            /* With the same scale in all directions the normals can use the position matrix as it is. */
            if (detail::WorldMtxAttr::IsAllScaleUniform(attr)) {
                if (curTArray != NULL) {
                    math::MTX34Copy(&curTArray[i], &vMtx);
                    curTArray[i]._03 = curTArray[i]._13 = curTArray[i]._23 =
                        0.0f;
                }

                math::MTX34ToMTX33(&nMtx, &vMtx);
            } else {
                if (curTArray != NULL) {
                    detail::CalcViewTexMtx(&curTArray[i], &vMtx);
                    math::MTX34ToMTX33(&nMtx, &curTArray[i]);
                } else {
                    detail::CalcViewNrmMtx(&nMtx, &vMtx);
                }
            }
        }
    }

    DC::FlushRangeNoSync(vArray, sizeVArray);

    if (nArray != NULL) {
        DC::FlushRangeNoSync(viewNrmArray, sizeNArray);

        if (curTArray != NULL) {
            DC::FlushRangeNoSync(viewTexMtxArray, sizeTArray);
        }
    }
}

/* The same as CalcView, but the results are first written into the fast "locked cache" of the processor. While one
 * block of 40 matrices is being sent to main memory in the background, the next one is calculated in a second
 * set of buffers. */
void CalcView_LC(math::MTX34* viewPosArray, math::MTX33* viewNrmArray,
                 const math::MTX34* modelMtxArray,
                 const u32* modelMtxAttribArray, u32 numMtx,
                 const math::MTX34* viewMtx, const ResMdl mdl,
                 math::MTX34* viewTexMtxArray) {

    if (numMtx <= 0) {
        return;
    }

    detail::MtxCacheMap* mtxCache =
        static_cast<detail::MtxCacheMap*>(ut::LC::GetBase());

    math::MTX34* curVArray =
        reinterpret_cast<math::MTX34*>(mtxCache->currViewArray);
    math::MTX33* curNArray =
        reinterpret_cast<math::MTX33*>(mtxCache->currNrmArray);
    math::MTX34* curTArray =
        reinterpret_cast<math::MTX34*>(mtxCache->currTexArray);

    math::MTX34* prevVArray =
        reinterpret_cast<math::MTX34*>(mtxCache->prevViewArray);
    math::MTX33* prevNArray =
        reinterpret_cast<math::MTX33*>(mtxCache->prevNrmArray);
    math::MTX34* prevTArray =
        reinterpret_cast<math::MTX34*>(mtxCache->prevTexArray);

    u32 sizeVArray = align32(numMtx * sizeof(math::MTX34));
    DC::InvalidateRange(viewPosArray, sizeVArray);

    u32 queueLen = 1;
    u32 sizeNArray, sizeTArray;

    if (viewNrmArray != NULL) {
        queueLen++;

        sizeNArray = align32(numMtx * sizeof(math::MTX33));
        DC::InvalidateRange(viewNrmArray, sizeNArray);

        if (viewTexMtxArray != NULL) {
            queueLen++;

            sizeTArray = align32(numMtx * sizeof(math::MTX34));
            DC::InvalidateRange(viewTexMtxArray, sizeTArray);
        }
    }

    math::MTX34* bbMtxArray = nw4r_g3d_detail_workmem_GetBillboardMtxTemporary();

    ut::LC::QueueWait(0);

    u32 baseMtx;
    for (baseMtx = 0; baseMtx < numMtx; baseMtx += 40) {
        u32 remain = numMtx - baseMtx;

        u32 numBlocks, numBlocksNrm;
        if (remain > 40) {
            remain = 40;
            numBlocks = 60;
            numBlocksNrm = 45;
        } else {
            numBlocks = align32(remain * sizeof(math::MTX34)) / 32;
            numBlocksNrm = align32(remain * sizeof(math::MTX33)) / 32;
        }

        ut::LC::QueueWait(queueLen);

        if (remain > 1) {
            math::MTX34MultArray(curVArray, viewMtx, &modelMtxArray[baseMtx],
                                 remain);
        } else {
            math::MTX34Mult(curVArray, viewMtx, &modelMtxArray[baseMtx]);
        }

        for (u32 i = 0; i < remain; i++) {
            u32 attr = modelMtxAttribArray[baseMtx + i];

            ResNodeData::Billboard bbType =
                detail::WorldMtxAttr::GetBillboard(attr);

            if (bbType != ResNodeData::BILLBOARD_OFF) {
                math::MTX34& vMtx = curVArray[i];

                bbFunc[bbType](&vMtx, modelMtxArray,
                               detail::WorldMtxAttr::IsAllScaleUniform(attr),
                               viewMtx, mdl, baseMtx + i);

                s32 nodeID =
                    mdl.GetResMdlInfo().GetNodeIDFromMtxID(baseMtx + i);

                ResNode node = mdl.GetResNode(static_cast<u32>(nodeID));

                if (node.IsValid() && node.GetChildNode().IsValid()) {
                    /* The children of a billboard turn with it, so the way from the normal to the turned matrix is kept
                       for them. */
                    math::MTX34 invWorld;

                    u32 ret =
                        detail::CalcInvWorldMtx(&invWorld, &modelMtxArray[baseMtx + i]);

                    if (ret == TRUE) {
                        math::MTX34Mult(&bbMtxArray[baseMtx + i],
                                        &curVArray[i], &invWorld);
                    } else {
                        math::MTX34Identity(&bbMtxArray[baseMtx + i]);
                        bbMtxArray[baseMtx + i]._03 = viewMtx->_03;
                        bbMtxArray[baseMtx + i]._13 = viewMtx->_13;
                        bbMtxArray[baseMtx + i]._23 = viewMtx->_23;
                    }
                }
            } else {
                s32 nodeID =
                    mdl.GetResMdlInfo().GetNodeIDFromMtxID(baseMtx + i);
                if (nodeID < 0) {
                    continue;
                }

                ResNode node = mdl.GetResNode(static_cast<u32>(nodeID));
                if (!node.IsValid()) {
                    continue;
                }

                /* Only nodes somewhere below a billboard need the correction. */
                if (!(node.ref().flags & ResNodeData::FLAG_BILLBOARD_PARENT)) {
                    continue;
                }

                u32 bbMtxID =
                    mdl.GetResNode(node.ref().bbref_nodeid).GetMtxID();

                math::MTX34Mult(&curVArray[i], &bbMtxArray[bbMtxID],
                                &modelMtxArray[baseMtx + i]);
            }
        }

        ut::LC::StoreBlocks(&viewPosArray[baseMtx], curVArray, numBlocks);

        if (viewNrmArray != NULL) {
            for (u32 i = 0; i < remain; i++) {
                math::MTX34& vMtx = curVArray[i];
                math::MTX33& nMtx = curNArray[i];
                u32 attr = modelMtxAttribArray[baseMtx + i];

                /* With the same scale in all directions the normals can use the position matrix as it is. */
                if (detail::WorldMtxAttr::IsAllScaleUniform(attr)) {
                    if (viewTexMtxArray != NULL) {
                        math::MTX34Copy(&curTArray[i], &vMtx);

                        curTArray[i]._03 = curTArray[i]._13 =
                            curTArray[i]._23 = 0.0f;
                    }

                    math::MTX34ToMTX33(&nMtx, &vMtx);
                } else {
                    if (viewTexMtxArray != NULL) {
                        detail::CalcViewTexMtx(&curTArray[i], &vMtx);
                        math::MTX34ToMTX33(&nMtx, &curTArray[i]);
                    } else {
                        detail::CalcViewNrmMtx(&nMtx, &vMtx);
                    }
                }
            }
        }

        if (viewNrmArray != NULL) {
            ut::LC::StoreBlocks(&viewNrmArray[baseMtx], curNArray,
                                numBlocksNrm);

            if (viewTexMtxArray != NULL) {
                ut::LC::StoreBlocks(&viewTexMtxArray[baseMtx], curTArray,
                                    numBlocks);
            }
        }

        std::swap(curVArray, prevVArray);
        std::swap(curNArray, prevNArray);
        std::swap(curTArray, prevTArray);
    }
}

/* The same as CalcView_LC, and the world matrices are fetched through the locked cache too: while one block is
 * being calculated, the next one is already on its way. Used when the world matrices were made in main memory. */
void CalcView_LC_DMA_ModelMtx(math::MTX34* viewPosArray,
                              math::MTX33* viewNrmArray,
                              const math::MTX34* modelMtxArray,
                              const u32* modelMtxAttribArray, u32 numMtx,
                              const math::MTX34* viewMtx, const ResMdl mdl,
                              math::MTX34* viewTexMtxArray) {

    if (numMtx <= 0) {
        return;
    }

    detail::MtxCacheMap* mtxCache =
        static_cast<detail::MtxCacheMap*>(ut::LC::GetBase());

    math::MTX34* curMArray =
        reinterpret_cast<math::MTX34*>(mtxCache->currDmaArray);
    math::MTX34* curVArray =
        reinterpret_cast<math::MTX34*>(mtxCache->currViewArray);
    math::MTX33* curNArray =
        reinterpret_cast<math::MTX33*>(mtxCache->currNrmArray);
    math::MTX34* curTArray =
        reinterpret_cast<math::MTX34*>(mtxCache->currTexArray);

    math::MTX34* prevMArray =
        reinterpret_cast<math::MTX34*>(mtxCache->prevDmaArray);
    math::MTX34* prevVArray =
        reinterpret_cast<math::MTX34*>(mtxCache->prevViewArray);
    math::MTX33* prevNArray =
        reinterpret_cast<math::MTX33*>(mtxCache->prevNrmArray);
    math::MTX34* prevTArray =
        reinterpret_cast<math::MTX34*>(mtxCache->prevTexArray);

    u32 sizeVArray = align32(numMtx * sizeof(math::MTX34));
    DC::InvalidateRange(viewPosArray, sizeVArray);

    u32 queueLen = 1;
    u32 sizeNArray, sizeTArray;

    if (viewNrmArray != NULL) {
        queueLen++;

        sizeNArray = align32(numMtx * sizeof(math::MTX33));
        DC::InvalidateRange(viewNrmArray, sizeNArray);

        if (viewTexMtxArray != NULL) {
            queueLen++;

            sizeTArray = align32(numMtx * sizeof(math::MTX34));
            DC::InvalidateRange(viewTexMtxArray, sizeTArray);
        }
    }

    math::MTX34* bbMtxArray = nw4r_g3d_detail_workmem_GetBillboardMtxTemporary();

    ut::LC::QueueWait(0);

    u32 numBlocks;
    if (numMtx > 40) {
        numBlocks = 60;
    } else {
        numBlocks = align32(numMtx * sizeof(math::MTX34)) / 32;
    }

    nw4r_ut_LC_LoadBlocks(curMArray, const_cast<math::MTX34*>(modelMtxArray),
                       numBlocks);

    if (numMtx > 20) {
        ut::LC::QueueWaitEx(0);
    } else {
        ut::LC::QueueWait(0);
    }

    u32 baseMtx;
    for (baseMtx = 0; baseMtx < numMtx; baseMtx += 40) {
        u32 remain = numMtx - baseMtx;

        u32 numBlocks, numBlocksNrm;
        if (remain > 40) {
            remain = 40;
            numBlocks = 60;
            numBlocksNrm = 45;
        } else {
            numBlocks = align32(remain * sizeof(math::MTX34)) / 32;
            numBlocksNrm = align32(remain * sizeof(math::MTX33)) / 32;
        }

        ut::LC::QueueWait(queueLen);

        if (baseMtx + 40 < numMtx) {
            u32 n = numMtx - baseMtx - 40;

            u32 blocks;
            if (n > 40) {
                blocks = 60;
            } else {
                blocks = align32(n * sizeof(math::MTX34)) / 32;
            }

            nw4r_ut_LC_LoadBlocks(
                prevMArray,
                const_cast<math::MTX34*>(&modelMtxArray[baseMtx + 40]),
                blocks);
        }

        if (remain > 1) {
            math::MTX34MultArray(curVArray, viewMtx, curMArray, remain);
        } else {
            math::MTX34Mult(curVArray, viewMtx, curMArray);
        }

        for (u32 i = 0; i < remain; i++) {
            u32 attr = modelMtxAttribArray[baseMtx + i];

            ResNodeData::Billboard bbType =
                detail::WorldMtxAttr::GetBillboard(attr);

            if (bbType != ResNodeData::BILLBOARD_OFF) {
                math::MTX34& vMtx = curVArray[i];

                bbFunc[bbType](&vMtx, modelMtxArray,
                               detail::WorldMtxAttr::IsAllScaleUniform(attr),
                               viewMtx, mdl, baseMtx + i);

                s32 nodeID =
                    mdl.GetResMdlInfo().GetNodeIDFromMtxID(baseMtx + i);

                ResNode node = mdl.GetResNode(static_cast<u32>(nodeID));

                if (node.IsValid() && node.GetChildNode().IsValid()) {
                    /* The children of a billboard turn with it, so the way from the normal to the turned matrix is kept
                       for them. */
                    math::MTX34 invWorld;

                    u32 ret =
                        detail::CalcInvWorldMtx(&invWorld, &modelMtxArray[baseMtx + i]);

                    if (ret == TRUE) {
                        math::MTX34Mult(&bbMtxArray[baseMtx + i],
                                        &curVArray[i], &invWorld);
                    } else {
                        math::MTX34Identity(&bbMtxArray[baseMtx + i]);
                        bbMtxArray[baseMtx + i]._03 = viewMtx->_03;
                        bbMtxArray[baseMtx + i]._13 = viewMtx->_13;
                        bbMtxArray[baseMtx + i]._23 = viewMtx->_23;
                    }
                }
            } else {
                s32 nodeID =
                    mdl.GetResMdlInfo().GetNodeIDFromMtxID(baseMtx + i);
                if (nodeID < 0) {
                    continue;
                }

                ResNode node = mdl.GetResNode(static_cast<u32>(nodeID));
                if (!node.IsValid()) {
                    continue;
                }

                /* Only nodes somewhere below a billboard need the correction. */
                if (!(node.ref().flags & ResNodeData::FLAG_BILLBOARD_PARENT)) {
                    continue;
                }

                u32 bbMtxID =
                    mdl.GetResNode(node.ref().bbref_nodeid).GetMtxID();

                math::MTX34Mult(&curVArray[i], &bbMtxArray[bbMtxID],
                                &modelMtxArray[baseMtx + i]);
            }
        }

        ut::LC::StoreBlocks(&viewPosArray[baseMtx], curVArray, numBlocks);

        if (viewNrmArray != NULL) {
            for (u32 i = 0; i < remain; i++) {
                math::MTX34& vMtx = curVArray[i];
                math::MTX33& nMtx = curNArray[i];
                u32 attr = modelMtxAttribArray[baseMtx + i];

                /* With the same scale in all directions the normals can use the position matrix as it is. */
                if (detail::WorldMtxAttr::IsAllScaleUniform(attr)) {
                    if (viewTexMtxArray != NULL) {
                        math::MTX34Copy(&curTArray[i], &vMtx);

                        curTArray[i]._03 = curTArray[i]._13 =
                            curTArray[i]._23 = 0.0f;
                    }

                    math::MTX34ToMTX33(&nMtx, &vMtx);
                } else {
                    if (viewTexMtxArray != NULL) {
                        detail::CalcViewTexMtx(&curTArray[i], &vMtx);
                        math::MTX34ToMTX33(&nMtx, &curTArray[i]);
                    } else {
                        detail::CalcViewNrmMtx(&nMtx, &vMtx);
                    }
                }
            }
        }

        if (viewNrmArray != NULL) {
            ut::LC::StoreBlocks(&viewNrmArray[baseMtx], curNArray,
                                numBlocksNrm);

            if (viewTexMtxArray != NULL) {
                ut::LC::StoreBlocks(&viewTexMtxArray[baseMtx], curTArray,
                                    numBlocks);
            }
        }

        std::swap(curMArray, prevMArray);
        std::swap(curVArray, prevVArray);
        std::swap(curNArray, prevNArray);
        std::swap(curTArray, prevTArray);
    }
}

} // namespace g3d
} // namespace nw4r
