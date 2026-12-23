/* lib/sdk/runtime_runtime.c  0x8014EF54-0x8014F008. File name and borders are suggestions; see docs/regions/sdk.md. */
#include "wb/sdk.h"

asm f32 __cvt_sll_flt(void);

/* 8014EF54 size 0xB4 proven: s64 to float */
/* assembly in the original source: compiler support code that works on the carry bit */
/* Turns a signed 64 bit number (high word in r3, low word in r4) into a float in f1.
   The compiler calls it for every such cast. The result is first put together as a double, in
   integer registers, and rounded so that the last step to a float cannot round a second time. */
asm f32 __cvt_sll_flt(void) {
#define hi r3
#define lo r4
#define sign r5
#define exponent r6
#define shift r7
    nofralloc
    stwu    r1, -0x10(r1)
    rlwinm. sign, hi, 0, 0, 0
    beq     positive
    subfic  lo, lo, 0               /* continue with the absolute value */
    subfze  hi, hi
positive:
    or.     r7, hi, lo
    li      exponent, 0
    beq     store                   /* 0 has all bits clear in both formats */

    /* move the highest set bit to the top: count the zeros in front of it. The zeros of the
       low word only count when the high word is empty (its count is 32) */
    cntlzw  shift, hi
    cntlzw  r8, lo
    rlwinm  r9, shift, 26, 0, 4
    srawi   r9, r9, 31
    and     r9, r9, r8
    add     shift, shift, r9
    subfic  r8, shift, 32
    addic   r9, shift, -32
    slw     hi, hi, shift
    srw     r10, lo, r8
    or      hi, hi, r10
    slw     r10, lo, r9
    or      hi, hi, r10
    slw     lo, lo, shift
    subf    exponent, shift, exponent

    /* 11 bits do not fit into a double: round to the nearest, and to the even one if it is a tie */
    clrlwi  r7, lo, 21
    cmpwi   r7, 0x400
    addi    exponent, exponent, 1023 + 63
    blt     pack
    bgt     roundUp
    rlwinm. r7, lo, 0, 20, 20
    beq     pack
roundUp:
    addic   lo, lo, 0x800
    addze   hi, hi
    addze   exponent, exponent
pack:
    /* sign, exponent and fraction take their places in the two words of the double */
    rotlwi  lo, lo, 21
    rlwimi  lo, hi, 21, 0, 10
    rlwinm  hi, hi, 21, 12, 31
    slwi    exponent, exponent, 20
    or      hi, exponent, hi
    or      hi, sign, hi
store:
    stw     hi, 8(r1)
    stw     lo, 12(r1)
    lfd     f1, 8(r1)
    frsp    f1, f1
    addi    r1, r1, 0x10
    blr
#undef hi
#undef lo
#undef sign
#undef exponent
#undef shift
}
