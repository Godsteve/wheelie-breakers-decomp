/* lib/sdk/trk_dolphin_trk__80165328.c: InitMetroTRK. Belongs to lib/sdk/trk_dolphin_trk.c, kept apart because its declarations differ from its neighbours'. */
/* 80165328 size 0x94 proven: decomp-toolkit library signature match */
#include "wb/sdk.h"

/* assembly in the original source: libs/petari/src/MetroTRK/debugger/embedded/MetroTRK/Os/dolphin/dolphin_trk.c */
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

extern u8 _db_stack_addr[];

void TRKSaveExtended1Block(void);
int InitMetroTRKCommTable(int hwId);
void TRK_main(void);

/* Starts the debugger on the console: saves the state of the program, sets up the link to the PC and jumps to
 * the main part of the debugger. r5 is the number of the link hardware. */
asm void InitMetroTRK() {
    nofralloc
    addi r1, r1, -4
    /* keep r3, which is needed as an address */
    stw r3, 0(r1)
    lis r3, gTRKCPUState@h
    ori r3, r3, gTRKCPUState@l
    stmw r0, ProcessorState_PPC.Default.GPR(r3) //Save the gprs
    lwz r4, 0(r1)
    addi r1, r1, 4
    stw r1, ProcessorState_PPC.Default.GPR[1](r3)
    stw r4, ProcessorState_PPC.Default.GPR[3](r3)
    mflr r4
    stw r4, ProcessorState_PPC.Default.LR(r3)
    stw r4, ProcessorState_PPC.Default.PC(r3)
    mfcr r4
    stw r4, ProcessorState_PPC.Default.CR(r3)
    mfmsr r4
    ori r3, r4, (1 << (31 - 16))
    xori r3, r3, (1 << (31 - 16))
    mtmsr r3
    mtsrr1 r4 //Copy msr to srr1
    //Save misc registers to gTRKCPUState
    bl TRKSaveExtended1Block
    lis r3, gTRKCPUState@h
    ori r3, r3, gTRKCPUState@l
    lmw r0, ProcessorState_PPC.Default.GPR(r3) //Restore the gprs
    //Reset IABR and DABR
    li r0, 0
    mtspr  0x3f2, r0
    mtspr  0x3f5, r0
    //Restore stack pointer
    lis r1, _db_stack_addr@h
    ori r1, r1, _db_stack_addr@l
    mr r3, r5
    bl InitMetroTRKCommTable //Initialize comm table
    /*
    If InitMetroTRKCommTable returned 1 (failure), an invalid hardware
    id or the id for GDEV was somehow passed. Since only BBA or NDEV
    are supported, we return early. Otherwise, we proceed with
    starting up TRK.
    */
    cmpwi r3, 1
    bne initCommTableSuccess
    /*
    BUG: The code probably orginally reloaded gTRKCPUState here, but
    as is it will read the returned value of InitMetroTRKCommTable
    as a TRKCPUState struct pointer, causing the CPU to return to
    a garbage code address.
    */
    lwz r4, ProcessorState_PPC.Default.LR(r3)
    mtlr r4
    lmw r0, ProcessorState_PPC.Default.GPR(r3) //Restore the gprs
    blr
initCommTableSuccess:
    b TRK_main //Jump to TRK_main
    // the source has an unreachable blr here; it lies behind the size (0x94) that symbols.txt gives this function
}
