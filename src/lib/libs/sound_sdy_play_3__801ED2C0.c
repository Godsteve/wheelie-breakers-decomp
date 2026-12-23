/* lib/libs/sound_sdy_play_3__801ED2C0.c: Sdy_ExecSetVolume. Belongs to lib/libs/sound_sdy_play_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801ED2C0 size 0x1F0 likely: case 0x12 of execute table */
#include "wb/libs.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma cplusplus on
extern "C" {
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

void nw4r_snd_SeqSoundHandle_DetachSound(void *self);
class SeqSoundHandle {
public:
    SeqSoundHandle() : sound(NULL) {}
    ~SeqSoundHandle() { nw4r_snd_SeqSoundHandle_DetachSound(this); }
    struct NwBasicSound *sound;
};

void nw4r_snd_StrmSoundHandle_DetachSound(void *self);
class StrmSoundHandle {
public:
    StrmSoundHandle() : sound(NULL) {}
    ~StrmSoundHandle() { nw4r_snd_StrmSoundHandle_DetachSound(this); }
    struct NwBasicSound *sound;
};

void nw4r_snd_WaveSoundHandle_DetachSound(void *self);
class WaveSoundHandle {
public:
    WaveSoundHandle() : sound(NULL) {}
    ~WaveSoundHandle() { nw4r_snd_WaveSoundHandle_DetachSound(this); }
    struct NwBasicSound *sound;
};

void OSLockMutex(OSMutex *mutex);
void OSUnlockMutex(OSMutex *mutex);
void nw4r_snd_BasicSound_SetVolume(struct NwBasicSound *self, f32 volume, s32 frames);
/* the zero-filled data of sound/sdy_play.c, in its original order */
static u32 sRequestTableGuard[3];
static SdyReq Sdy_RequestTable[0x100];
static u32 sArchivePlayerGuard[3];
static SoundArchivePlayer Sdy_SoundArchivePlayer;
static f32 lbl_8036E8C0[3]; /* volume of the three categories */
static OSMutex Sdy_Mutex;
static u32 s3DManagerGuard[3];
static Sound3DManager lbl_8036E8F8;
static u32 sListenersGuard[3];
static SdyListener lbl_8036E930[4];

/* Sdy_Lock and Sdy_Unlock of this file, built in */
static inline void Sdy_Lock_(void) {
    OSLockMutex(&Sdy_Mutex);
}
static inline void Sdy_Unlock_(void) {
    OSUnlockMutex(&Sdy_Mutex);
}
static inline void SoundHandle_SetVolume(SoundHandle *self, f32 volume, s32 frames) {
    if (self->sound != NULL) {
        nw4r_snd_BasicSound_SetVolume(self->sound, volume, frames);
    }
}
static inline u8 CategoryVolumeIndex(u8 category) {
    switch (category) {
    case 0:
        return category;
    case 1:
        return category;
    case 2:
        return category;
    case 4:
    case 5:
        return 0;
    default:
        return 0xFF;
    }
}
static inline void SetRequestVolume(SdyReq *req, f32 volume, s32 frames) {
    Sdy_Lock_();
    SoundHandle_SetVolume(&req->sound, volume, frames);
    Sdy_Unlock_();
}

/* Sound thread: changes the volume of one sound. The new volume is kept and multiplied by the volume of its
 * category. Returns 0, or -1 when no such sound is active or it has no category. */
s32 Sdy_ExecSetVolume(SdyReq *self) {
    WaveSoundHandle wave;
    StrmSoundHandle strm;
    SeqSoundHandle seq;
    s32 i;
    for (i = 0; i < 0x100; i++) {
        SdyReq *req = &Sdy_RequestTable[i];
        if (self->handle == req->handle && (req->state == 4 || req->state == 2 || req->state == 3) &&
            (req->type == 2 || req->type == 3 || req->type == 0xF || req->type == 0x10)) {
            f32 volume;
            u8 index;
            Sdy_RequestTable[i].volume = self->volume;
            /* 0xFF = no category */
            index = CategoryVolumeIndex(Sdy_RequestTable[i].category);
            if (index != 0xFF) {
                volume = self->volume * lbl_8036E8C0[index];
            } else {
                return -1;
            }
            SetRequestVolume(&Sdy_RequestTable[i], volume, self->arg);
            return 0;
        }
    }
    return -1;
}
}
#pragma cplusplus reset
