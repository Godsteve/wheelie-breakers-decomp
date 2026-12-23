/* lib/sdk/trk_dolphin_trk_glue__80165688.c: TRKLoadContext. Belongs to lib/sdk/trk_dolphin_trk_glue.c, kept apart because its declarations differ from its neighbours'. */
/* 80165688 size 0x88 proven: decomp-toolkit library signature match */
#include "wb/sdk.h"

/* assembly in the original source: libs/petari/src/MetroTRK/debugger/embedded/MetroTRK/Os/dolphin/dolphin_trk_glue.c */
/* wb-flags: -inline deferred,auto -str readonly -sdata 0 -sdata2 0 -Cpp_exceptions off */

void TRKInterruptHandler(void);

/* Loads a saved processor context and enters the debugger as if the exception with number r4 had just happened
 * there. */
asm void TRKLoadContext(OSContext* ctx, u32) {
    nofralloc
    lwz r0, OSContext.gpr[0](r3)
    lwz r1, OSContext.gpr[1](r3)
    lwz r2, OSContext.gpr[2](r3)
    lhz r5, OSContext.state(r3)
    /* bit 1 of the state: the context was saved by an exception, so all registers are valid */
    rlwinm. r6, r5, 0, 0x1e, 0x1e
    beq loadSavedOnly
    rlwinm r5, r5, 0, 0x1f, 0x1d
    sth r5, OSContext.state(r3)
    lmw r5, OSContext.gpr[5](r3)
    b loadSpecial
loadSavedOnly:
    /* otherwise only the registers from r13 on were saved */
    lmw r13, OSContext.gpr[13](r3)
loadSpecial:
    mr r31, r3
    mr r3, r4
    lwz r4, OSContext.cr(r31)
    mtcrf 0xff, r4
    lwz r4, OSContext.lr(r31)
    mtlr r4
    lwz r4, OSContext.ctr(r31)
    mtctr r4
    lwz r4, OSContext.xer(r31)
    mtxer r4
    mfmsr r4
    rlwinm r4, r4, 0, 0x11, 0xf //Turn off external exceptions
    rlwinm r4, r4, 0, 0x1f, 0x1d //Turn off recoverable exception flag
    mtmsr r4
    /* hand r2, r3 and r4 over in special registers, as TRKInterruptHandler expects them */
    mtsprg 1, r2
    lwz r4, OSContext.gpr[3](r31)
    mtsprg 2, r4
    lwz r4, OSContext.gpr[4](r31)
    mtsprg 3, r4
    /* place and machine state of the program */
    lwz r2, OSContext.srr0(r31)
    lwz r4, OSContext.srr1(r31)
    lwz r31, OSContext.gpr[31](r31)
    b TRKInterruptHandler
}
