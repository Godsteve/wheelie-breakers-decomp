/* lib/libs/sound_sdy_play_3.c  0x801E8B90-0x801E8BD4. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

s32 Sdy_GetListenerCount(void);
s32 *Sdy_GetOutputLineTable(void);
extern s32 Sdy_ListenerCount;
void fn_801E8BC8(void);
extern s32 lbl_802A21D8[];
extern s32 lbl_803B2838;

/* 801E8B90 size 0xC guess: returns table 802A21D8 */
/* Returns the table of output lines, one entry for each id category: bit 0 is the television, the higher bits
 * are the speakers of the Wii Remotes. */
s32 *Sdy_GetOutputLineTable(void) {
    return lbl_802A21D8;
}

/* 801E8B9C size 0xC likely: returns 8036E7D8 */
typedef struct SoundArchivePlayer { /* size 0xF8 */
    u8 unk0[0xF8];
} SoundArchivePlayer;

extern SoundArchivePlayer Sdy_SoundArchivePlayer;

/* Returns the player for the sound archive. */
SoundArchivePlayer *Sdy_GetSoundArchivePlayer(void) {
    return &Sdy_SoundArchivePlayer;
}

/* 801E8BA8 size 0xC likely: returns request table */
typedef struct SdyVec3 {
    f32 x, y, z;
} SdyVec3;

typedef struct SoundHandle {
    struct NwBasicSound *sound;
} SoundHandle;

/* one of the 0x100 slots of the sound thread; the game threads look at them too, so the plain fields are volatile */
typedef struct SdyReq { /* size 0x50 */
    /* 0x00 */ volatile u32 type;
    /* 0x04 */ volatile u32 handle;
    /* 0x08 */ volatile u32 soundId;
    /* 0x0C */ volatile u8 playerNo;
    /* 0x0D */ volatile u8 state;            /* 1 new, 2 started, 3 and 4 playing, 5 failed */
    /* 0x10 */ volatile s32 arg;
    /* 0x14 */ volatile f32 volume;
    /* 0x18 */ volatile u8 category;
    /* 0x1C */ SoundHandle sound;
    /* 0x20 */ struct NwSound3DActor *actor;
    /* 0x24 */ SdyVec3 position;
    /* 0x30 */ SdyVec3 target;
    /* 0x3C */ SdyVec3 up;
    /* 0x48 */ volatile u32 flags;
    /* 0x4C */ volatile u8 auxLevel;
} SdyReq;

extern SdyReq Sdy_RequestTable[0x100];

/* Returns the table of 256 sound requests. */
SdyReq *Sdy_GetRequestTable(void) {
    return Sdy_RequestTable;
}

/* 801E8BB4 size 0x8 none:  */
s32 Sdy_GetListenerCount(void) {
    return Sdy_ListenerCount;
}

/* 801E8BBC size 0xC likely: returns 8036E8D0 */
typedef struct OSMutex {
    u8 unk0[0x18];
} OSMutex;

extern OSMutex Sdy_Mutex;

/* Returns the lock that protects all calls of the sound library. */
OSMutex *Sdy_GetMutex(void) {
    return &Sdy_Mutex;
}

/* 801E8BC8 size 0xC none:  */
void fn_801E8BC8(void) {
    lbl_803B2838 = 0;
}
