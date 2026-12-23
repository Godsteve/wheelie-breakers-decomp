/* lib/sdk/trk_mpc_7xx_603e_s__80164E40.c: TRKSaveExtended1Block. Belongs to lib/sdk/trk_mpc_7xx_603e_s.c, kept apart because its declarations differ from its neighbours'. */
/* 80164E40 size 0x1B8 proven: decomp-toolkit library signature match */
#include "wb/sdk.h"

/* assembly in the original source: libs/petari/src/MetroTRK/debugger/embedded/MetroTRK/Processor/ppc/Generic/mpc_7xx_603e.c */
/* wb-flags: -inline deferred,auto -str readonly -sdata 0 -sdata2 0 -Cpp_exceptions off */

extern u8 gTRKCPUState[0x430];         /* saved registers of the debugged program */

/* Saves the special registers of the processor for the debugger. The normal registers are saved elsewhere. r2
 * points to the saved state. */
asm void TRKSaveExtended1Block() {
    nofralloc
    lis r2, gTRKCPUState@h
    ori r2, r2, gTRKCPUState@l
    /* 16 segment registers */
    mfsr r16, 0
    mfsr r17, 1
    mfsr r18, 2
    mfsr r19, 3
    mfsr r20, 4
    mfsr r21, 5
    mfsr r22, 6
    mfsr r23, 7
    mfsr r24, 8
    mfsr r25, 9
    mfsr r26, 0xa
    mfsr r27, 0xb
    mfsr r28, 0xc
    mfsr r29, 0xd
    mfsr r30, 0xe
    mfsr r31, 0xf
    stmw r16, 0x1a8(r2)
    /* time base, HID0, HID1, SRR1 and the processor version */
    mftb r10, 0x10c
    mftbu r11
    mfspr r12, 0x3f0
    mfspr r13, 0x3f1
    mfspr r14, 0x1b
    mfpvr r15
    /* address translation of code and data */
    mfibatu r16, 0
    mfibatl r17, 0
    mfibatu r18, 1
    mfibatl r19, 1
    mfibatu r20, 2
    mfibatl r21, 2
    mfibatu r22, 3
    mfibatl r23, 3
    mfdbatu r24, 0
    mfdbatl r25, 0
    mfdbatu r26, 1
    mfdbatl r27, 1
    mfdbatu r28, 2
    mfdbatl r29, 2
    mfdbatu r30, 3
    mfdbatl r31, 3
    stmw r10, 0x1e8(r2)
    /* SDR1, DAR, DSISR, SPRG0 to 3, IABR and EAR */
    mfspr r22, 0x19
    mfdar r23
    mfdsisr r24
    mfspr r25, 0x110
    mfspr r26, 0x111
    mfspr r27, 0x112
    mfspr r28, 0x113
    li r29, 0
    mfspr r30, 0x3f2
    mfspr r31, 0x11a
    stmw r22, 0x25c(r2)
    /* graphics quantisation registers, HID2, write gather address and DMA */
    mfspr r20, 0x390
    mfspr r21, 0x391
    mfspr r22, 0x392
    mfspr r23, 0x393
    mfspr r24, 0x394
    mfspr r25, 0x395
    mfspr r26, 0x396
    mfspr r27, 0x397
    mfspr r28, 0x398
    mfspr r29, 0x399
    mfspr r30, 0x39a
    mfspr r31, 0x39b
    stmw r20, 0x2fc(r2)
    b saveRest
    /* never reached: registers of another processor type */
    mfspr r16, 0x3a0
    mfspr r17, 0x3a7
    mfspr r18, 0x3a8
    mfspr r19, 0x3a9
    mfspr r20, 0x3aa
    mfspr r21, 0x3ab
    mfspr r22, 0x3ac
    mfspr r23, 0x3ad
    mfspr r24, 0x3ae
    mfspr r25, 0x3af
    mfspr r26, 0x3b0
    mfspr r27, 0x3b7
    mfspr r28, 0x3bf
    mfspr r29, 0x3f6
    mfspr r30, 0x3f7
    mfspr r31, 0x3ff
    stmw r16, 0x2b8(r2)

saveRest:
    /* DABR, performance counters, temperature and cache registers */
    mfspr r19, 0x3f5
    mfspr r20, 0x3b9
    mfspr r21, 0x3ba
    mfspr r22, 0x3bd
    mfspr r23, 0x3be
    mfspr r24, 0x3bb
    mfspr r25, 0x3b8
    mfspr r26, 0x3bc
    mfspr r27, 0x3fc
    mfspr r28, 0x3fd
    mfspr r29, 0x3fe
    mfspr r30, 0x3FB
    mfspr r31, 0x3f9
    stmw r19, 0x284(r2)
    blr
    /* never reached */
    mfspr r25, 0x3d0
    mfspr r26, 0x3d1
    mfspr r27, 0x3d2
    mfspr r28, 0x3d3
    mfspr r29, 0x3D4
    mfspr r30, 0x3D5
    mfspr r31, 0x3d6
    stmw r25, 0x240(r2)
    mfspr r31, 0x16
    stw r31, 0x278(r2)
    blr
}
