/* lib/libs/nw4r_snd_snd_sound3dmanager_2_part2.c  0x80206A2C-0x80206A40. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void FreeImpl__Q44nw4r3snd6detail8PoolImplFPv(s32 **arg0, s32 *arg1);
void detail_FreeAmbientArg__Q34nw4r3snd14Sound3DManagerFPvPCQ44nw4r3snd6detail10BasicSound(s32 arg0, s32 arg1);

/* 80206A2C size 0x14 likely: vtable 802A32C8, pool of 0x28 byte ambient args */
void detail_FreeAmbientArg__Q34nw4r3snd14Sound3DManagerFPvPCQ44nw4r3snd6detail10BasicSound(s32 arg0, s32 arg1) {
    if (arg1 != 0) {
        FreeImpl__Q44nw4r3snd6detail8PoolImplFPv(arg0 + 8, (s32 *) arg1);
    }
}
