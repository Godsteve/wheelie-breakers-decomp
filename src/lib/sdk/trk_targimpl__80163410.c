/* lib/sdk/trk_targimpl__80163410.c: TRK_ppc_memcpy. Belongs to lib/sdk/trk_targimpl.c, kept apart because its declarations differ from its neighbours'. */
/* 80163410 size 0x3C proven: byte copy with two MSR values */
#include "wb/sdk.h"

/* assembly in the original source: libs/petari/src/MetroTRK/debugger/embedded/MetroTRK/Processor/ppc/Generic/targimpl.c */
/* wb-flags: -inline deferred,auto -str readonly -sdata 0 -sdata2 0 -Cpp_exceptions off */

/* Copies n bytes one by one and uses a different machine state for reading (srcMsr) and for writing (dstMsr).
 * The debugger uses this to reach memory with other address settings than its own. */
asm void TRK_ppc_memcpy(register void* dest, register const void* src, register int n, register u32 dstMsr, register u32 srcMsr) {
    #define msr		r8
    #define byte	r9
    #define count	r10
    nofralloc

    /* keep the present state */
    mfmsr msr
    li count, 0

top_loop:
    cmpw count, n
    beq end_loop

    mtmsr srcMsr
    sync

    lbzx byte, count, src

    mtmsr dstMsr
    sync

    stbx byte, count, dest

    addi count, count, 1

    b top_loop
end_loop:
    /* put the old state back */
    mtmsr msr
    sync

    blr
    #undef count
    #undef byte
    #undef msr
}
