/* lib/libs/nw4r_snd_snd_channel_part2.c  0x801FD61C-0x801FD778. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

M2C_UNK Reset__Q44nw4r3snd6detail12EnvGeneratorFf(void *, f32);
M2C_UNK Reset__Q44nw4r3snd6detail3LfoFv(void *);
void nw4r_snd_Channel_NoteOff(void *arg0);
void nw4r_snd_Channel_Release(void *arg0);
void nw4r_snd_Channel_Start(void *arg0, s32 arg1, s32 arg2, s32 arg3);
M2C_UNK nw4r_snd_Voice_SetPriority(s32, M2C_UNK);
M2C_UNK nw4r_snd_Voice_Setup(s32, s32, s32);
M2C_UNK nw4r_snd_Voice_Start(s32);

/* 801FD61C size 0x80 likely: object order, envelope/LFO/voice use */
void nw4r_snd_Channel_Start(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    M2C_FIELD(arg0, s32 *, 0xCC) = arg2;
    Reset__Q44nw4r3snd6detail3LfoFv(arg0 + 0x1C);
    Reset__Q44nw4r3snd6detail12EnvGeneratorFf(arg0, -90.4f);
    M2C_FIELD(arg0, s32 *, 0xA4) = 0;
    nw4r_snd_Voice_Setup(M2C_FIELD(arg0, s32 *, 0xEC), arg1, arg3);
    nw4r_snd_Voice_Start(M2C_FIELD(arg0, s32 *, 0xEC));
    M2C_FIELD(arg0, s8 *, 0x36) = 1;
}

/* 801FD69C size 0x68 likely: object order, envelope/LFO/voice use */
void nw4r_snd_Channel_Release(void *arg0) {
    s32 temp_r4;

    if ((s32) M2C_FIELD(arg0, s32 *, 0) != 4) {
        temp_r4 = M2C_FIELD(arg0, s32 *, 0xEC);
        if ((temp_r4 != 0) && ((s32) M2C_FIELD(arg0, u8 *, 0x39) == 0)) {
            nw4r_snd_Voice_SetPriority(temp_r4, 1);
        }
        M2C_FIELD(arg0, s32 *, 0) = 4;
    }
    M2C_FIELD(arg0, s8 *, 0x35) = 0;
}

/* 801FD704 size 0x74 likely: object order, envelope/LFO/voice use */
void nw4r_snd_Channel_NoteOff(void *arg0) {
    s32 temp_r4;

    if ((s32) M2C_FIELD(arg0, u8 *, 0x3A) == 0) {
        if ((s32) M2C_FIELD(arg0, s32 *, 0) != 4) {
            temp_r4 = M2C_FIELD(arg0, s32 *, 0xEC);
            if ((temp_r4 != 0) && ((s32) M2C_FIELD(arg0, u8 *, 0x39) == 0)) {
                nw4r_snd_Voice_SetPriority(temp_r4, 1);
            }
            M2C_FIELD(arg0, s32 *, 0) = 4;
        }
        M2C_FIELD(arg0, s8 *, 0x35) = 0;
    }
}
