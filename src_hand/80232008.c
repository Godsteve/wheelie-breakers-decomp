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
void PSVECCrossProduct(const math::VEC3* a, const math::VEC3* b, math::VEC3* out);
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
inline void VEC3Cross(VEC3* out, const VEC3* a, const VEC3* b) {
    PSVECCrossProduct(a, b, out);
}
inline f32 FInv(register f32 x) {
    register f32 work0, work1, work2, work3;
    asm {
        fmr work1, x
        fres work0, work1                   // estimate of 1/x
        ps_add work2, work0, work0          // and one step to improve it
        ps_mul work3, work0, work0
        ps_nmsub work0, work1, work3, work2
    }
    return work0;
}
inline VEC3* VEC3Scale(register VEC3* out, register const VEC3* in, register f32 scale) {
    register f32 work0, work1;
    asm {
        psq_l work0, VEC3.x(in), 0, 0
        ps_muls0 work1, work0, scale
        psq_st work1, VEC3.x(out), 0, 0
        psq_l work0, VEC3.z(in), 1, 0
        ps_muls0 work1, work0, scale
        psq_st work1, VEC3.z(out), 1, 0
    }
    return out;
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

/* rotation (given by its three axes) and scale */
inline void SetMdlViewMtxSR(register math::MTX34* viewPos, register const math::VEC3& rotX, register const math::VEC3& rotY, register const math::VEC3& rotZ,
                            register f32 sx, register f32 sy, register f32 sz) {
    register f32 work0, work1, work2, work3;
    asm {
        psq_l work0, VEC3.x(rotX), 0, 0
        psq_l work1, VEC3.x(rotY), 0, 0
        ps_muls0 work0, work0, sx
        ps_muls0 work1, work1, sy
        ps_merge00 work2, work0, work1
        ps_merge11 work3, work0, work1
        psq_st work2, MTX34._00(viewPos), 0, 0
        psq_st work3, MTX34._10(viewPos), 0, 0
        psq_l work0, VEC3.x(rotZ), 0, 0
        ps_muls0 work0, work0, sz
        stfs work0, MTX34._02(viewPos)
        ps_merge11 work0, work0, work0
        stfs work0, MTX34._12(viewPos)
        lfs work0, VEC3.z(rotX)
        fmuls work0, work0, sx
        stfs work0, MTX34._20(viewPos)
        lfs work0, VEC3.z(rotY)
        fmuls work0, work0, sy
        stfs work0, MTX34._21(viewPos)
        lfs work0, VEC3.z(rotZ)
        fmuls work0, work0, sz
        stfs work0, MTX34._22(viewPos)
    }
}

/* turns about its y axis towards the camera */
extern "C" void nw4r_g3d_CalcBillboard_PerspY(math::MTX34* viewPos, const math::MTX34* modelMtxArray, bool uniformScale, const math::MTX34* viewMtx, const ResMdl mdl, const u32 id) {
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
    MTX34Zero__Q24nw4r4mathFPQ34nw4r4math5MTX34(viewPos);
}

#pragma cplusplus reset
