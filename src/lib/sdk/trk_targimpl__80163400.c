/* lib/sdk/trk_targimpl__80163400.c: __TRK_get_MSR. Belongs to lib/sdk/trk_targimpl.c, kept apart because its declarations differ from its neighbours'. */
/* 80163400 size 0x8 proven: mfmsr */
#include "wb/sdk.h"

/* assembly in the original source: libs/petari/src/MetroTRK/debugger/embedded/MetroTRK/Processor/ppc/Generic/targimpl.c */
/* wb-flags: -inline deferred,auto -str readonly -sdata 0 -sdata2 0 -Cpp_exceptions off */

/* Returns the machine state register. */
asm u32 __TRK_get_MSR() {
    nofralloc
    mfmsr r3
    blr
}
