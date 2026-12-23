/* lib/sdk/revolution_os___ppc_eabi_init__80004304.c: __flush_cache. Belongs to lib/sdk/revolution_os___ppc_eabi_init.c, kept apart because its declarations differ from its neighbours'. */
/* 80004304 size 0x34 exact match: decomp-toolkit library signature match */
#include "wb/sdk.h"

/* assembly in the original source: libs/petari/src/RVL_SDK/os/init/__ppc_eabi_init.cpp */
#pragma section code_type ".init"

/* Writes a memory range back from the data cache and removes it from the instruction cache. Needed after code
 * was copied to memory. */
asm void __flush_cache(void *addr, u32 size) {
    nofralloc

    /* Mask 0xFFFFFFF1 rounds the start address down; the bytes cut off are added to the size. */
    lis     r5, 0xFFFF
    ori     r5, r5, 0xFFF1
    and     r5, r5, r3
    subf    r3, r5, r3
    add     r4, r4, r3

loop:
    /* Write the data back, then drop the old instructions; moves on in steps of 8 bytes. */
    dcbst   0,r5
    sync
    icbi    0,r5
    addic   r5,r5,0x8
    subic.  r4,r4,0x8
    bge     loop
    isync

    blr
}
