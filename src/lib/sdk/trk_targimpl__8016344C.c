/* lib/sdk/trk_targimpl__8016344C.c: TRKInterruptHandler. Belongs to lib/sdk/trk_targimpl.c, kept apart because its declarations differ from its neighbours'. */
/* 8016344C size 0x194 proven: decomp-toolkit library signature match */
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

extern Default_PPC gTRKSaveState;
extern u16 TRK_saved_exceptionID;

void TRKUARTInterruptHandler(void);
void TRKExceptionHandler(u16 exceptionID);
void TRKSaveExtended1Block(void);
void TRKPostInterruptEvent(void);

/* Entry of the debugger for every interrupt and exception; r3 is its number. A transfer from the PC is handled
 * and the program goes on; anything else saves all registers of the program and starts the debugger. */
asm void TRKInterruptHandler() {
    nofralloc
    /* put back what the short code at the exception address has used */
    mtsrr0 r2
    mtsrr1 r4
    mfsprg r4, 3
    mfcr r2
    mtsprg 3, r2
    lis r2, gTRKState@h
    ori r2, r2, gTRKState@l
    lwz r2, TRKState_PPC.MSR(r2)
    /* set and then flip two bits, which clears them: no interrupts, not recoverable */
    ori r2, r2, 0x8002
    xori r2, r2, 0x8002
    sync
    mtmsr r2
    sync
    lis r2, TRK_saved_exceptionID@h
    ori r2, r2, TRK_saved_exceptionID@l
    sth r3, 0(r2)
    /* 0x500 is an interrupt from outside: let the serial driver look at it */
    cmpwi r3, 0x500
    bne enterDebugger
    lis r2, gTRKCPUState@h
    ori r2, r2, gTRKCPUState@l
    mflr r3
    stw r3, ProcessorState_PPC.transport_handler_saved_ra(r2)
    bl TRKUARTInterruptHandler
    lis r2, gTRKCPUState@h
    ori r2, r2, gTRKCPUState@l
    lwz r3, ProcessorState_PPC.transport_handler_saved_ra(r2)
    mtlr r3
    lis r2, gTRKState@h
    ori r2, r2, gTRKState@l
    /* did the PC send something, and is the debugger not running already? */
    lwz r2, TRKState_PPC.inputPendingPtr(r2)
    lbz r2, 0(r2)
    cmpwi r2, 0
    beq resumeProgram
    lis r2, gTRKExceptionStatus@h
    ori r2, r2, gTRKExceptionStatus@l
    lbz r2, TRKExceptionStatus.inTRK(r2)
    cmpwi r2, 1
    beq resumeProgram
    lis r2, gTRKState@h
    ori r2, r2, gTRKState@l
    li r3, 1
    stb r3, TRKState_PPC.inputActivated(r2)
    b enterDebugger
resumeProgram:
    lis r2, gTRKSaveState@h
    ori r2, r2, gTRKSaveState@l
    /* no: go on with the program */
    lwz r3, Default_PPC.CR(r2)
    mtcrf 0xff, r3
    lwz r3, Default_PPC.GPR[3](r2)
    lwz r2, Default_PPC.GPR[2](r2)
    rfi
enterDebugger:
    lis r2, TRK_saved_exceptionID@h
    ori r2, r2, TRK_saved_exceptionID@l
    /* an exception inside the debugger itself goes to TRKExceptionHandler */
    lhz r3, 0(r2)
    lis r2, gTRKExceptionStatus@h
    ori r2, r2, gTRKExceptionStatus@l
    lbz r2, TRKExceptionStatus.inTRK(r2)
    cmpwi r2, 0
    bne TRKExceptionHandler
    lis r2, gTRKCPUState@h
    ori r2, r2, gTRKCPUState@l
    /* save all registers of the program */
    stw r0, ProcessorState_PPC.Default.GPR[0](r2)
    stw r1, ProcessorState_PPC.Default.GPR[1](r2)
    mfsprg r0, 1
    stw r0, ProcessorState_PPC.Default.GPR[2](r2)
    sth r3, ProcessorState_PPC.exceptionID(r2)
    sth r3, (ProcessorState_PPC.exceptionID + 2)(r2)
    mfsprg r0, 2
    stw r0, ProcessorState_PPC.Default.GPR[3](r2)
    stmw r4, ProcessorState_PPC.Default.GPR[4](r2)
    mfsrr0 r27
    mflr r28
    mfsprg r29, 3
    mfctr r30
    mfxer r31
    stmw r27, ProcessorState_PPC.Default.PC(r2)
    bl TRKSaveExtended1Block
    lis r2, gTRKExceptionStatus@h
    ori r2, r2, gTRKExceptionStatus@l
    li r3, 1
    /* from here on the debugger is running; load its own registers */
    stb r3, TRKExceptionStatus.inTRK(r2)
    lis r2, gTRKState@h
    ori r2, r2, gTRKState@l
    lwz r0, TRKState_PPC.MSR(r2)
    sync
    mtmsr r0
    sync
    lwz r0, TRKState_PPC.LR(r2)
    mtlr r0
    lwz r0, TRKState_PPC.CTR(r2)
    mtctr r0
    lwz r0, TRKState_PPC.XER(r2)
    mtxer r0
    lwz r0, TRKState_PPC.DSISR(r2)
    mtdsisr r0
    lwz r0, TRKState_PPC.DAR(r2)
    mtdar r0
    lmw r3, TRKState_PPC.GPR[3](r2)
    lwz r0, TRKState_PPC.GPR[0](r2)
    lwz r1, TRKState_PPC.GPR[1](r2)
    lwz r2, TRKState_PPC.GPR[2](r2)
    b TRKPostInterruptEvent
}
