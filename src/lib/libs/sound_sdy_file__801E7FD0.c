/* lib/libs/sound_sdy_file__801E7FD0.c: Sdy_FileThread. Belongs to lib/libs/sound_sdy_file.c, kept apart because its declarations differ from its neighbours'. */
/* 801E7FD0 size 0xF0 likely: OS thread entry, opens yugi5ds.brsar */
#include "wb/libs.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma pool_strings on
#define SDY_SLEEP_MS(ms) OSSleepTicks((s64)(ms) * (*(u32 *)0x800000F8 / 4 / 1000))

#define TEXT_ARCHIVE_NAME (lbl_80262DB8 + 0x1A7) /* "yugi5ds.brsar" */

extern volatile u8 lbl_803B2824; /* 1 = file thread keeps running */
extern volatile u8 lbl_803B2825; /* archive: 0 closed, 1 ready, 2 failed */
void OSSleepTicks(s64 ticks);
extern char lbl_80340FA0[0x100]; /* folder of the sound archive */
s32 Sdy_InitSoundArchive(const char *path, const char *name);
s32 Sdy_InitSoundArchivePlayer(void);
s32 Sdy_InitBankHeap(void);
s32 Sdy_InitOutputMode(void);
s32 Sdy_Init3D(void);
void Sdy_ProcessGroupLoad(void);
extern const char lbl_80262DB8[]; /* string pool of this file: file name first */

static inline s32 InitArchive(void) {
    if (Sdy_InitSoundArchive(lbl_80340FA0, TEXT_ARCHIVE_NAME) == -1) {
        return -1;
    }
    Sdy_InitSoundArchivePlayer();
    return Sdy_InitBankHeap() == -1 ? -1 : 0;
}

/* The file thread of the sound driver. It opens the archive and sets up output mode and 3D sound, then about
 * once a frame works on the load requests until it is told to end. arg is not used. */
void *Sdy_FileThread(void *arg) {
    if (InitArchive() == -1) {
        /* state 2 = failed, 1 = ready */
        lbl_803B2825 = 2;
    } else {
        Sdy_InitOutputMode();
        Sdy_Init3D();
        lbl_803B2825 = 1;
    }
    while (lbl_803B2824 == 1) {
        Sdy_ProcessGroupLoad();
        SDY_SLEEP_MS(17);
    }
    return NULL;
}
