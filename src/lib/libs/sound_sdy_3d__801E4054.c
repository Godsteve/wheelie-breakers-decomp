/* lib/libs/sound_sdy_3d__801E4054.c: Sdy_ExecSetListener. Belongs to lib/libs/sound_sdy_3d.c, kept apart because its declarations differ from its neighbours'. */
/* 801E4054 size 0xE0 likely: case 0xE of execute table */
#include "wb/libs.h"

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

s32 Sdy_GetListenerCount(void); /* number of listeners */
void Sdy_CalcListenerMatrix(SdyVec3 position, SdyVec3 up, SdyVec3 target, s32 listener);
void Sdy_SetListenerMatrix(s32 listener);
void Sdy_UpdateListenerVelocity(SdyVec3 position, s32 listener);
void Sdy_StoreListenerPosition(SdyVec3 position, s32 listener);

/* Sound thread: carries out the order "set a listener": works out its matrix, hands it to the sound library and
 * updates its speed and its stored place. Always returns 0. */
#define SDY_CHECK(condition) ((void)(condition)) /* reports nothing in this build, but still reads its operands */
s32 Sdy_ExecSetListener(SdyReq *req) {
    SDY_CHECK(Sdy_GetListenerCount() > req->arg);
    Sdy_CalcListenerMatrix(req->position, req->up, req->target, req->arg);
    Sdy_SetListenerMatrix(req->arg);
    Sdy_UpdateListenerVelocity(req->position, req->arg);
    Sdy_StoreListenerPosition(req->position, req->arg);
    return 0;
}
