/* lib/libs/sound_sdy_play_3__801E8D88.c: Sdy_Init3D. Belongs to lib/libs/sound_sdy_play_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801E8D88 size 0x2DC proven: own function-name string */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma cplusplus on
#include "wb/nw4r_vec3.h"
extern "C" {
typedef _VEC3 SdyVec3; /* a vector without constructor, for tables */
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

typedef struct DvdSoundArchive { /* size 0x18C */
    /* 0x000 */ u8 unk0[0x124];
    /* 0x124 */ u32 headerSize;
    /* 0x128 */ u8 unk128[0x64];
} DvdSoundArchive;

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

#define TEXT_3D_NO_MEMORY (lbl_80262F70 + 0xB) /* "SOUND ERROR: Sdy_Init3D. Can't Get 3DManagerMemory\n" */

#define TEXT_3D_SETUP (lbl_80262F70 + 0x3F) /* "SOUND ERROR: Sdy_Init3D. g_3dManager.Setup miss!\n" */

/* nw4r::ut::detail::LinkListImpl::Iterator */
class LinkListIterator {
public:
    LinkListIterator(LinkListNode *node) : mNode(node) {}
    LinkListNode *mNode;
};

void OSLockMutex(OSMutex *mutex);
void OSUnlockMutex(OSMutex *mutex);
extern s32 Sdy_ListenerCount;
void *Sdy_AllocFromHeap_Align(u32 size, s32 align);
void SetMatrix__Q34nw4r3snd15Sound3DListenerFRCQ34nw4r4math5MTX34(Sound3DListener *self, Mtx34 *mtx);
Mtx34 *C_MTXLookAt(Mtx34 *mtx, const VEC3 *eye, const VEC3 *up, const VEC3 *target);
u32 VIGetTvFormat(void);
void OSPanic(const char *file, int line, const char *format, ...);
extern const char lbl_80262F70[]; /* string pool of this file: file name first */
void Panic__Q24nw4r2dbFPCciPCce(const char *file, int line, const char *format, ...);
extern s8 lbl_803B2840; /* 1 = 3D sound set up */
extern void *lbl_803B283C; /* memory of the 3D manager */
f32 CosFIdx__Q24nw4r4mathFf(f32 index);
f32 SinFIdx__Q24nw4r4mathFf(f32 index);
u32 GetRequiredMemSize__Q34nw4r3snd14Sound3DManagerFPCQ34nw4r3snd12SoundArchive(Sound3DManager *self, DvdSoundArchive *archive);
bool Setup__Q34nw4r3snd14Sound3DManagerFPCQ34nw4r3snd12SoundArchivePvUl(Sound3DManager *self, DvdSoundArchive *archive, void *buffer, u32 size);
void SetEngine__Q34nw4r3snd14Sound3DManagerFPQ34nw4r3snd13Sound3DEngine(Sound3DManager *self, void *engine);
void nw4r_snd_Sound3DListener_SetMaxVolumeDistance(Sound3DListener *self, f32 distance);
void nw4r_snd_Sound3DListener_SetUnitDistance(Sound3DListener *self, f32 distance);
void nw4r_snd_Sound3DListener_SetInteriorSize(Sound3DListener *self, f32 size);
void Insert__Q44nw4r2ut6detail12LinkListImplFQ54nw4r2ut6detail12LinkListImpl8IteratorPQ34nw4r2ut12LinkListNode(LinkList *self, LinkListIterator position, LinkListNode *node);
DvdSoundArchive *Sdy_GetSoundArchive(void);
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
/* nw4r::snd::Sound3DManager::AddListener */
static inline void AddListener(Sound3DManager *self, Sound3DListener *listener) {
    LinkListIterator end(&self->listeners2.node);
    if (listener == NULL) {
        Panic__Q24nw4r2dbFPCciPCce("LinkList.h", 0x233, "NW4R:Pointer must not be NULL (p)");
    }
    Insert__Q44nw4r2ut6detail12LinkListImplFQ54nw4r2ut6detail12LinkListImpl8IteratorPQ34nw4r2ut12LinkListNode(&self->listeners2, end, &listener->link);
}
/* angle in degrees, 0 = towards -z */
static inline void CalcListenerMatrixFromAngle(SdyVec3 position, SdyVec3 up, f32 angle, Mtx34 *mtx) {
    VEC3 direction(-SinFIdx__Q24nw4r4mathFf(0.71111113f * angle), 0.0f, -CosFIdx__Q24nw4r4mathFf(0.71111113f * angle));
    VEC3 target = direction + *(VEC3 *)&position;
    C_MTXLookAt(mtx, (VEC3 *)&position, (VEC3 *)&up, &target);
}
static inline void InitListener(u32 i) {
    lbl_8036E930[i].angle = 0.0f;
    lbl_8036E930[i].position.x = 0.0f;
    lbl_8036E930[i].position.y = 0.0f;
    lbl_8036E930[i].position.z = 0.0f;
    lbl_8036E930[i].up.x = 0.0f;
    lbl_8036E930[i].up.y = 1.0f;
    lbl_8036E930[i].up.z = 0.0f;
    CalcListenerMatrixFromAngle(lbl_8036E930[i].position, lbl_8036E930[i].up, lbl_8036E930[i].angle, &lbl_8036E930[i].mtx);
    Sdy_Lock_();
    SetMatrix__Q34nw4r3snd15Sound3DListenerFRCQ34nw4r4math5MTX34(&lbl_8036E930[i].listener, &lbl_8036E930[i].mtx);
    nw4r_snd_Sound3DListener_SetMaxVolumeDistance(&lbl_8036E930[i].listener, 5.0f);
    nw4r_snd_Sound3DListener_SetUnitDistance(&lbl_8036E930[i].listener, 5.0f);
    nw4r_snd_Sound3DListener_SetInteriorSize(&lbl_8036E930[i].listener, 5.0f);
    Sdy_Unlock_();
}
/* way of the sound in one frame */
static inline void ChangeSoundSpeed(Sound3DManager *self, f32 velocity) {
    self->soundSpeed = velocity;
}
static inline void SetMaxPriorityReduction(Sound3DManager *self, s32 value) {
    self->farPriorityDrop = value;
}

/* Sets up the 3D sound part: memory, speed of sound, the own volume calculation and the first listener. Always
 * returns 0; problems stop the program with a message. */
s32 Sdy_Init3D(void) {
    u32 size;
    bool ready;
    /* 1 later means that the 3D part is ready */
    lbl_803B2840 = 0;
    Sdy_Lock_();
    size = GetRequiredMemSize__Q34nw4r3snd14Sound3DManagerFPCQ34nw4r3snd12SoundArchive(&lbl_8036E8F8, Sdy_GetSoundArchive());
    Sdy_Unlock_();
    lbl_803B283C = Sdy_AllocFromHeap_Align(size, 0x20);
    if (lbl_803B283C == NULL) {
        OSPanic(lbl_80262F70, 383, TEXT_3D_NO_MEMORY);
    }
    Sdy_Lock_();
    ready = Setup__Q34nw4r3snd14Sound3DManagerFPCQ34nw4r3snd12SoundArchivePvUl(&lbl_8036E8F8, Sdy_GetSoundArchive(), lbl_803B283C, size);
    Sdy_Unlock_();
    if (ready != true) {
        OSPanic(lbl_80262F70, 393, TEXT_3D_SETUP);
    }
    Sdy_Lock_();
    /* a far sound loses up to 32 points of its priority */
    SetMaxPriorityReduction(&lbl_8036E8F8, 32);
    Sdy_Unlock_();
    /* speed of sound for one frame: 340 per second, at 50 or 60 frames */
    if (VIGetTvFormat() == 1) { /* PAL */
        Sdy_Lock_();
        ChangeSoundSpeed(&lbl_8036E8F8, 340.0f / 50.0f);
        Sdy_Unlock_();
    } else {
        Sdy_Lock_();
        ChangeSoundSpeed(&lbl_8036E8F8, 340.0f / 60.0f);
        Sdy_Unlock_();
    }
    Sdy_Lock_();
    /* use the calculation in Sdy_Sound3DEngine_UpdateAmbientParam */
    SetEngine__Q34nw4r3snd14Sound3DManagerFPQ34nw4r3snd13Sound3DEngine(&lbl_8036E8F8, gPositionalEngine);
    Sdy_Unlock_();
    /* begin with one listener */
    Sdy_ListenerCount = 1;
    InitListener(0);
    Sdy_Lock_();
    AddListener(&lbl_8036E8F8, &lbl_8036E930[0].listener);
    Sdy_Unlock_();
    lbl_803B2840 = 1;
    return 0;
}
}
#pragma cplusplus reset
