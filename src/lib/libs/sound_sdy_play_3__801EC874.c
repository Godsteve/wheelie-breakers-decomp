/* lib/libs/sound_sdy_play_3__801EC874.c: Sdy_UpdatePlayingList. Belongs to lib/libs/sound_sdy_play_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801EC874 size 0x16C guess: sdy play module, call structure */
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
    /* 0x10 */ volatile s32 arg;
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

/* nw4r::snd::detail::BasicSound, only its virtual functions */
class BasicSoundV {
public:
    virtual void f08();
    virtual void f0C();
    virtual void f10();
    virtual bool IsPrepared(); /* slot 0x14 */
};

extern SdyReq Sdy_RequestTable[0x100];
extern OSMutex Sdy_Mutex;
void OSLockMutex(OSMutex *mutex);
void OSUnlockMutex(OSMutex *mutex);
void Sdy_ClearRequest(SdyReq *req);

/* Sdy_Lock and Sdy_Unlock of this file, built in */
static inline void Sdy_Lock_(void) {
    OSLockMutex(&Sdy_Mutex);
}
static inline void Sdy_Unlock_(void) {
    OSUnlockMutex(&Sdy_Mutex);
}
static inline bool SoundHandle_IsPrepared(SoundHandle *self) {
    return self->sound != NULL && ((BasicSoundV *)self->sound)->IsPrepared();
}

/* Sound thread: checks every active request once per round. A request is cleared when its sound has ended, and
 * a prepared sound becomes "ready to start". */
void Sdy_UpdatePlayingList(void) {
    s32 i;
    for (i = 0; i < 0x100; i++) {
        SdyReq *req = &Sdy_RequestTable[i];
        if (req->handle != 0) {
            switch (req->state) {
            /* playing: the sound library clears the pointer when the sound has ended */
            case 4:
                Sdy_Lock_();
                if (req->sound.sound != NULL) {
                    Sdy_Unlock_();
                    req->state = 4;
                } else {
                    Sdy_Unlock_();
                    Sdy_ClearRequest(req);
                }
                break;
            /* being prepared: 3 = ready to start */
            case 2:
                Sdy_Lock_();
                if (SoundHandle_IsPrepared(&req->sound) == true) {
                    Sdy_Unlock_();
                    req->state = 3;
                } else {
                    Sdy_Unlock_();
                }
                Sdy_Lock_();
                if (req->sound.sound == NULL) {
                    Sdy_Unlock_();
                    Sdy_ClearRequest(req);
                } else {
                    Sdy_Unlock_();
                }
                break;
            /* ready to start: only look whether the sound is still there */
            case 3:
                Sdy_Lock_();
                if (req->sound.sound == NULL) {
                    Sdy_Unlock_();
                    Sdy_ClearRequest(req);
                } else {
                    Sdy_Unlock_();
                }
                break;
            }
        }
    }
}
}
#pragma cplusplus reset
