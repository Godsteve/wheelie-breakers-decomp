/* lib/libs/sound_sdy_play_3__801E8D08.c: Sdy_InitOutputMode. Belongs to lib/libs/sound_sdy_play_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801E8D08 size 0x80 likely: sdy play module, call structure */
#include "wb/libs.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma cplusplus on
extern "C" {
/* nw4r::snd::OutputMode */
typedef enum OutputMode {
    OUTPUT_MODE_STEREO,
    OUTPUT_MODE_SURROUND,
    OUTPUT_MODE_DPL2,
    OUTPUT_MODE_MONO
} OutputMode;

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
    /* 0x00 */ u8 unk0[0xC];
    /* 0x0C */ u8 startable[0xDC]; /* base class SoundStartable, then the rest */
} SoundArchivePlayer;

typedef struct Sound3DManager { /* size 0x28 */
    /* 0x00 */ u8 unk0[0xC];
    /* 0x0C */ LinkList listeners2;
    /* 0x18 */ void *engine;
    /* 0x1C */ s32 farPriorityDrop;
    /* 0x20 */ u8 unk20[4];
    /* 0x24 */ f32 soundSpeed;
} Sound3DManager;

/* nw4r::snd::detail::MoveValue<f32, s32> */
typedef struct AxFade { /* size 0x10 */
    /* 0x0 */ f32 origin;
    /* 0x4 */ f32 target;
    /* 0x8 */ s32 frames;
    /* 0xC */ s32 counter;
} AxFade;

/* nw4r::snd::detail::AxManager */
typedef struct AxManager {
    u8 unk0[0x54];
    /* 0x54 */ AxFade busFade[3];
} AxManager;

void OSLockMutex(OSMutex *mutex);
void OSUnlockMutex(OSMutex *mutex);
struct AxManager *GetInstance__Q44nw4r3snd6detail9AxManagerFv(void);
OutputMode GetOutputMode__Q44nw4r3snd6detail9AxManagerFv(struct AxManager *self);
void SetOutputMode__Q44nw4r3snd6detail9AxManagerFQ34nw4r3snd10OutputMode(struct AxManager *self, OutputMode mode);
/* the zero-filled data of sound/sdy_play.c, in its original order */
u32 sRequestTableGuard[3] = {0};
SdyReq Sdy_RequestTable[0x100] = {0};
u32 sArchivePlayerGuard[3] = {0};
SoundArchivePlayer Sdy_SoundArchivePlayer = {0};
f32 lbl_8036E8C0[3] = {0}; /* volume of the three categories */
OSMutex Sdy_Mutex = {0};
u32 s3DManagerGuard[4] = {0};
Sound3DManager lbl_8036E8F8 = {0};
u32 sListenersGuard[3] = {0};
SdyListener lbl_8036E930[4] = {0};
u32 sEngineGuard[3] = {0};
u32 gPositionalEngine[5] = {0};
u32 sActorsGuard[0x100][3] = {0}; /* one for each actor */
Sound3DActor lbl_8036F840[0x100] = {0};

/* Sdy_Lock and Sdy_Unlock of this file, built in */
static inline void Sdy_Lock_(void) {
    OSLockMutex(&Sdy_Mutex);
}
static inline void Sdy_Unlock_(void) {
    OSUnlockMutex(&Sdy_Mutex);
}
static inline OutputMode GetOutputMode(void) {
    OutputMode mode;
    Sdy_Lock_();
    mode = GetOutputMode__Q44nw4r3snd6detail9AxManagerFv(GetInstance__Q44nw4r3snd6detail9AxManagerFv());
    Sdy_Unlock_();
    return mode;
}
static inline void SetOutputMode(OutputMode mode) {
    Sdy_Lock_();
    SetOutputMode__Q44nw4r3snd6detail9AxManagerFQ34nw4r3snd10OutputMode(GetInstance__Q44nw4r3snd6detail9AxManagerFv(), mode);
    Sdy_Unlock_();
}

/* the driver starts in stereo */
s32 Sdy_InitOutputMode(void) {
    s32 mode = GetOutputMode();
    switch (mode) {
    case OUTPUT_MODE_STEREO:
        break;
    case OUTPUT_MODE_SURROUND:
    case OUTPUT_MODE_DPL2:
    case OUTPUT_MODE_MONO:
        SetOutputMode(OUTPUT_MODE_STEREO);
        break;
    }
    return 0;
}
}
#pragma cplusplus reset
