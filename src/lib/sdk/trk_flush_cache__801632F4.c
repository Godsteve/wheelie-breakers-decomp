/* lib/sdk/trk_flush_cache__801632F4.c: TRK_flush_cache. Belongs to lib/sdk/trk_flush_cache.c, kept apart because its declarations differ from its neighbours'. */
/* 801632F4 size 0x38 proven: dcbst, dcbf, icbi loop */
#include "wb/sdk.h"

/* assembly in the original source: libs/petari/src/MetroTRK/debugger/embedded/MetroTRK/Processor/ppc/Generic/flush_cache.c */
/* wb-flags: -inline deferred,auto -str readonly -sdata 0 -sdata2 0 -Cpp_exceptions off */

/* Writes a piece of memory (start r3, size r4) from the data cache back to memory and removes it from the
 * instruction cache, so that changed program code is really used. */
asm void TRK_flush_cache(u32, int) {
    nofralloc

    /* round the start down */
    lis r5, 0xFFFF
    ori r5, r5, 0xFFF1
    and r5, r5, r3
    subf r3, r5, r3
    add r4, r4, r3

loop:
    /* steps of 8 bytes, although a cache line has 32 */
    dcbst 0, r5
    dcbf 0, r5
    sync
    icbi 0, r5
    addic r5, r5, 8
    addic. r4, r4, -8
    bge loop

    isync
    blr
}
