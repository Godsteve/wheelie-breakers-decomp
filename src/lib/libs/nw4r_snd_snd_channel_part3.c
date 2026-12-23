/* lib/libs/nw4r_snd_snd_channel_part3.c  0x801FD8A4-0x801FD8DC. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void nw4r_snd_Channel_SetSweepParam(void *arg0, s32 arg1, s8 arg2, f32 farg0);
void nw4r_snd_Channel_UpdateSweep(void *arg0, s32 arg1);

/* 801FD8A4 size 0x20 likely: object order, envelope/LFO/voice use */
void nw4r_snd_Channel_UpdateSweep(void *arg0, s32 arg1) {
    s32 temp_r0;
    s32 temp_r5;

    temp_r5 = M2C_FIELD(arg0, s32 *, 0xA8);
    temp_r0 = M2C_FIELD(arg0, s32 *, 0xA4) + arg1;
    M2C_FIELD(arg0, s32 *, 0xA4) = temp_r0;
    if (temp_r0 > temp_r5) {
        M2C_FIELD(arg0, s32 *, 0xA4) = temp_r5;
    }
}

/* 801FD8C4 size 0x18 likely: object order, envelope/LFO/voice use */
void nw4r_snd_Channel_SetSweepParam(void *arg0, s32 arg1, s8 arg2, f32 farg0) {
    M2C_FIELD(arg0, f32 *, 0xA0) = farg0;
    M2C_FIELD(arg0, s32 *, 0xA8) = arg1;
    M2C_FIELD(arg0, s8 *, 0x38) = arg2;
    M2C_FIELD(arg0, s32 *, 0xA4) = 0;
}
