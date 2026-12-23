/* lib/libs/sound_sdy_play_3__801ECC64.c: Sdy_ExecStartHeld. Belongs to lib/libs/sound_sdy_play_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801ECC64 size 0x36C likely: case 0x11 of execute table */
#include "wb/libs.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma cplusplus on
extern "C" {
typedef struct SdyVec3 {
    f32 x, y, z;
} SdyVec3;

/* one slot of the ring that carries orders from the game threads to the sound thread; volatile because both use it */
typedef struct SdyCmd { /* size 0x144 */
    /* 0x000 */ volatile u32 type;
    /* 0x004 */ volatile u32 handle;
    /* 0x008 */ volatile u8 playerNo;
    /* 0x00C */ volatile u32 arg;            /* fade frames, group, mode ... depends on type */
    /* 0x010 */ volatile u32 soundId;
    /* 0x014 */ volatile f32 volume;
    /* 0x018 */ volatile char name[0x100];
    /* 0x118 */ SdyVec3 position;
    /* 0x124 */ SdyVec3 target;
    /* 0x130 */ SdyVec3 up;
    /* 0x13C */ volatile s32 extraArg;
    /* 0x140 */ volatile u8 auxLevel;
} SdyCmd;

typedef struct SoundHandle {
    struct NwBasicSound *sound;
} SoundHandle;

typedef struct Sound3DActor { /* size 0x80 */
    u8 unk0[0x80];
} Sound3DActor;

/* one of the 0x100 slots of the sound thread; the game threads look at them too, so the plain fields are volatile */
typedef struct SdyReq { /* size 0x50 */
    /* 0x00 */ volatile u32 type;
    /* 0x04 */ volatile u32 handle;
    /* 0x08 */ volatile u32 soundId;
    /* 0x0C */ volatile u8 playerNo;
    /* 0x0D */ volatile u8 state;            /* 1 new, 2 started, 3 and 4 playing, 5 failed */
    /* 0x10 */ volatile u32 arg;
    /* 0x14 */ volatile f32 volume;
    /* 0x18 */ volatile u8 category;
    /* 0x1C */ SoundHandle sound;
    /* 0x20 */ Sound3DActor *actor;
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

/* nw4r::ut::LinkListNode */
typedef struct LinkListNode {
    /* 0x0 */ struct LinkListNode *next;
    /* 0x4 */ struct LinkListNode *prev;
} LinkListNode;

/* nw4r::ut::detail::LinkListImpl */
typedef struct LinkList {
    /* 0x0 */ u32 size;
    /* 0x4 */ LinkListNode node; /* front and end of the ring */
} LinkList;

typedef struct Sound3DListener { /* size 0x64 */
    /* 0x00 */ Mtx34 mtx;
    /* 0x30 */ SdyVec3 position;
    /* 0x3C */ SdyVec3 velocity;
    /* 0x48 */ f32 interiorSize;
    /* 0x4C */ f32 maxVolumeDistance;
    /* 0x50 */ f32 unitDistance;
    /* 0x54 */ s32 userParam;
    /* 0x58 */ u8 unk58[4];
    /* 0x5C */ LinkListNode link;
} Sound3DListener;

/* one of up to four listeners */
typedef struct SdyListener { /* size 0xBC */
    /* 0x00 */ f32 angle;
    /* 0x04 */ SdyVec3 position;
    /* 0x10 */ SdyVec3 up;
    /* 0x1C */ Mtx34 mtx;
    /* 0x4C */ Sound3DListener listener;
    /* 0xB0 */ SdyVec3 velocity;
} SdyListener;

typedef struct SoundArchivePlayer { /* size 0xE8 */
    u8 unk0[0xE8];
} SoundArchivePlayer;

typedef struct Sound3DManager { /* size 0x2C */
    /* 0x00 */ u8 unk0[0xC];
    /* 0x0C */ LinkList listeners2;
    /* 0x18 */ void *engine;
    /* 0x1C */ s32 farPriorityDrop;
    /* 0x20 */ u8 unk20[4];
    /* 0x24 */ f32 soundSpeed;
    /* 0x28 */ u8 unk28[4];
} Sound3DManager;

u32 Sdy_GetIdCategory(u32 soundId);
void OSLockMutex(OSMutex *mutex);
void OSUnlockMutex(OSMutex *mutex);
f32 Sdy_GetAuxLevel(s32 bus);
void nw4r_snd_BasicSound_SetFxSend(struct NwBasicSound *self, s32 bus, f32 send);
void nw4r_snd_BasicSound_SetVolume(struct NwBasicSound *self, f32 volume, s32 frames);
extern s32 lbl_802A21D8[]; /* output lines for each sound id category */
void nw4r_snd_BasicSound_FadeIn(struct NwBasicSound *self, s32 frames);
void nw4r_snd_BasicSound_StartPrepared(struct NwBasicSound *self);
void nw4r_snd_BasicSound_SetOutputLineFlag(struct NwBasicSound *self, s32 flags);
SdyCmd *Sdy_GetCommandRing(void);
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
static u32 sEngineGuard[3] = {0};
static u32 gPositionalEngine[5] = {0};
static u32 sActorsGuard[0x100][3] = {0};
static Sound3DActor lbl_8036F840[0x100] = {0};

/* Sdy_Lock and Sdy_Unlock of this file, built in */
static inline void Sdy_Lock_(void) {
    OSLockMutex(&Sdy_Mutex);
}
static inline void Sdy_Unlock_(void) {
    OSUnlockMutex(&Sdy_Mutex);
}
static inline void SoundHandle_SetFxSend(SoundHandle *self, s32 bus, f32 send) {
    if (self->sound != NULL) {
        nw4r_snd_BasicSound_SetFxSend(self->sound, bus, send);
    }
}
static inline void SoundHandle_SetVolume(SoundHandle *self, f32 volume, s32 frames) {
    if (self->sound != NULL) {
        nw4r_snd_BasicSound_SetVolume(self->sound, volume, frames);
    }
}
static inline void SetRequestVolume(SdyReq *req, f32 volume, s32 frames) {
    Sdy_Lock_();
    SoundHandle_SetVolume(&req->sound, volume, frames);
    Sdy_Unlock_();
}
static inline void SoundHandle_FadeIn(SoundHandle *self, s32 frames) {
    if (self->sound != NULL) {
        nw4r_snd_BasicSound_FadeIn(self->sound, frames);
    }
}
static inline void SoundHandle_StartPrepared(SoundHandle *self) {
    if (self->sound != NULL) {
        nw4r_snd_BasicSound_StartPrepared(self->sound);
    }
}
static inline void SoundHandle_SetOutputLineFlag(SoundHandle *self, s32 flags) {
    if (self->sound != NULL) {
        nw4r_snd_BasicSound_SetOutputLineFlag(self->sound, flags);
    }
}
static inline void ApplyVolume(SdyReq *req) {
    switch (req->category) {
    case 4:
    case 5:
        SetRequestVolume(req, req->volume * lbl_8036E8C0[0], 0);
        break;
    case 1:
        SetRequestVolume(req, req->volume * lbl_8036E8C0[1], 0);
        break;
    case 2:
        SetRequestVolume(req, req->volume * lbl_8036E8C0[2], 0);
        break;
    }
}
static inline void ApplyAuxLevels(SdyReq *req) {
    Sdy_Lock_();
    SoundHandle_SetFxSend(&req->sound, 0, Sdy_GetAuxLevel(0));
    SoundHandle_SetFxSend(&req->sound, 1, Sdy_GetAuxLevel(1));
    SoundHandle_SetFxSend(&req->sound, 2, Sdy_GetAuxLevel(2));
    Sdy_Unlock_();
}
static inline u32 GetSoundIdByHandle(u32 handle) {
    s32 i;
    for (i = 0; i < 0x100; i++) {
        if (handle == Sdy_RequestTable[i].handle) {
            return Sdy_RequestTable[i].soundId;
        }
    }
    return 0;
}

/* Starts a sound that was held back until now. self is the request with the handle. */
void Sdy_ExecStartHeld(SdyReq *self) {
    s32 lines = lbl_802A21D8[Sdy_GetIdCategory(GetSoundIdByHandle(self->handle))];
    SdyCmd *ring = Sdy_GetCommandRing();
    s32 i;
    for (i = 0; i < 0x100; i++) {
        SdyReq *req = &Sdy_RequestTable[i];
        /* found and ready: volume, fade-in and start */
        if (req->state == 3 && (req->type == 0xF || req->type == 0x10) && self->handle == req->handle) {
            s32 frames = Sdy_RequestTable[i].arg;
            ApplyVolume(&Sdy_RequestTable[i]);
            Sdy_Lock_();
            SoundHandle_FadeIn(&Sdy_RequestTable[i].sound, frames);
            SoundHandle_StartPrepared(&Sdy_RequestTable[i].sound);
            Sdy_Unlock_();
            ApplyAuxLevels(self);
            Sdy_Lock_();
            SoundHandle_SetOutputLineFlag(&Sdy_RequestTable[i].sound, lines);
            Sdy_Unlock_();
            Sdy_RequestTable[i].state = 4;
            return;
        }
        /* found, but not ready yet: nothing happens */
        if (req->state != 3 && req->type == 0xF && self->handle == req->handle) {
            return;
        }
    }
    for (i = 0; i < 0x100; i++) {
        /* this search changes nothing */
        if (ring[i].type == 0xF && self->handle == ring[i].handle) {
            return;
        }
    }
}
}
#pragma cplusplus reset
