/* lib/libs/nw4r_snd_snd_voicemanager.c  0x80213AA0-0x80213AA8. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

s32 nw4r_snd_VoiceManager_GetRequiredMemSize(s32 arg0, s32 arg1);

/* 80213AA0 size 0x8 likely: guarded static 803936AC, Voice size 0x11C */
s32 nw4r_snd_VoiceManager_GetRequiredMemSize(s32 arg0, s32 arg1) {
    return arg1 * 0x11C;
}
