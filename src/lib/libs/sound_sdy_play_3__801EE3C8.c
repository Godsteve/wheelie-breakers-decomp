/* lib/libs/sound_sdy_play_3__801EE3C8.c: __sinit_sdy_play_cpp. Belongs to lib/libs/sound_sdy_play_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801EE3C8 size 0x210C proven: listed in the .ctors table at 80243414; static initialiser */
#include "wb/libs.h"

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

SdyReq *dtor_801E5C80(SdyReq *self, s16 flags);
void *__register_global_object(void *object, void *destructor, void *registration);
void *fn_801F04D4(void *request); /* SdyReq constructor */
void Sdy_RequestTable_atexit(void *object, s16 flags);
void *nw4r_snd_SoundArchivePlayer_ctor(SoundArchivePlayer *self);
void nw4r_snd_SoundArchivePlayer_dtorWrapper(void *self, s16 flags);
void *nw4r_snd_Sound3DManager_ctor(Sound3DManager *self);
void __dt__Q34nw4r3snd14Sound3DManagerFv(void *self, s16 flags);
void *Sdy_Listener_ctor(void *listener);
void Sdy_Listener_dtor(void *listener, s16 flags);
void fn_801F0628(void *object, s16 flags); /* destroys the four listeners */
void *__ct__Q34nw4r3snd13Sound3DEngineFv(void *self);
extern void *Sdy_Sound3DEngine_vtable[];
void Sdy_Sound3DEngine_dtor(void *self, s16 flags);
void *__ct__Q34nw4r3snd12Sound3DActorFRQ34nw4r3snd18SoundArchivePlayerRQ34nw4r3snd14Sound3DManager(Sound3DActor *self, SoundArchivePlayer *player, Sound3DManager *manager);
void nw4r_snd_Sound3DActor_dtor(void *self, s16 flags);
void __construct_array(void *array, void *constructor, void *destructor, u32 size, u32 count);
/* the zero-filled data of sound/sdy_play.c, in its original order */
static u32 sRequestTableGuard[3] = {0};
static SdyReq Sdy_RequestTable[0x100] = {0};
static u32 sArchivePlayerGuard[3] = {0};
static SoundArchivePlayer Sdy_SoundArchivePlayer = {0};
static f32 lbl_8036E8C0[3] = {0}; /* volume of the three categories */
static OSMutex Sdy_Mutex = {0};
static u32 s3DManagerGuard[4] = {0};
static Sound3DManager lbl_8036E8F8 = {0};
static u32 sListenersGuard[3] = {0};
static SdyListener lbl_8036E930[4] = {0};
static u32 sEngineGuard[3] = {0};
static u32 gPositionalEngine[5] = {0};
/* entries of the actors in the list of objects to destroy */
static u32 sActorGuard00[3] = {0}, sActorGuard01[3] = {0}, sActorGuard02[3] = {0}, sActorGuard03[3] = {0}, sActorGuard04[3] = {0}, sActorGuard05[3] = {0}, sActorGuard06[3] = {0}, sActorGuard07[3] = {0}, sActorGuard08[3] = {0}, sActorGuard09[3] = {0}, sActorGuard0A[3] = {0}, sActorGuard0B[3] = {0}, sActorGuard0C[3] = {0}, sActorGuard0D[3] = {0}, sActorGuard0E[3] = {0}, sActorGuard0F[3] = {0};
static u32 sActorGuard10[3] = {0}, sActorGuard11[3] = {0}, sActorGuard12[3] = {0}, sActorGuard13[3] = {0}, sActorGuard14[3] = {0}, sActorGuard15[3] = {0}, sActorGuard16[3] = {0}, sActorGuard17[3] = {0}, sActorGuard18[3] = {0}, sActorGuard19[3] = {0}, sActorGuard1A[3] = {0}, sActorGuard1B[3] = {0}, sActorGuard1C[3] = {0}, sActorGuard1D[3] = {0}, sActorGuard1E[3] = {0}, sActorGuard1F[3] = {0};
static u32 sActorGuard20[3] = {0}, sActorGuard21[3] = {0}, sActorGuard22[3] = {0}, sActorGuard23[3] = {0}, sActorGuard24[3] = {0}, sActorGuard25[3] = {0}, sActorGuard26[3] = {0}, sActorGuard27[3] = {0}, sActorGuard28[3] = {0}, sActorGuard29[3] = {0}, sActorGuard2A[3] = {0}, sActorGuard2B[3] = {0}, sActorGuard2C[3] = {0}, sActorGuard2D[3] = {0}, sActorGuard2E[3] = {0}, sActorGuard2F[3] = {0};
static u32 sActorGuard30[3] = {0}, sActorGuard31[3] = {0}, sActorGuard32[3] = {0}, sActorGuard33[3] = {0}, sActorGuard34[3] = {0}, sActorGuard35[3] = {0}, sActorGuard36[3] = {0}, sActorGuard37[3] = {0}, sActorGuard38[3] = {0}, sActorGuard39[3] = {0}, sActorGuard3A[3] = {0}, sActorGuard3B[3] = {0}, sActorGuard3C[3] = {0}, sActorGuard3D[3] = {0}, sActorGuard3E[3] = {0}, sActorGuard3F[3] = {0};
static u32 sActorGuard40[3] = {0}, sActorGuard41[3] = {0}, sActorGuard42[3] = {0}, sActorGuard43[3] = {0}, sActorGuard44[3] = {0}, sActorGuard45[3] = {0}, sActorGuard46[3] = {0}, sActorGuard47[3] = {0}, sActorGuard48[3] = {0}, sActorGuard49[3] = {0}, sActorGuard4A[3] = {0}, sActorGuard4B[3] = {0}, sActorGuard4C[3] = {0}, sActorGuard4D[3] = {0}, sActorGuard4E[3] = {0}, sActorGuard4F[3] = {0};
static u32 sActorGuard50[3] = {0}, sActorGuard51[3] = {0}, sActorGuard52[3] = {0}, sActorGuard53[3] = {0}, sActorGuard54[3] = {0}, sActorGuard55[3] = {0}, sActorGuard56[3] = {0}, sActorGuard57[3] = {0}, sActorGuard58[3] = {0}, sActorGuard59[3] = {0}, sActorGuard5A[3] = {0}, sActorGuard5B[3] = {0}, sActorGuard5C[3] = {0}, sActorGuard5D[3] = {0}, sActorGuard5E[3] = {0}, sActorGuard5F[3] = {0};
static u32 sActorGuard60[3] = {0}, sActorGuard61[3] = {0}, sActorGuard62[3] = {0}, sActorGuard63[3] = {0}, sActorGuard64[3] = {0}, sActorGuard65[3] = {0}, sActorGuard66[3] = {0}, sActorGuard67[3] = {0}, sActorGuard68[3] = {0}, sActorGuard69[3] = {0}, sActorGuard6A[3] = {0}, sActorGuard6B[3] = {0}, sActorGuard6C[3] = {0}, sActorGuard6D[3] = {0}, sActorGuard6E[3] = {0}, sActorGuard6F[3] = {0};
static u32 sActorGuard70[3] = {0}, sActorGuard71[3] = {0}, sActorGuard72[3] = {0}, sActorGuard73[3] = {0}, sActorGuard74[3] = {0}, sActorGuard75[3] = {0}, sActorGuard76[3] = {0}, sActorGuard77[3] = {0}, sActorGuard78[3] = {0}, sActorGuard79[3] = {0}, sActorGuard7A[3] = {0}, sActorGuard7B[3] = {0}, sActorGuard7C[3] = {0}, sActorGuard7D[3] = {0}, sActorGuard7E[3] = {0}, sActorGuard7F[3] = {0};
static u32 sActorGuard80[3] = {0}, sActorGuard81[3] = {0}, sActorGuard82[3] = {0}, sActorGuard83[3] = {0}, sActorGuard84[3] = {0}, sActorGuard85[3] = {0}, sActorGuard86[3] = {0}, sActorGuard87[3] = {0}, sActorGuard88[3] = {0}, sActorGuard89[3] = {0}, sActorGuard8A[3] = {0}, sActorGuard8B[3] = {0}, sActorGuard8C[3] = {0}, sActorGuard8D[3] = {0}, sActorGuard8E[3] = {0}, sActorGuard8F[3] = {0};
static u32 sActorGuard90[3] = {0}, sActorGuard91[3] = {0}, sActorGuard92[3] = {0}, sActorGuard93[3] = {0}, sActorGuard94[3] = {0}, sActorGuard95[3] = {0}, sActorGuard96[3] = {0}, sActorGuard97[3] = {0}, sActorGuard98[3] = {0}, sActorGuard99[3] = {0}, sActorGuard9A[3] = {0}, sActorGuard9B[3] = {0}, sActorGuard9C[3] = {0}, sActorGuard9D[3] = {0}, sActorGuard9E[3] = {0}, sActorGuard9F[3] = {0};
static u32 sActorGuardA0[3] = {0}, sActorGuardA1[3] = {0}, sActorGuardA2[3] = {0}, sActorGuardA3[3] = {0}, sActorGuardA4[3] = {0}, sActorGuardA5[3] = {0}, sActorGuardA6[3] = {0}, sActorGuardA7[3] = {0}, sActorGuardA8[3] = {0}, sActorGuardA9[3] = {0}, sActorGuardAA[3] = {0}, sActorGuardAB[3] = {0}, sActorGuardAC[3] = {0}, sActorGuardAD[3] = {0}, sActorGuardAE[3] = {0}, sActorGuardAF[3] = {0};
static u32 sActorGuardB0[3] = {0}, sActorGuardB1[3] = {0}, sActorGuardB2[3] = {0}, sActorGuardB3[3] = {0}, sActorGuardB4[3] = {0}, sActorGuardB5[3] = {0}, sActorGuardB6[3] = {0}, sActorGuardB7[3] = {0}, sActorGuardB8[3] = {0}, sActorGuardB9[3] = {0}, sActorGuardBA[3] = {0}, sActorGuardBB[3] = {0}, sActorGuardBC[3] = {0}, sActorGuardBD[3] = {0}, sActorGuardBE[3] = {0}, sActorGuardBF[3] = {0};
static u32 sActorGuardC0[3] = {0}, sActorGuardC1[3] = {0}, sActorGuardC2[3] = {0}, sActorGuardC3[3] = {0}, sActorGuardC4[3] = {0}, sActorGuardC5[3] = {0}, sActorGuardC6[3] = {0}, sActorGuardC7[3] = {0}, sActorGuardC8[3] = {0}, sActorGuardC9[3] = {0}, sActorGuardCA[3] = {0}, sActorGuardCB[3] = {0}, sActorGuardCC[3] = {0}, sActorGuardCD[3] = {0}, sActorGuardCE[3] = {0}, sActorGuardCF[3] = {0};
static u32 sActorGuardD0[3] = {0}, sActorGuardD1[3] = {0}, sActorGuardD2[3] = {0}, sActorGuardD3[3] = {0}, sActorGuardD4[3] = {0}, sActorGuardD5[3] = {0}, sActorGuardD6[3] = {0}, sActorGuardD7[3] = {0}, sActorGuardD8[3] = {0}, sActorGuardD9[3] = {0}, sActorGuardDA[3] = {0}, sActorGuardDB[3] = {0}, sActorGuardDC[3] = {0}, sActorGuardDD[3] = {0}, sActorGuardDE[3] = {0}, sActorGuardDF[3] = {0};
static u32 sActorGuardE0[3] = {0}, sActorGuardE1[3] = {0}, sActorGuardE2[3] = {0}, sActorGuardE3[3] = {0}, sActorGuardE4[3] = {0}, sActorGuardE5[3] = {0}, sActorGuardE6[3] = {0}, sActorGuardE7[3] = {0}, sActorGuardE8[3] = {0}, sActorGuardE9[3] = {0}, sActorGuardEA[3] = {0}, sActorGuardEB[3] = {0}, sActorGuardEC[3] = {0}, sActorGuardED[3] = {0}, sActorGuardEE[3] = {0}, sActorGuardEF[3] = {0};
static u32 sActorGuardF0[3] = {0}, sActorGuardF1[3] = {0}, sActorGuardF2[3] = {0}, sActorGuardF3[3] = {0}, sActorGuardF4[3] = {0}, sActorGuardF5[3] = {0}, sActorGuardF6[3] = {0}, sActorGuardF7[3] = {0}, sActorGuardF8[3] = {0}, sActorGuardF9[3] = {0}, sActorGuardFA[3] = {0}, sActorGuardFB[3] = {0}, sActorGuardFC[3] = {0}, sActorGuardFD[3] = {0}, sActorGuardFE[3] = {0}, sActorGuardFF[3] = {0};
static Sound3DActor lbl_8036F840[0x100] = {0};

