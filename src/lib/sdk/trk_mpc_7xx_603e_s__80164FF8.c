/* lib/sdk/trk_mpc_7xx_603e_s__80164FF8.c: TRKRestoreExtended1Block. Belongs to lib/sdk/trk_mpc_7xx_603e_s.c, kept apart because its declarations differ from its neighbours'. */
/* 80164FF8 size 0x1B8 proven: decomp-toolkit library signature match */
#include "wb/sdk.h"

/* assembly in the original source: libs/petari/src/MetroTRK/debugger/embedded/MetroTRK/Processor/ppc/Generic/mpc_7xx_603e.c */
/* wb-flags: -inline deferred,auto -str readonly -sdata 0 -sdata2 0 -Cpp_exceptions off */

extern u8 gTRKCPUState[0x430];         /* saved registers of the debugged program */
extern u8 gTRKRestoreFlags[9];         /* 0: time base, 1: decrementer */

/* Loads the special registers of the processor back from the state saved by TRKSaveExtended1Block. */
asm void TRKRestoreExtended1Block() {
    nofralloc
    lis r2, gTRKCPUState@h
    ori r2, r2, gTRKCPUState@l
    lis r5, gTRKRestoreFlags@h
    ori r5, r5, gTRKRestoreFlags@l
    /* the first flag tells whether the time base must be written; the second one (decrementer) is only tested in
       the part that is never reached. Both are cleared here. */
    lbz r3, 0(r5)
    lbz r6, 1(r5)
    li r0, 0
    stb r0, 0(r5)
    stb r0, 1(r5)
    cmpwi r3, 0
    beq restoreGraphics
    lwz r24, 0x1e8(r2)
    lwz r25, 0x1ec(r2)
    /* time base */
    mttbl r24
    mttbu r25
restoreGraphics:
    lmw r20, 0x2fc(r2)
    /* graphics quantisation registers, HID2 and DMA; the write gather address is left out */
    mtspr 0x390, r20
    mtspr 0x391, r21
    mtspr 0x392, r22
    mtspr 0x393, r23
    mtspr 0x394, r24
    mtspr 0x395, r25
    mtspr 0x396, r26
    mtspr 0x397, r27
    mtspr 0x398, r28
    mtspr 0x39a, r30
    mtspr 0x39b, r31
    b restoreMonitor
    /* never reached: registers of another processor type */
    lmw r26, 0x2e0(r2)
    mtspr 0x3b0, r26
    mtspr 0x3b7, r27
    mtspr 0x3f6, r29
    mtspr 0x3f7, r30
    mtspr 0x3ff, r31
restoreMonitor:
    lmw r19, 0x284(r2)
    /* DABR, performance counters, temperature and cache registers */
    mtspr 0x3f5, r19
    mtspr 0x3b9, r20
    mtspr 0x3ba, r21
    mtspr 0x3bd, r22
    mtspr 0x3be, r23
    mtspr 0x3bb, r24
    mtspr 0x3b8, r25
    mtspr 0x3bc, r26
    mtspr 0x3fc, r27
    mtspr 0x3fd, r28
    mtspr 0x3fe, r29
    mtspr 0x3FB, r30
    mtspr 0x3f9, r31
    b restoreSegments
    /* never reached */
    cmpwi r6, 0
    beq restoreExtra
    lwz r26, 0x278(r2)
    mtspr 0x16, r26
restoreExtra:
    lmw r25, 0x240(r2)
    mtspr 0x3d0, r25
    mtspr 0x3d1, r26
    mtspr 0x3d2, r27
    mtspr 0x3d3, r28
    mtspr 0x3D4, r29
    mtspr 0x3D5, r30
    mtspr 0x3d6, r31
restoreSegments:
    lmw r16, 0x1a8(r2)
    /* 16 segment registers */
    mtsr 0, r16
    mtsr 1, r17
    mtsr 2, r18
    mtsr 3, r19
    mtsr 4, r20
    mtsr 5, r21
    mtsr 6, r22
    mtsr 7, r23
    mtsr 8, r24
    mtsr 9, r25
    mtsr 0xa, r26
    mtsr 0xb, r27
    mtsr 0xc, r28
    mtsr 0xd, r29
    mtsr 0xe, r30
    mtsr 0xf, r31
    lmw r12, 0x1f0(r2)
    /* HID0, HID1 and more */
    mtspr 0x3f0, r12
    mtspr 0x3f1, r13
    mtspr 0x1b, r14
    mtspr 0x11f, r15
    /* address translation of code and data */
    mtibatu 0, r16
    mtibatl 0, r17
    mtibatu 1, r18
    mtibatl 1, r19
    mtibatu 2, r20
    mtibatl 2, r21
    mtibatu 3, r22
    mtibatl 3, r23
    mtdbatu 0, r24
    mtdbatl 0, r25
    mtdbatu 1, r26
    mtdbatl 1, r27
    mtdbatu 2, r28
    mtdbatl 2, r29
    mtdbatu 3, r30
    mtdbatl 3, r31
    lmw r22, 0x25c(r2)
    /* SDR1, DAR, DSISR, SPRG0 to 3, IABR and EAR */
    mtspr 0x19, r22
    mtdar r23
    mtdsisr r24
    mtspr 0x110, r25
    mtspr 0x111, r26
    mtspr 0x112, r27
    mtspr 0x113, r28
    mtspr 0x3f2, r30
    mtspr 0x11a, r31
    blr
}
