/* lib/sdk/runtime_gecko_exceptionppc__801506EC.c: __throw. Belongs to lib/sdk/runtime_gecko_exceptionppc.c, kept apart because its declarations differ from its neighbours'. */
/* 801506EC size 0x144 proven: saves registers and calls the throw handler */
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
#define CTX_RETURN     0x290
#define CTX_TYPE       0x294
#define CTX_OBJECT     0x298
#define CTX_DESTRUCTOR 0x29C

#define CONTEXT        0x18                     /* place of the context in this stack frame */
#define FRAME_SIZE     0x2C0

#define SAVE_FPR(n)                              \
    stfd    f##n, CONTEXT + FPR(n)(r1);          \
    addi    r3, r1, CONTEXT + FPR_PAIR(n);       \
    psq_stx f##n, r0, r3, 0, 0

void ExPPC_ThrowHandler(void *context);

/* Every "throw" of the program ends here. It writes down all registers a function has to
   preserve, where the throw happened and what was thrown, and leaves the search for a fitting
   catch block to ExPPC_ThrowHandler, which normally does not come back.
   throwType is the coded name of the type (NULL for a plain "throw;"). */
asm void __throw(char *throwType, void *object, void *destructor) {
    nofralloc
    stwu    r1, -FRAME_SIZE(r1)
    mflr    r0
    stw     r0, FRAME_SIZE + 4(r1)
    stw     r3, 0x08(r1)
    stw     r4, 0x0C(r1)
    stw     r5, 0x10(r1)
    stmw    r13, CONTEXT + GPR(13)(r1)
    SAVE_FPR(14)
    SAVE_FPR(15)
    SAVE_FPR(16)
    SAVE_FPR(17)
    SAVE_FPR(18)
    SAVE_FPR(19)
    SAVE_FPR(20)
    SAVE_FPR(21)
    SAVE_FPR(22)
    SAVE_FPR(23)
    SAVE_FPR(24)
    SAVE_FPR(25)
    SAVE_FPR(26)
    SAVE_FPR(27)
    SAVE_FPR(28)
    SAVE_FPR(29)
    SAVE_FPR(30)
    SAVE_FPR(31)
    mfcr    r3
    stw     r3, CONTEXT + CTX_CR(r1)
    /* the frame above this one belongs to the function that throws */
    lwz     r3, 0(r1)
    lwz     r4, 4(r3)
    stw     r3, CONTEXT + CTX_SP(r1)
    stw     r3, CONTEXT + CTX_THROW_SP(r1)
    stw     r4, CONTEXT + CTX_RETURN(r1)
    lwz     r3, 0x08(r1)
    stw     r3, CONTEXT + CTX_TYPE(r1)
    lwz     r3, 0x0C(r1)
    stw     r3, CONTEXT + CTX_OBJECT(r1)
    lwz     r3, 0x10(r1)
    stw     r3, CONTEXT + CTX_DESTRUCTOR(r1)
    addi    r3, r1, CONTEXT
    bl      ExPPC_ThrowHandler
    nop                                         /* place for a table of contents reload, unused here */
    lwz     r0, FRAME_SIZE + 4(r1)
    mtlr    r0
    addi    r1, r1, FRAME_SIZE
    blr
}
