/* lib/libs/nw4r_snd_snd_seqplayer_2.c  0x802029B0-0x80202A2C. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

s32 GetInstance__Q44nw4r3snd6detail11SoundThreadFv();
M2C_UNK OSLockMutex(s32);
M2C_UNK OSUnlockMutex(s32);
void nw4r_snd_SeqPlayer_SetSeqData(void *arg0, s32 arg1, s32 arg2);
M2C_UNK nw4r_snd_SeqTrack_Open(s32);
M2C_UNK nw4r_snd_SeqTrack_SetSeqData(s32, s32, s32);

/* 802029B0 size 0x7C likely: vtable 802A31B0, object order */
void nw4r_snd_SeqPlayer_SetSeqData(void *arg0, s32 arg1, s32 arg2) {
    s32 temp_r31;

    OSLockMutex(GetInstance__Q44nw4r3snd6detail11SoundThreadFv() + 0x354);
    temp_r31 = M2C_FIELD(arg0, s32 *, 0x11C);
    if (arg1 != 0) {
        nw4r_snd_SeqTrack_SetSeqData(temp_r31, arg1, arg2);
        nw4r_snd_SeqTrack_Open(temp_r31);
    }
    OSUnlockMutex(GetInstance__Q44nw4r3snd6detail11SoundThreadFv() + 0x354);
}
