/* lib/libs/nw4r_snd_snd_soundplayer_part2.c  0x8020B848-0x8020B858. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

f32 nw4r_snd_SoundPlayer_detail_GetRemoteOutVolume(s32 arg0, s32 arg1);

/* 8020B848 size 0x10 likely: +0x3C array */
f32 nw4r_snd_SoundPlayer_detail_GetRemoteOutVolume(s32 arg0, s32 arg1) {
    return M2C_FIELD((arg0 + (arg1 * 4)), f32 *, 0x3C);
}
