/* lib/libs/nw4r_snd_snd_soundplayer_part3.c  0x8020BCC8-0x8020BD50. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

M2C_UNK Erase__Q44nw4r2ut6detail12LinkListImplFPQ34nw4r2ut12LinkListNode(s32, s32);
s32 GetInstance__Q44nw4r3snd6detail11SoundThreadFv();
M2C_UNK OSLockMutex(s32);
M2C_UNK OSUnlockMutex(s32);
M2C_UNK nw4r_snd_BasicSound_DetachSoundPlayer(s32, s32);
void nw4r_snd_SoundPlayer_detail_RemoveSound(s32 arg0, s32 arg1);

/* 8020BCC8 size 0x88 likely: object order, SoundThread mutex around BasicSound lists */
void nw4r_snd_SoundPlayer_detail_RemoveSound(s32 arg0, s32 arg1) {
    OSLockMutex(GetInstance__Q44nw4r3snd6detail11SoundThreadFv() + 0x354);
    Erase__Q44nw4r2ut6detail12LinkListImplFPQ34nw4r2ut12LinkListNode(arg0 + 0xC, arg1 + 0xF0);
    OSUnlockMutex(GetInstance__Q44nw4r3snd6detail11SoundThreadFv() + 0x354);
    OSLockMutex(GetInstance__Q44nw4r3snd6detail11SoundThreadFv() + 0x354);
    Erase__Q44nw4r2ut6detail12LinkListImplFPQ34nw4r2ut12LinkListNode(arg0, arg1 + 0xE8);
    nw4r_snd_BasicSound_DetachSoundPlayer(arg1, arg0);
    OSUnlockMutex(GetInstance__Q44nw4r3snd6detail11SoundThreadFv() + 0x354);
}
