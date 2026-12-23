/* lib/sdk/trk_targimpl_vectors_s__800063F4.c: __TRK_reset. Belongs to lib/sdk/trk_targimpl_vectors_s.c, kept apart because its declarations differ from its neighbours'. */
/* 800063F4 size 0x2C proven: calls OSResetSystem; only used by the TRK reset command and vector table */
#include "wb/sdk.h"

/* wb-cc: GC/2.7 */
/* wb-flags: -inline deferred,auto -str readonly -sdata 0 -sdata2 0 -Cpp_exceptions off */
/* source: libs/petari/src/MetroTRK/debugger/embedded/MetroTRK/Os/dolphin/dolphin_trk.c */
void OSResetSystem(int reset, u32 reset_code, int force_menu);

/* Lets the TRK debugger reset the console. */
__declspec(section ".init") void __TRK_reset(void) {
    OSResetSystem(0, 0, 0);
}
