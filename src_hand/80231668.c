/* wb-flags: -inline auto -ipa file -fp_contract off -Cpp_exceptions off */
#pragma cplusplus on
#include "wb/lib_r4h.h"

namespace nw4r {
namespace math {
struct VEC3 {
    f32 x, y, z;

    VEC3() {}
    VEC3(f32 fx, f32 fy, f32 fz) {
        x = fx;
        y = fy;
        z = fz;
    }
};
struct MTX34 {
    union {
        struct {
            f32 _00, _01, _02, _03;
            f32 _10, _11, _12, _13;
            f32 _20, _21, _22, _23;
        };
        f32 m[3][4];
    };
};
} // namespace math
} // namespace nw4r
using namespace nw4r;
using namespace nw4r::g3d;

extern "C" {
void PSVECNormalize(const math::VEC3* in, math::VEC3* out);
f32 FrSqrt__Q24nw4r4mathFf(f32 x);
void MTX34Zero__Q24nw4r4mathFPQ34nw4r4math5MTX34(math::MTX34* mtx);
}

/* The functions written with paired single instructions are inline assembly in the library itself
   (libs/ogws/include/nw4r/math/math_arithmetic.h, math_types.h and libs/ogws/src/nw4r/g3d/g3d_calcview.cpp). */
namespace nw4r {
namespace math {
inline f32 FAbs(register f32 x) {
    register f32 ax;
    asm {
        fabs ax, x
    }
    return ax;
}
inline f32 FSqrt(f32 x) {
    return x <= 0.0f ? 0.0f : x * FrSqrt__Q24nw4r4mathFf(x);
}
inline void VEC3Normalize(VEC3* out, const VEC3* in) {
    PSVECNormalize(in, out);
}
} // namespace math
} // namespace nw4r

/* a direction shorter than this is not normalized, the matrix is cleared instead */
const f32 MIN_LENGTH = 1.0e-18f;

/* length of one axis of the matrix */
inline f32 GetMtx34Scale(const math::MTX34& mtx, int col) {
    return math::FSqrt(mtx.m[0][col] * mtx.m[0][col] + mtx.m[1][col] * mtx.m[1][col] + mtx.m[2][col] * mtx.m[2][col]);
}

using math::VEC3;
using math::MTX34;

/* rotation about the view axis (given by its y axis) and scale */
inline void SetMdlViewMtxSR(register math::MTX34* viewPos, register const math::VEC3& rotY, register f32 s) {
    register f32 work0, work1;
    register f32 zero = 0.0f;
    asm {
        psq_l work0, VEC3.x(rotY), 0, 0
        ps_muls0 work0, work0, s
        ps_merge10 work1, work0, work0
        psq_st work1, MTX34._00(viewPos), 0, 0
        ps_neg work1, work0
        ps_merge01 work1, work1, work0
        psq_st work1, MTX34._10(viewPos), 0, 0
        stfs zero, MTX34._02(viewPos)
        stfs zero, MTX34._12(viewPos)
        psq_st zero, MTX34._20(viewPos), 0, 0
        stfs s, MTX34._22(viewPos)
    }
}
inline void SetMdlViewMtxSR(register math::MTX34* viewPos, register const math::VEC3& rotY, register f32 sx, register f32 sy, register f32 sz) {
    register f32 work0, work1, work2, work3;
    register f32 zero = 0.0f;
    asm {
        ps_merge00 work0, sx, sy
        psq_l work1, VEC3.x(rotY), 0, 0
        ps_merge10 work3, work1, work1
        ps_mul work3, work3, work0
        psq_st work3, MTX34._00(viewPos), 0, 0
        ps_neg work2, work1
        ps_merge01 work3, work2, work1
        ps_mul work3, work3, work0
        psq_st work3, MTX34._10(viewPos), 0, 0
        stfs zero, MTX34._02(viewPos)
        stfs zero, MTX34._12(viewPos)
        psq_st zero, MTX34._20(viewPos), 0, 0
        stfs sz, MTX34._22(viewPos)
    }
}

namespace nw4r {
namespace g3d {
struct ResMdlInfoData {
    /* 0x00 */ u8 unk00[0x24];
    /* 0x24 */ s32 toMtxIDToNodeID;
};
struct ResNodeData {
    /* 0x00 */ u8 unk00[0x10];
    /* 0x10 */ u32 mtxID;
    /* 0x14 */ u8 unk14[0x48];
    /* 0x5C */ s32 toParentNode;
};
} // namespace g3d
} // namespace nw4r
/* the general information behind the head of the model data */
inline const ResMdlInfoData* GetResMdlInfo(const ResMdl& mdl) {
    return reinterpret_cast<const ResMdlInfoData*>(reinterpret_cast<const u8*>(mdl.ptr()) + 0x4C);
}
inline s32 GetNodeIDFromMtxID(const ResMdlInfoData* info, u32 id) {
    const s32* table = reinterpret_cast<const s32*>(reinterpret_cast<const u8*>(info) + info->toMtxIDToNodeID + sizeof(u32));
    return table[id];
}
inline ResNode GetParentNode(const ResNode& node) {
    return node.ofs_to_obj<ResNode>(node.ref().toParentNode);
}
inline u32 GetMtxID(const ResNode& node) {
    if (node.IsValid()) {
        return node.ptr()->mtxID;
    }
    return 0;
}

extern "C" {
ResNode GetResNode__Q34nw4r3g3d6ResMdlCFi(const ResMdl* self, int index);
/* the y axis of the node relative to its parent */
void GetModelLocalAxisY2_80230F48(math::VEC3* axis, const math::MTX34* modelMtx, const math::MTX34* parentModelMtx);
}

/* faces the screen, keeps the rotation of the node about the view axis */
extern "C" void nw4r_g3d_CalcBillboard_Rot(math::MTX34* viewPos, const math::MTX34* modelMtxArray, bool uniformScale, const math::MTX34* viewMtx, const ResMdl mdl, const u32 id) {
    math::VEC3 vy;
    int nodeID = GetNodeIDFromMtxID(GetResMdlInfo(mdl), id);
    if (nodeID >= 0) {
        ResNode node = GetResNode__Q34nw4r3g3d6ResMdlCFi(&mdl, nodeID);
        ResNode parent = GetParentNode(node);
        if (parent.IsValid()) {
            u32 parentMtxID = GetMtxID(parent);
            GetModelLocalAxisY2_80230F48(&vy, &modelMtxArray[id], &modelMtxArray[parentMtxID]);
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
    MTX34Zero__Q24nw4r4mathFPQ34nw4r4math5MTX34(viewPos);
}

#pragma cplusplus reset
