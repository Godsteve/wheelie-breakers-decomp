/* lib/libs/sound_sdy_play_3__801E8BD4.c: Sdy_InitPlayWork. Belongs to lib/libs/sound_sdy_play_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801E8BD4 size 0x134 likely: sdy play module, call structure */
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

extern s32 lbl_803B2838;
extern s32 lbl_803B2848; /* voices kept free */
void Sdy_InitAuxLevels(void);
extern s32 lbl_803B2844;
extern s32 lbl_803B284C;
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
static u32 gPositionalEngine[4] = {0};
static u32 sActorsGuard[0x100][3] = {0};
static Sound3DActor lbl_8036F840[0x100] = {0};

/* Empties the table of 256 sound requests and sets the send levels, the category volumes and some counters to
 * their start values. Always returns 0. */
s32 Sdy_InitPlayWork(void) {
    s32 i;
    for (i = 0; i < 0x100; i++) {
        SdyReq *req = &Sdy_RequestTable[i];
        req->type = 0;
        req->handle = 0;
        req->soundId = 0;
        req->playerNo = 0;
        req->state = 0;
        req->arg = 0;
        req->volume = 0.0f;
        /* 0xFF = no category; each request has its own 3D actor */
        req->category = 0xFF;
        req->actor = &lbl_8036F840[i];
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
    Sdy_InitAuxLevels();
    lbl_803B2844 = 0;
    /* volume of sound effects, music and voices */
    lbl_8036E8C0[0] = 1.0f;
    lbl_8036E8C0[1] = 1.0f;
    lbl_8036E8C0[2] = 1.0f;
    lbl_803B2848 = 0;
    lbl_803B284C = 0;
    /* not paused by Sdy_PauseAll */
    lbl_803B2838 = 0;
    return 0;
}
