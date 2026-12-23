/* lib/libs/sound_sdy_play_3__801EDCA4.c: Sdy_ExecFade. Belongs to lib/libs/sound_sdy_play_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801EDCA4 size 0x158 likely: case 0x22 of execute table */
#include "wb/libs.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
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

typedef struct OSMutex {
    u8 unk0[0x18];
} OSMutex;

typedef struct Mtx34 {
    f32 m[3][4];
} Mtx34;

typedef struct Sound3DListener { /* size 0x5C */
    /* 0x00 */ Mtx34 mtx;
    /* 0x30 */ SdyVec3 position;
    /* 0x3C */ SdyVec3 velocity;
    /* 0x48 */ f32 interiorSize;
    /* 0x4C */ f32 maxVolumeDistance;
    /* 0x50 */ f32 unitDistance;
    /* 0x54 */ u8 link[8];
} Sound3DListener;

/* one of up to four listeners */
typedef struct SdyListener { /* size 0xBC */
    /* 0x00 */ f32 angle;
    /* 0x04 */ SdyVec3 position;
    /* 0x10 */ SdyVec3 up;
    /* 0x1C */ Mtx34 mtx;
    /* 0x4C */ Sound3DListener listener;
    /* 0xA8 */ u8 unkA8[8];
    /* 0xB0 */ SdyVec3 velocity;
} SdyListener;

typedef struct SoundArchivePlayer { /* size 0xE8 */
    u8 unk0[0xE8];
} SoundArchivePlayer;

typedef struct Sound3DManager { /* size 0x2C */
    /* 0x00 */ u8 unk0[0x1C];
    /* 0x1C */ s32 farPriorityDrop;
    /* 0x20 */ u8 unk20[4];
    /* 0x24 */ f32 soundSpeed;
    /* 0x28 */ u8 unk28[4];
} Sound3DManager;

void OSLockMutex(OSMutex *mutex);
void OSUnlockMutex(OSMutex *mutex);
extern s32 lbl_803B2838;
void nw4r_snd_BasicSound_Pause(struct NwBasicSound *self, s32 pause, s32 frames);
u32 VIGetTvFormat(void);
s32 Sdy_FadeOutEffect(void);
s32 Sdy_RestoreEffect(void);
s32 Sdy_RestoreRemoteSpeakers(void);
struct NwSoundPlayer *nw4r_snd_SoundArchivePlayer_GetSoundPlayer(SoundArchivePlayer *self, u32 playerNo);
void nw4r_snd_SoundPlayer_PauseAllSound(struct NwSoundPlayer *self, s32 pause, s32 frames);
/* the zero-filled data of sound/sdy_play.c, in its original order */
static u32 sRequestTableGuard[3] = {0};
static SdyReq Sdy_RequestTable[0x100] = {0};
static u32 sArchivePlayerGuard[3] = {0};
static SoundArchivePlayer Sdy_SoundArchivePlayer = {0};
static f32 lbl_8036E8C0[3] = {0}; /* volume of the three categories */
static OSMutex Sdy_Mutex = {0};
static u32 s3DManagerGuard[3] = {0};
static Sound3DManager lbl_8036E8F8 = {0};
static u32 sListenersGuard[3] = {0};
static SdyListener lbl_8036E930[4] = {0};

/* Sdy_Lock and Sdy_Unlock of this file, built in */
static inline void Sdy_Lock_(void) {
    OSLockMutex(&Sdy_Mutex);
}
static inline void Sdy_Unlock_(void) {
    OSUnlockMutex(&Sdy_Mutex);
}
static inline void SoundHandle_Pause(SoundHandle *self, s32 pause, s32 frames) {
    if (self->sound != NULL) {
        nw4r_snd_BasicSound_Pause(self->sound, pause, frames);
    }
}
static inline void PauseRequest(SdyReq *req, s32 pause, s32 frames) {
    Sdy_Lock_();
    SoundHandle_Pause(&req->sound, pause != 0, frames);
    Sdy_Unlock_();
}

/* Sound thread: pauses all sounds with a short fade when the HOME menu opens (arg 1), or lets them go on (arg
 * 0). Always returns 0. */
s32 Sdy_ExecFade(SdyReq *self) {
    s32 i;
    /* 0.3 seconds at 60 or at 50 frames per second (1 = PAL) */
    s32 frames = 18;
    if (VIGetTvFormat() == 1) {
        frames = 15;
    }
    /* not paused by Sdy_PauseAll: all ten players of the archive */
    if (lbl_803B2838 == 0) {
        u32 player;
        for (player = 0; player <= 9; player++) {
            Sdy_Lock_();
            nw4r_snd_SoundPlayer_PauseAllSound(nw4r_snd_SoundArchivePlayer_GetSoundPlayer(&Sdy_SoundArchivePlayer, player), self->arg != 0, frames);
            Sdy_Unlock_();
        }
    } else {
        for (i = 0; i < 0x100; i++) {
            SdyReq *req = &Sdy_RequestTable[i];
            /* else only category 4 was still playing */
            if (req->handle != 0 && req->category == 4 &&
                (req->state == 4 || req->type == 2 || req->type == 3 || req->type == 0xF || req->type == 0x10)) {
                PauseRequest(req, self->arg, frames);
            }
        }
    }
    /* the reverb is faded out too, and comes back later */
    if ((u32)self->arg == 1) {
        Sdy_FadeOutEffect();
    } else {
        Sdy_RestoreEffect();
        Sdy_RestoreRemoteSpeakers();
    }
    return 0;
}
