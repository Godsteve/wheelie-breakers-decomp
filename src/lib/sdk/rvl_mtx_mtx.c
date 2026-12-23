/* lib/sdk/rvl_mtx_mtx.c  0x80132F9C-0x80133134. File name and borders are suggestions; see docs/regions/sdk.md. */
#include "wb/sdk.h"


/* 80132F9C size 0x198 likely: order and size */
/* assembly in the original source: only paired single instructions, which C has no operators for */
extern const f32 Unit01[2];                 /* 0.0, 1.0 */

/* Multiplies one 3x4 matrix with every matrix of an array: dst[i] = a * src[i].
   There must be at least two of them, because the first and the last run outside the loop.
   Each name below holds two neighbouring parts of a row: a10 is a[1][0] and a[1][1]. */
#define a00  fp0
#define a02  fp1
#define a10  fp2
#define a12  fp3
#define a20  fp4
#define a22  fp5
#define b00  fp6
#define b02  fp7
#define b10  fp8
#define b12  fp9
#define b20  fp10
#define b22  fp11
#define d00  fp12
#define d02  fp13
#define d10  fp31
#define d12  fp30
#define d20  fp29
#define d22  fp28
#define unit fp27

/* Multiplies the matrix a with each of the count matrices in src and writes the results to dst. It works on two
 * numbers at a time (paired singles) and needs at least two matrices, because the last one is done after the
 * loop. */
asm void PSMTXConcatArray(const register f32 a[3][4], const register f32 (*src)[3][4], register f32 (*dst)[3][4],
                          register u32 count) {
    nofralloc
    stwu      r1, -0x60(r1)
    /* save the registers that belong to the caller */
    stfd      f31, 0x50(r1)
    psq_st    f31, 0x58(r1), 0, 0
    stfd      f30, 0x40(r1)
    psq_st    f30, 0x48(r1), 0, 0
    stfd      f29, 0x30(r1)
    psq_st    f29, 0x38(r1), 0, 0
    stfd      f28, 0x20(r1)
    psq_st    f28, 0x28(r1), 0, 0
    stfd      f27, 0x10(r1)
    psq_st    f27, 0x18(r1), 0, 0
    /* the first matrix is only read once and stays in registers */
    addi      r0, count, -1
    psq_l     a00, 0x0(a), 0, 0
    psq_l     a02, 0x8(a), 0, 0
    la        r6, Unit01
    psq_l     a10, 0x10(a), 0, 0
    psq_l     a12, 0x18(a), 0, 0
    psq_l     a20, 0x20(a), 0, 0
    psq_l     a22, 0x28(a), 0, 0
    mtctr     r0
    /* first half of the first product: rows of b weighted with the parts of a */
    psq_l     b00, 0x0(src), 0, 0
    psq_l     b02, 0x8(src), 0, 0
    ps_muls0  d00, b00, a00
    psq_l     b10, 0x10(src), 0, 0
    ps_muls0  d10, b00, a10
    psq_l     b20, 0x20(src), 0, 0
    ps_muls0  d20, b00, a20
    psq_l     b12, 0x18(src), 0, 0
    ps_madds1 d00, b10, a00, d00
    psq_l     unit, 0x0(r6), 0, 0
    ps_madds1 d10, b10, a10, d10
    psq_l     b22, 0x28(src), 0, 0
    ps_madds1 d20, b10, a20, d20
    ps_muls0  d02, b02, a00
    ps_muls0  d12, b02, a10
    ps_muls0  d22, b02, a20
    ps_madds0 d00, b20, a02, d00
    ps_madds0 d10, b20, a12, d10
    ps_madds0 d20, b20, a22, d20
    ps_madds1 d02, b12, a00, d02
    psq_st    d00, 0x0(dst), 0, 0
    ps_madds1 d12, b12, a10, d12
    ps_madds1 d22, b12, a20, d22
    psq_st    d10, 0x10(dst), 0, 0
next:
    /* finish one product while the next matrix is already being read: the loop overlaps the two,
       so that no cycle is lost waiting for memory */
    ps_madds0 d02, b22, a02, d02
    psq_l     b00, 0x30(src), 0, 0
    ps_madds0 d12, b22, a12, d12
    psq_st    d20, 0x20(dst), 0, 0
    ps_madds0 d22, b22, a22, d22
    psq_l     b10, 0x40(src), 0, 0
    ps_madd   d02, unit, a02, d02
    psq_l     b20, 0x50(src), 0, 0
    ps_muls0  d00, b00, a00
    psq_l     b02, 0x38(src), 0, 0
    ps_muls0  d10, b00, a10
    psq_l     b12, 0x48(src), 0, 0
    psq_st    d02, 0x8(dst), 0, 0
    ps_madd   d12, unit, a12, d12
    ps_madds1 d00, b10, a00, d00
    psq_l     b22, 0x58(src), 0, 0
    ps_muls0  d20, b00, a20
    addi      src, src, 0x30
    psq_st    d12, 0x18(dst), 0, 0
    ps_madd   d22, unit, a22, d22
    ps_madds1 d10, b10, a10, d10
    ps_madds1 d20, b10, a20, d20
    psq_st    d22, 0x28(dst), 0, 0
    ps_madds0 d00, b20, a02, d00
    ps_muls0  d02, b02, a00
    ps_muls0  d12, b02, a10
    ps_muls0  d22, b02, a20
    psq_st    d00, 0x30(dst), 0, 0
    ps_madds0 d10, b20, a12, d10
    ps_madds0 d20, b20, a22, d20
    ps_madds1 d02, b12, a00, d02
    psq_st    d10, 0x40(dst), 0, 0
    ps_madds1 d12, b12, a10, d12
    ps_madds1 d22, b12, a20, d22
    addi      dst, dst, 0x30
    bdnz      next
    /* the last product has no successor to overlap with */
    ps_madds0 d02, b22, a02, d02
    psq_st    d20, 0x20(dst), 0, 0
    ps_madds0 d12, b22, a12, d12
    ps_madds0 d22, b22, a22, d22
    ps_madd   d02, unit, a02, d02
    ps_madd   d12, unit, a12, d12
    ps_madd   d22, unit, a22, d22
    psq_st    d02, 0x8(dst), 0, 0
    psq_st    d12, 0x18(dst), 0, 0
    psq_st    d22, 0x28(dst), 0, 0
    /* give them back */
    psq_l     f31, 0x58(r1), 0, 0
    lfd       f31, 0x50(r1)
    psq_l     f30, 0x48(r1), 0, 0
    lfd       f30, 0x40(r1)
    psq_l     f29, 0x38(r1), 0, 0
    lfd       f29, 0x30(r1)
    psq_l     f28, 0x28(r1), 0, 0
    lfd       f28, 0x20(r1)
    psq_l     f27, 0x18(r1), 0, 0
    lfd       f27, 0x10(r1)
    addi      r1, r1, 0x60
    blr
}

#undef a00
#undef a02
#undef a10
#undef a12
#undef a20
#undef a22
#undef b00
#undef b02
#undef b10
#undef b12
#undef b20
#undef b22
#undef d00
#undef d02
#undef d10
#undef d12
#undef d20
#undef d22
#undef unit
