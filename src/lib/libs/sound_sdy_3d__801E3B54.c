/* lib/libs/sound_sdy_3d__801E3B54.c: Sdy_ExecPlay3D. Belongs to lib/libs/sound_sdy_3d.c, kept apart because its declarations differ from its neighbours'. */
/* 801E3B54 size 0x11C likely: case 3 of execute table */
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

void Sdy_Lock(void);
void Sdy_Unlock(void);
u32 Sdy_GetIdNumber(u32 soundId);
u32 Sdy_GetIdCategory(u32 soundId);
void Sdy_ClearRequest(SdyReq *req);
void nw4r_snd_BasicSound_FadeIn(struct NwBasicSound *self, s32 frames);
void nw4r_snd_BasicSound_StartPrepared(struct NwBasicSound *self);
void nw4r_snd_BasicSound_SetOutputLineFlag(struct NwBasicSound *self, s32 flags);
s32 nw4r_snd_SoundStartable_detail_StartSound(void *self, SoundHandle *handle, u32 soundId, void *startInfo);
void SetPosition__Q34nw4r3snd12Sound3DActorFRCQ34nw4r4math4VEC3(struct NwSound3DActor *self, SdyVec3 *position);
void Sdy_ApplyVolume(SdyReq *req);
void Sdy_ApplyAuxLevels(SdyReq *req);
s32 *Sdy_GetOutputLineTable(void);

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

/* Sound thread: starts a sound at a place in the 3D world. When it cannot be started, the request is dropped. */
void Sdy_ExecPlay3D(SdyReq *req) {
    s32 started;
    s32 outputs;
    s32 *outputLines = Sdy_GetOutputLineTable();
    u32 number = Sdy_GetIdNumber(req->soundId);
    /* the category decides where the sound comes out: television or one of the Wii Remotes */
    outputs = outputLines[Sdy_GetIdCategory(req->soundId)];
    /* place the sound first, because it is needed for the start volume */
    Sdy_Lock();
    SetPosition__Q34nw4r3snd12Sound3DActorFRCQ34nw4r4math4VEC3(req->actor, &req->position);
    started = nw4r_snd_SoundStartable_detail_StartSound(req->actor, &req->sound, number, NULL) == 0;
    Sdy_Unlock();
    if (!started) {
        req->state = 5;
        Sdy_ClearRequest(req);
        return;
    }
    Sdy_ApplyVolume(req);
    Sdy_Lock();
    /* arg = frames of the fade-in */
    SoundHandle_FadeIn(&req->sound, req->arg);
    SoundHandle_StartPrepared(&req->sound);
    SetPosition__Q34nw4r3snd12Sound3DActorFRCQ34nw4r4math4VEC3(req->actor, &req->position);
    Sdy_Unlock();
    Sdy_ApplyAuxLevels(req);
    Sdy_Lock();
    SoundHandle_SetOutputLineFlag(&req->sound, outputs);
    Sdy_Unlock();
    /* state 4 = playing */
    req->state = 4;
}
