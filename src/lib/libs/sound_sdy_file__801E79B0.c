/* lib/libs/sound_sdy_file__801E79B0.c: Sdy_InitSoundArchivePlayer. Belongs to lib/libs/sound_sdy_file.c, kept apart because its declarations differ from its neighbours'. */
/* 801E79B0 size 0x11C proven: own function-name string */
#include "wb/libs.h"

#pragma pool_strings on
#pragma cplusplus on
extern "C" {
typedef struct DvdSoundArchive { /* size 0x18C */
    /* 0x000 */ u8 unk0[0x124];
    /* 0x124 */ u32 headerSize;
    /* 0x128 */ u8 unk128[0x64];
} DvdSoundArchive;

typedef struct SoundArchivePlayer { /* size 0xE8 */
    u8 unk0[0xE8];
} SoundArchivePlayer;

#define TEXT_PLAYER_NO_MEMORY (lbl_80262DB8 + 0xA4) /* "SOUND ERROR: Sdy_InitSoundArchivePlayer. Sdy_AllocFromHeap_Align miss!\n" */

#define TEXT_PLAYER_SETUP (lbl_80262DB8 + 0xEC) /* "SOUND ERROR: Sdy_InitSoundArchivePlayer. ArcPlayer->Setup miss!\n" */

void Sdy_Lock(void);
void Sdy_Unlock(void);
extern DvdSoundArchive Sdy_SoundArchive;
void *Sdy_AllocFromHeap_Align(u32 size, s32 align);
void OSPanic(const char *file, int line, const char *format, ...);
extern void *lbl_803B281C; /* memory of the archive player */
extern void *lbl_803B2820; /* stream buffer of the archive player */
u32 nw4r_snd_SoundArchivePlayer_GetRequiredMemSize(SoundArchivePlayer *self, DvdSoundArchive *archive);
u32 GetRequiredStrmBufferSize__Q34nw4r3snd18SoundArchivePlayerFPCQ34nw4r3snd12SoundArchive(SoundArchivePlayer *self, DvdSoundArchive *archive);
bool nw4r_snd_SoundArchivePlayer_Setup(SoundArchivePlayer *self, DvdSoundArchive *archive, void *buffer, u32 size, void *strmBuffer, u32 strmBufferSize);
SoundArchivePlayer *Sdy_GetSoundArchivePlayer(void);
extern const char lbl_80262DB8[]; /* string pool of this file: file name first */

/* Sets up the player for the sound archive with its two work buffers. Always returns 0; problems stop the
 * program with a message. */
s32 Sdy_InitSoundArchivePlayer(void) {
    SoundArchivePlayer *player = Sdy_GetSoundArchivePlayer();
    u32 size;
    u32 strmSize;
    bool ready;
    Sdy_Lock();
    size = nw4r_snd_SoundArchivePlayer_GetRequiredMemSize(player, &Sdy_SoundArchive);
    strmSize = GetRequiredStrmBufferSize__Q34nw4r3snd18SoundArchivePlayerFPCQ34nw4r3snd12SoundArchive(player, &Sdy_SoundArchive);
    Sdy_Unlock();
    lbl_803B281C = Sdy_AllocFromHeap_Align(size, 0x20);
    if (lbl_803B281C == NULL) {
        OSPanic(lbl_80262DB8, 256, TEXT_PLAYER_NO_MEMORY);
    }
    /* twice the needed memory for streamed sounds */
    strmSize *= 2;
    lbl_803B2820 = Sdy_AllocFromHeap_Align(strmSize, 0x20);
    if (lbl_803B2820 == NULL) {
        OSPanic(lbl_80262DB8, 266, TEXT_PLAYER_NO_MEMORY);
    }
    Sdy_Lock();
    ready = nw4r_snd_SoundArchivePlayer_Setup(player, &Sdy_SoundArchive, lbl_803B281C, size, lbl_803B2820, strmSize);
    Sdy_Unlock();
    if (ready != true) {
        OSPanic(lbl_80262DB8, 283, TEXT_PLAYER_SETUP);
    }
    return 0;
}
}
#pragma cplusplus reset
