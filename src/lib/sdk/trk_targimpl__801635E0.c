/* lib/sdk/trk_targimpl__801635E0.c: TRKExceptionHandler. Belongs to lib/sdk/trk_targimpl.c, kept apart because its declarations differ from its neighbours'. */
/* 801635E0 size 0x9C proven: decomp-toolkit library signature match */
#include "wb/sdk.h"

/* assembly in the original source: libs/petari/src/MetroTRK/debugger/embedded/MetroTRK/Processor/ppc/Generic/targimpl.c */
/* wb-flags: -inline deferred,auto -str readonly -sdata 0 -sdata2 0 -Cpp_exceptions off */

typedef struct TRKExceptionStatus {
    u32 PC;                     /* 0x0 */
    u32 PCInstruction;          /* 0x4 */
    u16 exceptionID;            /* 0x8 */
    u16 pad;                    /* 0xA */
    u8 inTRK;                   /* 0xC */
    u8 exceptionDetected;       /* 0xD */
} TRKExceptionStatus;
extern TRKExceptionStatus gTRKExceptionStatus;

/* Handles an exception that happens inside the debugger itself, for example while it reads bad memory. The
 * exception is noted, and the debugger goes on, for most kinds behind the bad instruction. */
asm void TRKExceptionHandler(u16) {
    nofralloc
    lis r2, gTRKExceptionStatus@h
    ori r2, r2, gTRKExceptionStatus@l
    sth r3, TRKExceptionStatus.exceptionID(r2)
    mfsrr0 r3
    stw r3, TRKExceptionStatus.PC(r2)
    lhz r3, TRKExceptionStatus.exceptionID(r2)
    /* these kinds would happen again: skip the instruction */
    cmpwi r3, 0x200
    beq skipInstruction
    cmpwi r3, 0x300
    beq skipInstruction
    cmpwi r3, 0x400
    beq skipInstruction
    cmpwi r3, 0x600
    beq skipInstruction
    cmpwi r3, 0x700
    beq skipInstruction
    cmpwi r3, 0x800
    beq skipInstruction
    cmpwi r3, 0x1000
    beq skipInstruction
    cmpwi r3, 0x1100
    beq skipInstruction
    cmpwi r3, 0x1200
    beq skipInstruction
    cmpwi r3, 0x1300
    beq skipInstruction
    b finish
skipInstruction:
    mfsrr0 r3
    /* one instruction is 4 bytes */
    addi r3, r3, 0x4
    mtsrr0 r3
finish:
    lis r2, gTRKExceptionStatus@h
    ori r2, r2, gTRKExceptionStatus@l
    li r3, 0x1
    /* the debugger looks at this flag after a dangerous access */
    stb r3, TRKExceptionStatus.exceptionDetected(r2)
    mfsprg r3, 3
    mtcrf 0xff, r3
    mfsprg r2, 1
    mfsprg r3, 2
    rfi
}
