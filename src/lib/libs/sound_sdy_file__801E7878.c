/* lib/libs/sound_sdy_file__801E7878.c: Sdy_InitSoundArchive. Belongs to lib/libs/sound_sdy_file.c, kept apart because its declarations differ from its neighbours'. */
/* 801E7878 size 0x138 proven: own function-name string */
#include "wb/libs.h"

#pragma pool_strings on
typedef struct DvdSoundArchive { /* size 0x18C */
    /* 0x000 */ u8 unk0[0x124];
    /* 0x124 */ u32 headerSize;
    /* 0x128 */ u8 unk128[0x64];
} DvdSoundArchive;

#define TEXT_OPEN_FAILED (lbl_80262DB8 + 0x36) /* "SOUND ERROR: Sdy_InitSoundArchive. Can't Open: \n" */

#define TEXT_HEADER_NO_MEMORY (lbl_80262DB8 + 0x67) /* "SOUND ERROR: Sdy_InitSoundArchive. Sdy_AllocFromHeap MISS! \n" */

void Sdy_Lock(void);
void Sdy_Unlock(void);
extern DvdSoundArchive Sdy_SoundArchive;
void *Sdy_AllocFromHeap_Align(u32 size, s32 align);
void OSPanic(const char *file, int line, const char *format, ...);
char *strcpy(char *dst, const char *src);
extern void *lbl_803B2818; /* header of the sound archive */
void *memset(void *p, int value, u32 size);
u32 strlen(const char *s);
char *strcat(char *dst, const char *src);
s32 Open__Q34nw4r3snd15DvdSoundArchiveFPCc(DvdSoundArchive *self, const char *path);
s32 LoadHeader__Q34nw4r3snd15DvdSoundArchiveFPvUl(DvdSoundArchive *self, void *buffer, u32 size);
extern const char lbl_80262DB8[]; /* string pool of this file: file name first */

/* Opens the sound archive on the disc and loads its header into memory. path is the folder (may be NULL), name
 * the file. Returns 0, or -1 after an error message. */
s32 Sdy_InitSoundArchive(const char *path, const char *name) {
    char fullPath[0x80];
    u32 size;
    u32 length;
    memset(fullPath, 0, sizeof(fullPath));
    if (path != NULL) {
        length = strlen(path);
        strcpy(fullPath, path);
        /* add a slash if the folder does not end with one */
        if ((fullPath - 1)[length] != '/') {
            fullPath[length] = '/';
        }
    }
    strcat(fullPath, name);
    Sdy_Lock();
    /* open the file; the lock protects all calls of the sound library */
    if (!Open__Q34nw4r3snd15DvdSoundArchiveFPCc(&Sdy_SoundArchive, fullPath)) {
        Sdy_Unlock();
        OSPanic(lbl_80262DB8, 208, TEXT_OPEN_FAILED);
        return -1;
    }
    size = Sdy_SoundArchive.headerSize;
    Sdy_Unlock();
    lbl_803B2818 = Sdy_AllocFromHeap_Align(size, 0x20);
    if (lbl_803B2818 == NULL) {
        OSPanic(lbl_80262DB8, 218, TEXT_HEADER_NO_MEMORY);
        return -1;
    }
    Sdy_Lock();
    LoadHeader__Q34nw4r3snd15DvdSoundArchiveFPvUl(&Sdy_SoundArchive, lbl_803B2818, size);
    Sdy_Unlock();
    return 0;
}
