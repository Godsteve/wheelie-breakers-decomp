u32 Sdy_GetIdNumber(u32 soundId);

/* Returns the flags of a sound, which follow from its id. Flag 1 marks sounds that order 0x1E stops, flag 0x10
 * marks sounds that may use the reverb. Both cover almost the same ranges. */
s32 Sdy_GetSoundIdFlags(u32 soundId) {
    u32 flags = 0;
    u32 number = Sdy_GetIdNumber(soundId);
    if (number >= 0x3A7 && number <= 0x4D3) {
        flags |= 1;
    }
    if (number >= 0xEA && number <= 0x3A6) {
        flags |= 1;
    }
    if (number >= 0x3A7 && number <= 0x4CC) {
        flags |= 0x10;
    }
    if (number >= 0xEA && number <= 0x3A6) {
        flags |= 0x10;
    }
    return flags;
}
