/* lib/sdk/trk_targsupp_s__80164E20.c: TRKAccessFile. Belongs to lib/sdk/trk_targsupp_s.c, kept apart because its declarations differ from its neighbours'. */
/* 80164E20 size 0x8 likely: trap to the debugger, used by both console calls */
#include "wb/sdk.h"

/* assembly in the original source: libs/petari/src/MetroTRK/debugger/embedded/MetroTRK/Processor/ppc/Export/targsupp.s */
/* wb-flags: -inline deferred,auto -str readonly -sdata 0 -sdata2 0 -Cpp_exceptions off */

/* the trap instruction makes the debugger carry out the file operation on the PC */
asm void TRKAccessFile(void) {
    nofralloc
    twi 31, r0, 0
    blr
}
