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
