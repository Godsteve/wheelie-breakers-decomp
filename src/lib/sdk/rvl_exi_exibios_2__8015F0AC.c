/* lib/sdk/rvl_exi_exibios_2__8015F0AC.c: UnlockedHandler. Belongs to lib/sdk/rvl_exi_exibios_2.c, kept apart because its declarations differ from its neighbours'. */
/* 8015F0AC size 0x28 proven: decomp-toolkit library signature match */
#include "wb/sdk.h"

/* wb-flags: -O3 -opt noschedule -use_lmw_stmw off -ipa file -inline auto,level=3 */
s32 EXIGetID(s32 chan, u32 dev, u32 *id);

/* Runs when the channel becomes free again: reads the ID of the memory card slot device
   that EXIGetID could not ask while somebody else held the lock. */
void UnlockedHandler(s32 chan, void *context) {
    u32 id;

    EXIGetID(chan, 0, &id);
}
