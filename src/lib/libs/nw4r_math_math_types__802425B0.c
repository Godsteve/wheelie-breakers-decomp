/* lib/libs/nw4r_math_math_types__802425B0.c: MTX34RotXYZFIdx__Q24nw4r4mathFPQ34nw4r4math5MTX34fff. Belongs to lib/libs/nw4r_math_math_types.c, kept apart because its declarations differ from its neighbours'. */
/* 802425B0 size 0x160 likely: three sine and cosine table lookups */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_game -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
#include "wb/ogws_g3d.h"

/* sine and cosine of every 1/256 of a circle, and the steps to the next entry */
struct SinCosEntry {
    f32 sin, cos;
    f32 sinStep, cosStep;
};
extern "C" const SinCosEntry nw4r_math_sSinCosTbl[256];
extern "C" const f32 lbl_803B6650[2]; /* 65536, 65536 */

namespace nw4r {
namespace math {

/* Makes a rotation matrix from three angles: first about x, then y, then z. The angles count 256 to the circle.
 *
 * In C it would read
 *
 *     SinCosFIdx(&sx, &cx, x);   SinCosFIdx(&sy, &cy, y);   SinCosFIdx(&sz, &cz, z);
 *
 *     cy * cz     sx * sy * cz - cx * sz     cx * sy * cz + sx * sz     0
 *     cy * sz     sx * sy * sz + cx * cz     cx * sy * sz - sx * cz     0
 *     -sy         sx * cy                    cx * cy                    0
 *
 * This is assembly in the library too: with the "paired single" instructions the processor works on two numbers at a
 * time, here on x and y or on sine and cosine. f1, f2 and f3 hold the angles at the start. */
asm MTX34* MTX34RotXYZFIdx(register MTX34* mtx, register f32 x, register f32 y, register f32 z) {
    nofralloc

    /* Load the 65536 twice, put x and y into one register and take away the signs. */
    lis        r4, nw4r_math_sSinCosTbl@ha
    la         r0, lbl_803B6650(r2)
    stwu       r1, -0x10(r1)
    addi       r4, r4, nw4r_math_sSinCosTbl@l
    psq_lx     f0, 0, r0, 0, 0
    ps_merge00 f6, f1, f2
    ps_merge00 f0, f0, f0
    ps_abs     f4, f6
    ps_neg     f1, f0
    ps_sub     f2, f0, f0

    /* Bring |x| and |y| below 65536, so that they fit into 16 bits. */
    ps_cmpu0   cr0, f4, f0
    ble        checkY
reduceX:
    ps_sum0    f4, f4, f4, f1
    ps_cmpu0   cr0, f4, f0
    bgt        reduceX
checkY:
    ps_cmpu1   cr0, f4, f0
    ble        reducedXY
    ps_merge10 f4, f4, f4
reduceY:
    ps_sum0    f4, f4, f4, f1
    ps_cmpu0   cr0, f4, f0
    bgt        reduceY
    ps_merge10 f4, f4, f4

    /* Split them: the whole part goes through memory as u16, what is left is the fraction. */
reducedXY:
    psq_st     f4, 8(r1), 0, 3
    psq_l      f7, 8(r1), 0, 3

    /* The same for |z|. */
    fabs       f5, f3
    lwz        r0, 8(r1)
    fcmpu      cr0, f5, f0
    ble        reducedZ
reduceZ:
    fsubs      f5, f5, f0
    fcmpu      cr0, f5, f0
    bgt        reduceZ
reducedZ:
    psq_st     f5, 8(r1), 1, 3

    /* x: table entry = whole part & 255, then value + fraction * step gives sine and cosine together. */
    rlwinm     r5, r0, 0x14, 0x14, 0x1b
    add        r5, r4, r5
    ps_sub     f7, f4, f7
    psq_l      f4, 0(r5), 0, 0
    rlwinm     r6, r0, 4, 0x14, 0x1b
    psq_l      f8, 8(r5), 0, 0
    ps_cmpu0   cr0, f6, f2
    add        r6, r4, r6
    ps_madds0  f0, f8, f7, f4
    psq_l      f4, 0(r6), 0, 0
    psq_l      f8, 8(r6), 0, 0
    lhz        r0, 8(r1)

    /* A negative angle has the negative sine. The cosine stays. */
    bge        signXDone
    ps_neg     f9, f0
    ps_merge01 f0, f9, f0

    /* y */
signXDone:
    ps_madds1  f1, f8, f7, f4
    psq_l      f7, 8(r1), 1, 3
    rlwinm     r0, r0, 4, 0x14, 0x1b
    ps_cmpu1   cr0, f6, f2
    add        r5, r4, r0
    fsubs      f7, f5, f7
    psq_l      f4, 0(r5), 0, 0
    psq_l      f8, 8(r5), 0, 0
    bge        signYDone
    ps_neg     f9, f1
    ps_merge01 f1, f9, f1

    /* z */
signYDone:
    fcmpu      cr0, f3, f2
    ps_madds0  f2, f8, f7, f4
    bge        signZDone
    ps_neg     f9, f2
    ps_merge01 f2, f9, f2

    /* Now f0 = (sin x, cos x), f1 = (sin y, cos y), f2 = (sin z, cos z). Multiply out the three rotations. */
signZDone:
    ps_neg     f3, f0
    ps_muls1   f5, f2, f1
    ps_sub     f7, f0, f0
    ps_merge10 f3, f3, f0
    ps_merge10 f6, f5, f5
    ps_muls0   f4, f0, f2
    psq_st     f7, MTX34._23(mtx), 1, 0
    ps_muls0   f8, f3, f2
    psq_st     f6, MTX34._00(mtx), 1, 0
    ps_muls1   f6, f0, f2
    ps_muls1   f2, f3, f2
    ps_madds0  f6, f6, f1, f8
    ps_neg     f2, f2
    psq_st     f6, MTX34._01(mtx), 0, 0
    ps_merge00 f6, f7, f5
    psq_st     f6, MTX34._03(mtx), 0, 0
    ps_madds0  f6, f4, f1, f2
    psq_st     f6, MTX34._11(mtx), 0, 0
    ps_neg     f6, f1
    ps_merge00 f6, f7, f6
    psq_st     f6, MTX34._13(mtx), 0, 0
    ps_muls1   f6, f0, f1
    psq_st     f6, MTX34._21(mtx), 0, 0
    addi       r1, r1, 0x10
    blr
}

} // namespace math
} // namespace nw4r
