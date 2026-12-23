/* lib/sdk/rvl_mtx_mtx44.c  0x80133C34-0x80133CAC. File name and borders are suggestions; see docs/regions/sdk.md. */
#include "wb/sdk.h"


/* 80133C34 size 0x78 proven: 4x4 multiply with division by w */
/* assembly in the original source: only paired single instructions, which C has no operators for */
typedef struct Vec {
    f32 x, y, z;
} Vec;

/* Multiplies a point with a 4x4 projection matrix and divides the result by its w,
   so dst receives ordinary three-part coordinates. */
asm void PSMTX44MultVec(const register f32 matrix[4][4], const register Vec *src, register Vec *dst) {
#define srcXY fp0
#define srcZ1 fp1                   /* z in the first half, 1.0 in the second */
#define outXY fp2
#define outZ fp3
#define ONE fp12
#define invW fp13
    nofralloc
    /* the last row gives w, which every other part is divided by */
    psq_l      srcXY, 0(src), 0, 0
    psq_l      fp2, 0x30(matrix), 0, 0
    psq_l      srcZ1, 8(src), 1, 0
    ps_mul     fp4, srcXY, fp2
    psq_l      fp3, 0x38(matrix), 0, 0
    ps_madd    fp5, srcZ1, fp3, fp4
    ps_merge11 ONE, srcZ1, srcZ1
    ps_sum0    invW, fp5, fp5, fp5
    psq_l      fp4, 0x00(matrix), 0, 0
    ps_merge00 invW, invW, invW
    psq_l      fp5, 0x08(matrix), 0, 0
    ps_div     invW, ONE, invW
    psq_l      fp6, 0x10(matrix), 0, 0
    psq_l      fp7, 0x18(matrix), 0, 0
    psq_l      fp8, 0x20(matrix), 0, 0
    psq_l      fp9, 0x28(matrix), 0, 0
    /* rows 0 to 2 times the point; each row still is a pair that has to be added up */
    ps_mul     fp4, srcXY, fp4
    ps_madd    outXY, srcZ1, fp5, fp4
    ps_mul     fp6, srcXY, fp6
    ps_madd    outZ, srcZ1, fp7, fp6
    ps_mul     fp8, srcXY, fp8
    ps_sum0    outXY, outXY, outXY, outXY
    ps_madd    fp9, srcZ1, fp9, fp8
    ps_sum1    outXY, outZ, outXY, outZ
    ps_sum0    outZ, fp9, fp9, fp9
    ps_mul     outXY, outXY, invW
    psq_st     outXY, 0(dst), 0, 0
    ps_mul     outZ, outZ, invW
    psq_st     outZ, 8(dst), 1, 0
    blr
#undef srcXY
#undef srcZ1
#undef outXY
#undef outZ
#undef ONE
#undef invW
}
