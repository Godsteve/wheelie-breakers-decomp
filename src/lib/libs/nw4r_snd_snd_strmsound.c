/* lib/libs/nw4r_snd_snd_strmsound.c  0x802102AC-0x8021038C. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void nw4r_snd_BasicSound_UpdateMoveValue(void *arg0);
s32 nw4r_snd_StrmPlayer_GetPlayerTrack(s32 arg0, s32 arg1);
s32 nw4r_snd_StrmPlayer_Prepare(void *arg0, s32 arg1, s32 arg2, s32 arg3);
void nw4r_snd_StrmPlayer_Shutdown(void *arg0);
s32 nw4r_snd_StrmSound_Prepare(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void nw4r_snd_StrmSound_UpdateMoveValue(void *sound);

/* 802102AC size 0x60 likely: vtable 802A3460, StrmPlayer at +0x100 */
s32 nw4r_snd_StrmSound_Prepare(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (nw4r_snd_StrmPlayer_Prepare(arg0 + 0x100, arg3, arg1, arg2) == 0) {
        nw4r_snd_StrmPlayer_Shutdown(arg0 + 0x100);
        return 0;
    }
    return 1;
}

/* 8021030C size 0x80 likely: vtable 802A3460, StrmPlayer at +0x100 */
/* Moves the volume changes of the sound and of its eight tracks on by one frame. */
void nw4r_snd_StrmSound_UpdateMoveValue(void *sound) {
    void *trackVolume;
    s32 trackNo;
    s32 frame;

    nw4r_snd_BasicSound_UpdateMoveValue(sound);
    trackVolume = sound;
    trackNo = 0;
    do {
        /* 0x100: the stream player */
        if (nw4r_snd_StrmPlayer_GetPlayerTrack((s32) (sound + 0x100), trackNo) != 0) {
            /* 0xE48: frames done so far, 0xE44: length of the volume change in frames */
            frame = M2C_FIELD(trackVolume, s32 *, 0xE48);
            if (frame < (s32) M2C_FIELD(trackVolume, s32 *, 0xE44)) {
                M2C_FIELD(trackVolume, s32 *, 0xE48) = (s32) (frame + 1);
            }
        }
        trackNo += 1;
        trackVolume += 0x10;
    } while (trackNo < 8);
}
