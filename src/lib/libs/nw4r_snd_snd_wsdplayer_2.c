/* lib/libs/nw4r_snd_snd_wsdplayer_2.c  0x80215F8C-0x80215F9C. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void nw4r_snd_WsdPlayer_OnShutdownSoundThread(void **arg0);
void nw4r_snd_WsdPlayer_OnShutdownSoundThread_thunk_DC(s32 arg0);
M2C_UNK nw4r_snd_WsdPlayer_OnUpdateFrameSoundThread(s32);
void nw4r_snd_WsdPlayer_OnUpdateFrameSoundThread_thunk_DC(s32 arg0);

/* 80215F8C size 0x8 likely: adjusts this by -0xDC and jumps to 80215F24 */
void nw4r_snd_WsdPlayer_OnShutdownSoundThread_thunk_DC(s32 arg0) {
    nw4r_snd_WsdPlayer_OnShutdownSoundThread(arg0 - 0xDC);
}

/* 80215F94 size 0x8 likely: adjusts this by -0xDC and jumps to 80215F20 */
void nw4r_snd_WsdPlayer_OnUpdateFrameSoundThread_thunk_DC(s32 arg0) {
    nw4r_snd_WsdPlayer_OnUpdateFrameSoundThread(arg0 - 0xDC);
}
