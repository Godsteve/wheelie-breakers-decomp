/* lib/sdk/trk_targimpl__801637B8.c: WriteFPSCR. Belongs to lib/sdk/trk_targimpl.c, kept apart because its declarations differ from its neighbours'. */
/* 801637B8 size 0x24 proven: mtfsf */
#include "wb/sdk.h"

/* assembly in the original source: libs/petari/src/MetroTRK/debugger/embedded/MetroTRK/Processor/ppc/Generic/targimpl.c */
/* wb-flags: -inline deferred,auto -str readonly -sdata 0 -sdata2 0 -Cpp_exceptions off */

/* Loads the status register of the floating point unit from the address in r3. f31 is used for this and put
 * back. */
asm void WriteFPSCR(register f64*) {
    nofralloc
    stwu	r1, -0x40(r1)
    stfd	f31, 0x10(r1)
    psq_st	f31, 0x20(r1), 0, 0
    lfd		f31, 0(r3)
    mtfsf	0xff, f31
    psq_l	f31, 0x20(r1), 0, 0
    lfd		f31, 0x10(r1)
    addi	r1,	r1, 0x40
    blr
}
