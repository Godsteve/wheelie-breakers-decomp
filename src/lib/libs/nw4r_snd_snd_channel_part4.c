/* lib/libs/nw4r_snd_snd_channel_part4.c  0x801FDC24-0x801FDC3C. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void nw4r_snd_Channel_FreeChannel(void *arg0);

/* 801FDC24 size 0x18 likely: object order, envelope/LFO/voice use */
void nw4r_snd_Channel_FreeChannel(void *arg0) {
    if (arg0 != NULL) {
        M2C_FIELD(arg0, s32 *, 0xDC) = 0;
        M2C_FIELD(arg0, s32 *, 0xE0) = 0;
    }
}
