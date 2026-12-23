/* lib/sdk/trk_targimpl__80163794.c: ReadFPSCR. Belongs to lib/sdk/trk_targimpl.c, kept apart because its declarations differ from its neighbours'. */
/* 80163794 size 0x24 proven: mffs */
#include "wb/sdk.h"

/* assembly in the original source: libs/petari/src/MetroTRK/debugger/embedded/MetroTRK/Processor/ppc/Generic/targimpl.c */
/* wb-flags: -inline deferred,auto -str readonly -sdata 0 -sdata2 0 -Cpp_exceptions off */

/* Stores the status register of the floating point unit at the address in r3. f31 is used for this and put
 * back. */
asm void ReadFPSCR(register f64*) {
    nofralloc
    stwu	r1, -0x40(r1)
    stfd	f31, 0x10(r1)
    psq_st	f31, 0x20(r1),0,0
    mffs	f31
    stfd	f31, 0x0(r3)
    psq_l	f31, 0x20(r1),0,0
    lfd		f31, 0x10(r1)
    addi	r1, r1, 0x40
    blr
}
