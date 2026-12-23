typedef struct DvdSoundArchive { /* size 0x18C */
    /* 0x000 */ u8 unk0[0x124];
    /* 0x124 */ u32 headerSize;
    /* 0x128 */ u8 unk128[0x64];
} DvdSoundArchive;

extern DvdSoundArchive Sdy_SoundArchive;

/* Returns the sound archive on the disc that the driver uses. */
DvdSoundArchive *Sdy_GetSoundArchive(void) {
    return &Sdy_SoundArchive;
}
