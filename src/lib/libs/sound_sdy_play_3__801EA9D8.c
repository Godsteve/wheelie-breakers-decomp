/* lib/libs/sound_sdy_play_3__801EA9D8.c: Sdy_ClearRequest. Belongs to lib/libs/sound_sdy_play_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801EA9D8 size 0x64 likely: clears a 0x50 byte slot */
#include "wb/libs.h"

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

/* Makes an entry of the request table free again. The sound handle and the 3D actor stay as they are. */
void Sdy_ClearRequest(SdyReq *req) {
    req->type = 0;
    req->handle = 0;
    req->soundId = 0;
    req->playerNo = 0;
    req->state = 0;
    req->arg = 0;
    req->volume = 0.0f;
    req->category = 0xFF;
    req->position.x = 0.0f;
    req->position.y = 0.0f;
    req->position.z = 0.0f;
    req->target.x = 0.0f;
    req->target.y = 0.0f;
    req->target.z = 0.0f;
    req->up.x = 0.0f;
    req->up.y = 0.0f;
    req->up.z = 0.0f;
    req->flags = 0;
    req->auxLevel = 2;
}
