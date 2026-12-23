/* lib/sdk/runtime_gecko_exceptionppc__801501E8.c: ExPPC_LongJump. Belongs to lib/sdk/runtime_gecko_exceptionppc.c, kept apart because its declarations differ from its neighbours'. */
/* 801501E8 size 0x104 guess: restores all registers and jumps to the catch block */
#include "wb/sdk.h"

/* wb-cc: GC/3.0a5 */
/* assembly in the original source: it handles registers that C code cannot name */
/* The registers of the function that throws, as the unwinder passes them on (ThrowContext). */
#define FPR(n)         ((n) * 16)               /* the full double ... */
#define FPR_PAIR(n)    ((n) * 16 + 8)           /* ... and the same register as two floats */
#define GPR(n)         (0x200 + (n) * 4)
#define CTX_CR         0x280
#define CTX_SP         0x284
#define CTX_THROW_SP   0x28C

#define LOAD_FPR(n)                              \
    addi    r7, context, FPR_PAIR(n);            \
    psq_lx  f##n, r0, r7, 0, 0;                  \
    lfd     f##n, FPR(n)(context)

/* Leaves the throwing code for good: brings back the saved registers r13-r31 and f14-f31 of the
   function with the catch block and jumps to that block.
   Only r8, r2 and r7 are free while everything else is being replaced. */
asm void ExPPC_LongJump(register void *context, register void *toc, register void *target) {
    nofralloc
    mr      r8, target
    mr      r2, toc
    lwz     r0, CTX_CR(context)
    mtcrf   255, r0
    lmw     r13, GPR(13)(context)
    LOAD_FPR(14)
    LOAD_FPR(15)
    LOAD_FPR(16)
    LOAD_FPR(17)
    LOAD_FPR(18)
    LOAD_FPR(19)
    LOAD_FPR(20)
    LOAD_FPR(21)
    LOAD_FPR(22)
    LOAD_FPR(23)
    LOAD_FPR(24)
    LOAD_FPR(25)
    LOAD_FPR(26)
    LOAD_FPR(27)
    LOAD_FPR(28)
    LOAD_FPR(29)
    LOAD_FPR(30)
    LOAD_FPR(31)
    mtlr    r8
    /* the catch block runs on the stack of the throw, but its frame links to the catcher's caller */
    lwz     r1, CTX_THROW_SP(context)
    lwz     r3, CTX_SP(context)
    lwz     r3, 0(r3)
    stw     r3, 0(r1)
    blr
}
