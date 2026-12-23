/* lib/libs/nw4r_snd_snd_wsdplayer_part2.c  0x80215EB0-0x80215F24. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

s32 GetInstance__Q44nw4r3snd6detail11SoundThreadFv();
M2C_UNK OSLockMutex(s32);
M2C_UNK OSUnlockMutex(s32);
M2C_UNK nw4r_snd_Channel_FreeChannel(s32);
void nw4r_snd_WsdPlayer_ChannelCallbackFunc(s32 arg0, s32 arg1, void *arg2);
void nw4r_snd_WsdPlayer_OnUpdateFrameSoundThread(void);
M2C_UNK nw4r_snd_WsdPlayer_Update();

/* 80215EB0 size 0x70 likely: vtable 802A3518, object order */
void nw4r_snd_WsdPlayer_ChannelCallbackFunc(s32 arg0, s32 arg1, void *arg2) {
    OSLockMutex(GetInstance__Q44nw4r3snd6detail11SoundThreadFv() + 0x354);
    if (arg1 == 2) {
        nw4r_snd_Channel_FreeChannel(arg0);
    }
    M2C_FIELD(arg2, s32 *, 0x130) = 0;
    OSUnlockMutex(GetInstance__Q44nw4r3snd6detail11SoundThreadFv() + 0x354);
}

/* 80215F20 size 0x4 likely: vtable 802A3518, object order */
void nw4r_snd_WsdPlayer_OnUpdateFrameSoundThread(void) {
    nw4r_snd_WsdPlayer_Update();
}
