/* lib/libs/nw4r_g3d_g3d_cpu__80224684.c: CalcViewTexMtx__Q34nw4r3g3d6detailFPQ34nw4r4math5MTX34PCQ34nw4r4math5MTX34. Belongs to lib/libs/nw4r_g3d_g3d_cpu.c, kept apart because its declarations differ from its neighbours'. */
/* 80224684 size 0x108 guess: paired-single 3x3 inverse */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_layout -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
#include "wb/ogws_g3d.h"

namespace nw4r {
namespace g3d {
namespace detail {

/* Assembly in the original library: only paired single instructions, for which C has no operators. The steps are
 * those of PSMTXInverse in the SDK (libs/petari, CC0), with a different test for matrices without an inverse.
 *
 * A paired register holds two numbers. The first half of the function works out the cofactors of the upper left
 * 3x3 part, two at a time, and from them the determinant. The inverse is their transpose divided by it. */

// Smallest determinant that still counts as "not zero"
extern const f32 det_epsilon;

/* Matrix for texture coordinates that are made from the normals (reflections): the same as the normal matrix, but
 * with three rows of four, the last column empty. When there is no inverse the 3x3 part is copied and the
 * function returns false. */
asm bool CalcViewTexMtx(register math::MTX34* pTex, const register math::MTX34* pView) {
    nofralloc
    // Load the 3x3 part; each row is one single number and one pair
    psq_l      fp0, 0(pView), 1, 0
    psq_l      fp1, 4(pView), 0, 0
    psq_l      fp2, 0x10(pView), 1, 0
    ps_merge10 fp6, fp1, fp0
    psq_l      fp3, 0x14(pView), 0, 0
    psq_l      fp4, 0x20(pView), 1, 0
    ps_merge10 fp7, fp3, fp2
    psq_l      fp5, 0x24(pView), 0, 0

    // Cofactors in fp8 to fp13, determinant in fp7
    ps_mul     fp11, fp3, fp6
    ps_merge10 fp8, fp5, fp4
    ps_mul     fp13, fp5, fp7
    ps_msub    fp11, fp1, fp7, fp11
    ps_mul     fp12, fp1, fp8
    ps_msub    fp13, fp3, fp8, fp13
    lis        r12, det_epsilon@ha
    ps_msub    fp12, fp5, fp6, fp12
    ps_mul     fp7, fp0, fp13
    addi       r12, r12, det_epsilon@l
    ps_mul     fp10, fp3, fp4
    ps_madd    fp7, fp2, fp12, fp7
    psq_l      fp6, 0(r12), 1, 0
    ps_mul     fp9, fp0, fp5
    ps_madd    fp7, fp4, fp11, fp7
    ps_msub    fp10, fp2, fp5, fp10
    ps_msub    fp9, fp1, fp4, fp9
    ps_abs     fp8, fp7

    // Compare the size of the determinant with the limit
    ps_cmpo0   cr0, fp8, fp6
    bge        invert

    // Nothing to copy when source and target are the same matrix
    cmplw      pTex, pView
    beq        same_matrix

    // No inverse: copy the 3x3 part
    psq_st     fp0, 0(pTex), 1, 0
    psq_st     fp2, 0x10(pTex), 1, 0
    psq_st     fp4, 0x20(pTex), 1, 0
    ps_sub     fp6, fp6, fp6
    psq_st     fp1, 4(pTex), 0, 0
    psq_st     fp3, 0x14(pTex), 0, 0
    psq_st     fp5, 0x24(pTex), 0, 0
    psq_st     fp6, 0xc(pTex), 1, 0
    psq_st     fp6, 0x1c(pTex), 1, 0
    psq_st     fp6, 0x2c(pTex), 1, 0

same_matrix:
    li         r3, 0
    blr

invert:
    // Reciprocal of the determinant: an estimate, made exact enough by one Newton step
    fres       fp5, fp7
    ps_mul     fp8, fp1, fp2
    ps_sub     fp6, fp6, fp6
    ps_add     fp1, fp5, fp5
    ps_msub    fp8, fp0, fp3, fp8
    psq_st     fp6, 0xc(pTex), 1, 0
    ps_mul     fp2, fp7, fp5
    psq_st     fp6, 0x1c(pTex), 1, 0
    psq_st     fp6, 0x2c(pTex), 1, 0
    ps_nmsub   fp0, fp5, fp2, fp1

    // Scale the cofactors and store them row by row
    ps_muls0   fp13, fp13, fp0
    ps_muls0   fp12, fp12, fp0
    psq_st     fp13, 0(pTex), 0, 0
    ps_muls0   fp11, fp11, fp0
    psq_st     fp12, 0x10(pTex), 0, 0
    ps_muls0   fp10, fp10, fp0
    psq_st     fp11, 0x20(pTex), 0, 0
    ps_muls0   fp9, fp9, fp0
    psq_st     fp10, 8(pTex), 1, 0
    ps_muls0   fp8, fp8, fp0
    psq_st     fp9, 0x18(pTex), 1, 0
    psq_st     fp8, 0x28(pTex), 1, 0

    li         r3, 1
    blr
}

} // namespace detail
} // namespace g3d
} // namespace nw4r
