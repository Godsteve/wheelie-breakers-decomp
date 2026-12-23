/* lib/libs/nw4r_snd_snd_basicsound.c  0x801FB6B4-0x801FB6CC. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void nw4r_snd_BasicSound_StartPrepared(void *arg0);

/* 801FB6B4 size 0x18 likely: vtable 802A2E60, object order, behaviour */
void nw4r_snd_BasicSound_StartPrepared(void *arg0) {
    if ((s32) M2C_FIELD(arg0, u8 *, 0x79) == 0) {
        M2C_FIELD(arg0, s8 *, 0x78) = 1;
    }
}
