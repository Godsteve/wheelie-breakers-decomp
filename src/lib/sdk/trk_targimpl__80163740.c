/* lib/sdk/trk_targimpl__80163740.c: TRKInterruptHandlerEnableInterrupts. Belongs to lib/sdk/trk_targimpl.c, kept apart because its declarations differ from its neighbours'. */
/* 80163740 size 0x54 proven: decomp-toolkit library signature match */
#include "wb/sdk.h"

/* assembly in the original source: libs/petari/src/MetroTRK/debugger/embedded/MetroTRK/Processor/ppc/Generic/targimpl.c */
/* wb-flags: -inline deferred,auto -str readonly -sdata 0 -sdata2 0 -Cpp_exceptions off */

/* registers of the debugger itself */
typedef struct TRKState_PPC {
    u32 GPR[32];                /* 0x00 */
    u32 LR;                     /* 0x80 */
    u32 CTR;                    /* 0x84 */
    u32 XER;                    /* 0x88 */
    u32 MSR;                    /* 0x8C */
    u32 DAR;                    /* 0x90 */
    u32 DSISR;                  /* 0x94 */
    s32 isStopped;              /* 0x98 */
    s32 inputActivated;         /* 0x9C */
    u8 *inputPendingPtr;        /* 0xA0 */
} TRKState_PPC;                 /* size 0xA4 */
extern TRKState_PPC gTRKState;

void TRKPostInterruptEvent(void);

/* Goes back into the debugger: loads all of its saved registers and continues at TRKPostInterruptEvent. */
asm void TRKInterruptHandlerEnableInterrupts(void) {
    nofralloc
    lis       r2, gTRKState@h
    ori       r2, r2, gTRKState@l
    lwz       r0, TRKState_PPC.MSR(r2)
    sync
    mtmsr     r0
    sync
    lwz       r0, TRKState_PPC.LR(r2)
    mtlr      r0
    lwz       r0, TRKState_PPC.CTR(r2)
    mtctr     r0
    lwz       r0, TRKState_PPC.XER(r2)
    mtxer     r0
    lwz       r0, TRKState_PPC.DSISR(r2)
    mtdsisr   r0
    lwz       r0, TRKState_PPC.DAR(r2)
    mtdar     r0
    lmw       r3, TRKState_PPC.GPR[3](r2)
    lwz       r0, TRKState_PPC.GPR[0](r2)
    lwz       r1, TRKState_PPC.GPR[1](r2)
    lwz       r2, TRKState_PPC.GPR[2](r2)
    b         TRKPostInterruptEvent
}