#define SETUP_ACTOR(high, low) \
    __ct__Q34nw4r3snd12Sound3DActorFRQ34nw4r3snd18SoundArchivePlayerRQ34nw4r3snd14Sound3DManager( \
        &lbl_8036F840[0x##high##low], &Sdy_SoundArchivePlayer, &lbl_8036E8F8); \
    __register_global_object(&lbl_8036F840[0x##high##low], (void *)nw4r_snd_Sound3DActor_dtor, sActorGuard##high##low);
#define FOR_16(DO, high) \
    DO(high, 0) DO(high, 1) DO(high, 2) DO(high, 3) DO(high, 4) DO(high, 5) DO(high, 6) DO(high, 7) \
    DO(high, 8) DO(high, 9) DO(high, A) DO(high, B) DO(high, C) DO(high, D) DO(high, E) DO(high, F)
#define FOR_256(DO) \
    FOR_16(DO, 0) FOR_16(DO, 1) FOR_16(DO, 2) FOR_16(DO, 3) FOR_16(DO, 4) FOR_16(DO, 5) FOR_16(DO, 6) FOR_16(DO, 7) \
    FOR_16(DO, 8) FOR_16(DO, 9) FOR_16(DO, A) FOR_16(DO, B) FOR_16(DO, C) FOR_16(DO, D) FOR_16(DO, E) FOR_16(DO, F)
/* Start-up code of the file: constructs the request table, the archive player, the 3D manager, four listeners,
 * the 3D calculation and 256 actors, and registers their destructors. */
void __sinit_sdy_play_cpp(void) {
    __construct_array(Sdy_RequestTable, (void *)fn_801F04D4, (void *)dtor_801E5C80, sizeof(SdyReq), 0x100);
    __register_global_object(NULL, (void *)Sdy_RequestTable_atexit, sRequestTableGuard);
    nw4r_snd_SoundArchivePlayer_ctor(&Sdy_SoundArchivePlayer);
    __register_global_object(&Sdy_SoundArchivePlayer, (void *)nw4r_snd_SoundArchivePlayer_dtorWrapper, sArchivePlayerGuard);
    nw4r_snd_Sound3DManager_ctor(&lbl_8036E8F8);
    __register_global_object(&lbl_8036E8F8, (void *)__dt__Q34nw4r3snd14Sound3DManagerFv, s3DManagerGuard);
    __construct_array(lbl_8036E930, (void *)Sdy_Listener_ctor, (void *)Sdy_Listener_dtor, sizeof(SdyListener), 4);
    __register_global_object(NULL, (void *)fn_801F0628, sListenersGuard);
    __ct__Q34nw4r3snd13Sound3DEngineFv(gPositionalEngine);
    gPositionalEngine[0] = (u32)Sdy_Sound3DEngine_vtable;
    __register_global_object(gPositionalEngine, (void *)Sdy_Sound3DEngine_dtor, sEngineGuard);
    /* the 256 actors were written out one by one in the original */
    FOR_256(SETUP_ACTOR)
}
}
#pragma cplusplus reset
