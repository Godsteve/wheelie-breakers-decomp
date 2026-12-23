/* lib/sdk/trk_targimpl__8016367C.c: TRKSwapAndGo. Belongs to lib/sdk/trk_targimpl.c, kept apart because its declarations differ from its neighbours'. */
/* 8016367C size 0xC4 proven: decomp-toolkit library signature match */
#include "wb/sdk.h"

/* assembly in the original source: libs/petari/src/MetroTRK/debugger/embedded/MetroTRK/Processor/ppc/Generic/targimpl.c */
/* wb-flags: -inline deferred,auto -str readonly -sdata 0 -sdata2 0 -Cpp_exceptions off */

/* registers of the debugged program */
typedef struct Default_PPC {
    u32 GPR[32];                /* 0x00 */
    u32 PC;                     /* 0x80 */
    u32 LR;                     /* 0x84 */
    u32 CR;                     /* 0x88 */
    u32 CTR;                    /* 0x8C */
    u32 XER;                    /* 0x90 */
} Default_PPC;

typedef struct ProcessorState_PPC {
    Default_PPC Default;                /* 0x000 */
    u8 floatAndExtended[0x2F8 - 0x94];  /* 0x094 floating point and special registers */
    u32 exceptionID;                    /* 0x2F8 */
    u8 graphicsAndPaired[0x42C - 0x2FC];/* 0x2FC */
    u32 transport_handler_saved_ra;     /* 0x42C */
} ProcessorState_PPC;                   /* size 0x430 */
extern ProcessorState_PPC gTRKCPUState;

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

typedef struct TRKExceptionStatus {
    u32 PC;                     /* 0x0 */
    u32 PCInstruction;          /* 0x4 */
    u16 exceptionID;            /* 0x8 */
    u16 pad;                    /* 0xA */
    u8 inTRK;                   /* 0xC */
    u8 exceptionDetected;       /* 0xD */
} TRKExceptionStatus;
extern TRKExceptionStatus gTRKExceptionStatus;

void TRKInterruptHandlerEnableInterrupts(void);
void TRKRestoreExtended1Block(void);

/* Leaves the debugger and lets the program go on: saves the registers of the debugger and loads those of the
 * program. If the PC has sent something in the meantime, the debugger goes on instead. */
asm void TRKSwapAndGo() {
    nofralloc
    lis r3, gTRKState@h
    ori r3, r3, gTRKState@l
    stmw r0, TRKState_PPC.GPR[0](r3)
    mfmsr r0
    stw r0, TRKState_PPC.MSR(r3)
    mflr r0
    stw r0, TRKState_PPC.LR(r3)
    mfctr r0
    stw r0, TRKState_PPC.CTR(r3)
    mfxer r0
    stw r0, TRKState_PPC.XER(r3)
    mfdsisr r0
    stw r0, TRKState_PPC.DSISR(r3)
    mfdar r0
    stw r0, TRKState_PPC.DAR(r3)
    /* mask 0x7FFD: no interrupts, not recoverable; it clears the upper half of MSR too */
    li r1, -0x7ffe
    nor r1, r1, r1
    mfmsr r3
    and r3, r3, r1
    mtmsr r3
    lis r2, gTRKState@h
    ori r2, r2, gTRKState@l
    /* is something from the PC waiting? */
    lwz r2, TRKState_PPC.inputPendingPtr(r2)
    lbz r2, 0(r2)
    cmpwi r2, 0
    beq resumeProgram
    lis r2, gTRKState@h
    ori r2, r2, gTRKState@l
    li r3, 1
    stb r3, TRKState_PPC.inputActivated(r2)
    b TRKInterruptHandlerEnableInterrupts
resumeProgram:
    lis r2, gTRKExceptionStatus@h
    ori r2, r2, gTRKExceptionStatus@l
    li r3, 0
    stb r3, 0xc(r2)
    /* no: load the special registers, then the normal ones */
    bl TRKRestoreExtended1Block
    lis r2, gTRKCPUState@h
    ori r2, r2, gTRKCPUState@l
    lmw r27, ProcessorState_PPC.Default.PC(r2)
    mtsrr0 r27
    mtlr r28
    mtcrf 0xff, r29
    mtctr r30
    mtxer r31
    lmw r3, ProcessorState_PPC.Default.GPR[3](r2)
    lwz r0, ProcessorState_PPC.Default.GPR[0](r2)
    lwz r1, ProcessorState_PPC.Default.GPR[1](r2)
    lwz r2, ProcessorState_PPC.Default.GPR[2](r2)
    /* jump to the stopped place of the program */
    rfi
}
