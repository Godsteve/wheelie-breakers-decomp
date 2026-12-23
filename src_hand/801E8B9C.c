typedef struct SoundArchivePlayer { /* size 0xF8 */
    u8 unk0[0xF8];
} SoundArchivePlayer;

extern SoundArchivePlayer Sdy_SoundArchivePlayer;

/* Returns the player for the sound archive. */
SoundArchivePlayer *Sdy_GetSoundArchivePlayer(void) {
    return &Sdy_SoundArchivePlayer;
}
