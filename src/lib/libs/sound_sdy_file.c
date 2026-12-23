/* lib/libs/sound_sdy_file.c  0x801E75D4-0x801E75E8. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

u8 Sdy_GetFileState(void);
extern u8 lbl_803B2825;

/* 801E75D4 size 0xC likely: returns 80340BD4 */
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

/* 801E75E0 size 0x8 likely: sdy archive/file thread, call structure */
u8 Sdy_GetFileState(void) {
    return lbl_803B2825;
}
