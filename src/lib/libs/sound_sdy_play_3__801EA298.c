/* lib/libs/sound_sdy_play_3__801EA298.c: Sdy_ExecuteRequests. Belongs to lib/libs/sound_sdy_play_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801EA298 size 0x740 likely: jump table 802A21EC, then SoundArchivePlayer Update */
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

/* nw4r::snd::SoundPlayer */
typedef struct SoundPlayerCounts {
    /* 0x00 */ s32 playing;
    /* 0x04 */ u8 unk4[0x20];
    /* 0x24 */ s32 playable;
} SoundPlayerCounts;

u32 Sdy_GetIdNumber(u32 soundId);
void OSLockMutex(OSMutex *mutex);
void OSUnlockMutex(OSMutex *mutex);
extern s32 Sdy_ListenerCount;
void Sdy_FreeToHeap(void *p);
void Sdy_ClearRequest(SdyReq *req);
s32 Sdy_SetEffectPreset(SdyReq *req);
struct AxManager *GetInstance__Q44nw4r3snd6detail9AxManagerFv(void);
void nw4r_snd_BasicSound_Stop(struct NwBasicSound *self, s32 fadeFrames);
void nw4r_snd_BasicSound_SetPan(struct NwBasicSound *self, f32 pan);
void nw4r_snd_BasicSound_Pause(struct NwBasicSound *self, s32 pause, s32 frames);
s32 nw4r_snd_SoundStartable_detail_StartSound(void *self, SoundHandle *handle, u32 soundId, void *startInfo);
extern s32 lbl_803B2848; /* voices kept free */
struct NwSoundPlayer *nw4r_snd_SoundArchivePlayer_GetSoundPlayer(SoundArchivePlayer *self, u32 playerNo);
void SetOutputMode__Q44nw4r3snd6detail9AxManagerFQ34nw4r3snd10OutputMode(struct AxManager *self, s32 mode);
extern s32 lbl_803B2844;
extern s32 lbl_803B284C;
void Panic__Q24nw4r2dbFPCciPCce(const char *file, int line, const char *format, ...);
void Erase__Q44nw4r2ut6detail12LinkListImplFPQ34nw4r2ut12LinkListNode(LinkList *self, LinkListNode *node);
void nw4r_snd_BasicSound_SetPitch(struct NwBasicSound *self, f32 pitch);
void nw4r_snd_SoundPlayer_StopAllSound(struct NwSoundPlayer *self, s32 fadeFrames);
void nw4r_snd_SoundArchivePlayer_Update(SoundArchivePlayer *self);
void PrepareReset__Q44nw4r3snd6detail9AxManagerFv(struct AxManager *self);
void WaitForResetReady__Q34nw4r3snd11SoundSystemFv(void);
s32 Sdy_GetState(void);
volatile u8 *Sdy_GetResetFlag(void);
extern s8 lbl_803B2840; /* 1 = 3D sound set up */
extern void *lbl_803B283C; /* memory of the 3D manager */
void Sdy_UpdatePlayingList(void);
void Sdy_ExecPlay(SdyReq *req);
void Sdy_ExecPlay3D(SdyReq *req);
void Sdy_Exec10(SdyReq *req);
void Sdy_ExecStartHeld(SdyReq *self);
void Sdy_ExecStop(SdyReq *self);
void Sdy_ExecStopCategory(SdyReq *self);
s32 Sdy_ExecSetPosition(SdyReq *self);
s32 Sdy_ExecSetListener(SdyReq *req);
s32 Sdy_ExecSetVolume(SdyReq *self);
s32 Sdy_ExecSetCategoryVolume(SdyReq *self);
s32 Sdy_ExecClearEffect(SdyReq *req);
s32 Sdy_ExecSetFxSend(SdyReq *self);
s32 Sdy_Exec18(SdyReq *self);
s32 Sdy_ExecPauseAll(SdyReq *self);
s32 Sdy_ExecSetListenerNum(SdyReq *req);
s32 Sdy_Exec1E(SdyReq *self);
void Sdy_ExecConnectRemoteSpeaker(SdyReq *req);
void Sdy_ExecDisconnectRemoteSpeaker(SdyReq *req);
s32 Sdy_ExecFade(SdyReq *self);
s32 Sdy_SetAuxLevel(SdyReq *req);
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
static u32 sActorsGuard[0x100][3] = {0}; /* one for each actor */
static Sound3DActor lbl_8036F840[0x100] = {0};

/* Sdy_Lock and Sdy_Unlock of this file, built in */
static inline void Sdy_Lock_(void) {
    OSLockMutex(&Sdy_Mutex);
}
static inline void Sdy_Unlock_(void) {
    OSUnlockMutex(&Sdy_Mutex);
}
static inline void SoundHandle_Stop(SoundHandle *self, s32 fadeFrames) {
    if (self->sound != NULL) {
        nw4r_snd_BasicSound_Stop(self->sound, fadeFrames);
    }
}
static inline void SoundHandle_SetPan(SoundHandle *self, f32 pan) {
    if (self->sound != NULL) {
        nw4r_snd_BasicSound_SetPan(self->sound, pan);
    }
}
static inline void SoundHandle_Pause(SoundHandle *self, s32 pause, s32 frames) {
    if (self->sound != NULL) {
        nw4r_snd_BasicSound_Pause(self->sound, pause, frames);
    }
}
static inline void StopRequest(SdyReq *req, s32 fadeFrames) {
    Sdy_Lock_();
    SoundHandle_Stop(&req->sound, fadeFrames);
    Sdy_Unlock_();
}
static inline void PauseRequest(SdyReq *req, s32 pause, s32 frames) {
    Sdy_Lock_();
    SoundHandle_Pause(&req->sound, pause != 0, frames);
    Sdy_Unlock_();
}
static inline void SetOutputMode(s32 mode) {
    Sdy_Lock_();
    SetOutputMode__Q44nw4r3snd6detail9AxManagerFQ34nw4r3snd10OutputMode(GetInstance__Q44nw4r3snd6detail9AxManagerFv(), mode);
    Sdy_Unlock_();
}
/* nw4r::snd::Sound3DManager::TakeOutListener under the lock */
static inline void TakeOutListener(Sound3DListener *listener) {
    Sdy_Lock_();
    if (listener == NULL) {
        Panic__Q24nw4r2dbFPCciPCce("LinkList.h", 0x233, "NW4R:Pointer must not be NULL (p)");
    }
    Erase__Q44nw4r2ut6detail12LinkListImplFPQ34nw4r2ut12LinkListNode(&lbl_8036E8F8.listeners2, &listener->link);
    Sdy_Unlock_();
}
static inline void Shutdown3D(void) {
    s32 i;
    if (lbl_803B2840 != 0) {
        lbl_803B2840 = 0;
        for (i = 0; i < Sdy_ListenerCount; i++) {
            Sound3DListener *listener = &lbl_8036E930[i].listener;
            TakeOutListener(listener);
        }
        Sdy_FreeToHeap(lbl_803B283C);
    }
}
static inline void PrepareSound(SdyReq *req, u32 number) {
    Sdy_Lock_();
    nw4r_snd_SoundStartable_detail_StartSound(Sdy_SoundArchivePlayer.startable, &req->sound, number, NULL);
    if (req->position.x != 0.0f) { /* a plain sound keeps its pan here */
        SoundHandle_SetPan(&req->sound, req->position.x);
    }
    Sdy_Unlock_();
}
static inline void StopAllPlayers(SdyReq *self) {
    u32 player;
    for (player = 0; player <= 9; player++) {
        Sdy_Lock_();
        nw4r_snd_SoundPlayer_StopAllSound(nw4r_snd_SoundArchivePlayer_GetSoundPlayer(&Sdy_SoundArchivePlayer, player), self->arg);
        Sdy_Unlock_();
    }
}
static inline void StopPlayer(SdyReq *self) {
    s32 i;
    for (i = 0; i < 0x100; i++) {
        SdyReq *req = &Sdy_RequestTable[i];
        if (self->playerNo == req->playerNo && (req->type == 2 || req->type == 3) && req->handle != 0 && req->state == 4) {
            StopRequest(req, 0);
        }
    }
}
static inline void SoundHandle_SetPitch(SoundHandle *self, f32 pitch) {
    if (self->sound != NULL) {
        nw4r_snd_BasicSound_SetPitch(self->sound, pitch);
    }
}
static inline void PauseByHandle(SdyReq *self) {
    s32 i;
    for (i = 0; i < 0x100; i++) {
        SdyReq *req = &Sdy_RequestTable[i];
        if (self->handle == req->handle && (req->state == 4 || req->type == 2 || req->type == 3 || req->type == 0xF || req->type == 0x10)) {
            s32 pause = self->arg;
            PauseRequest(&Sdy_RequestTable[i], pause, 1);
            return;
        }
    }
}
static inline void SetPitchByHandle(SdyReq *self) {
    s32 i;
    for (i = 0; i < 0x100; i++) {
        SdyReq *req = &Sdy_RequestTable[i];
        if (self->handle == req->handle && (req->state == 4 || req->type == 2 || req->type == 3 || req->type == 0xF || req->type == 0x10)) {
            Sdy_Lock_();
            SoundHandle_SetPitch(&Sdy_RequestTable[i].sound, self->volume);
            Sdy_Unlock_();
            return;
        }
    }
}
static inline void SetPanByHandle(SdyReq *self) {
    s32 i;
    for (i = 0; i < 0x100; i++) {
        SdyReq *req = &Sdy_RequestTable[i];
        if (self->handle == req->handle && (req->state == 4 || req->type == 2 || req->type == 0xF || req->type == 0x11)) {
            Sdy_Lock_();
            SoundHandle_SetPan(&Sdy_RequestTable[i].sound, self->volume);
            Sdy_Unlock_();
            return;
        }
    }
}
static inline SoundPlayerCounts *GetPlayerCounts(u32 playerNo) {
    return (SoundPlayerCounts *)nw4r_snd_SoundArchivePlayer_GetSoundPlayer(&Sdy_SoundArchivePlayer, playerNo);
}
static inline void SetOutputModeByOrder(SdyReq *self) {
    s32 outputMode;
    switch (self->arg) {
    case 0:
        outputMode = 0;
        break;
    case 1:
        outputMode = 1;
        break;
    case 2:
        outputMode = 2;
        break;
    case 3:
        outputMode = 3;
        break;
    }
    SetOutputMode(outputMode);
}

/* Sound thread: carries out all requests of the table, then updates the archive player and the list of playing
 * sounds. Most requests are done at once and cleared; those for a sound stay as long as it plays. */
void Sdy_ExecuteRequests(void) {
    u32 i;
    s32 playing;
    for (i = 0; i < 0x100; i++) {
        SdyReq *req = &Sdy_RequestTable[i];
        switch (req->type) {
        /* 2 and 3: start a sound, plain or at a position; only new ones (state 1) */
        case 2:
            if (req->state == 1) {
                Sdy_ExecPlay(req);
            }
            break;
        case 3:
            if (req->state == 1) {
                Sdy_ExecPlay3D(req);
            }
            break;
        /* 0xF and 0x10: load a sound without starting it (state 2 = being prepared); 0x11 starts it */
        case 0xf:
            if (req->state == 1) {
                PrepareSound(req, Sdy_GetIdNumber(req->soundId));
                req->state = 2;
            }
            break;
        case 0x10:
            if (req->state == 1) {
                Sdy_Exec10(req);
            }
            break;
        case 0x11:
            Sdy_ExecStartHeld(req);
            Sdy_ClearRequest(req);
            break;
        case 4:
            Sdy_ExecStop(req);
            Sdy_ClearRequest(req);
            break;
        /* parts of the shut-down */
        case 7:
            Shutdown3D();
            Sdy_ClearRequest(req);
            break;
        case 8:
            *Sdy_GetResetFlag() = 0;
            Sdy_ClearRequest(req);
            break;
        /* stop all sounds, but only when the driver is in state 1 (ready) */
        case 0xA:
            switch (Sdy_GetState()) {
            case 0:
                break;
            case 1:
                StopAllPlayers(req);
                break;
            case 2:
                break;
            }
            Sdy_ClearRequest(req);
            break;
        case 0xB:
            StopPlayer(req);
            Sdy_ClearRequest(req);
            break;
        case 0xc:
            Sdy_ExecStopCategory(req);
            Sdy_ClearRequest(req);
            break;
        case 0xd:
            Sdy_ExecSetPosition(req);
            Sdy_ClearRequest(req);
            break;
        case 0xe:
            Sdy_ExecSetListener(req);
            Sdy_ClearRequest(req);
            break;
        /* 0x12 and 0x13: volume; 0x14 to 0x16: reverb; 0x17 to 0x19: pause */
        case 0x12:
            Sdy_ExecSetVolume(req);
            Sdy_ClearRequest(req);
            break;
        case 0x13:
            Sdy_ExecSetCategoryVolume(req);
            Sdy_ClearRequest(req);
            break;
        case 0x14:
            Sdy_ExecClearEffect(req);
            Sdy_ClearRequest(req);
            break;
        case 0x15:
            Sdy_ExecSetFxSend(req);
            Sdy_ClearRequest(req);
            break;
        case 0x16:
            Sdy_SetEffectPreset(req);
            Sdy_ClearRequest(req);
            break;
        case 0x17:
            PauseByHandle(req);
            Sdy_ClearRequest(req);
            break;
        case 0x18:
            Sdy_Exec18(req);
            Sdy_ClearRequest(req);
            break;
        case 0x19:
            Sdy_ExecPauseAll(req);
            Sdy_ClearRequest(req);
            break;
        /* pitch; the value travels in the volume field */
        case 0x1A:
            SetPitchByHandle(req);
            Sdy_ClearRequest(req);
            break;
        case 0x1d:
            Sdy_ExecSetListenerNum(req);
            Sdy_ClearRequest(req);
            break;
        case 0x1e:
            Sdy_Exec1E(req);
            Sdy_ClearRequest(req);
            break;
        case 0x1F:
            SetOutputModeByOrder(req);
            Sdy_ClearRequest(req);
            break;
        case 0x20:
            Sdy_ExecConnectRemoteSpeaker(req);
            Sdy_ClearRequest(req);
            break;
        case 0x21:
            Sdy_ExecDisconnectRemoteSpeaker(req);
            Sdy_ClearRequest(req);
            break;
        case 0x22:
            Sdy_ExecFade(req);
            Sdy_ClearRequest(req);
            break;
        /* prepare the audio hardware for a reset of the console and wait until it is silent */
        case 0x23:
            Sdy_Lock_();
            PrepareReset__Q44nw4r3snd6detail9AxManagerFv(GetInstance__Q44nw4r3snd6detail9AxManagerFv());
            WaitForResetReady__Q34nw4r3snd11SoundSystemFv();
            Sdy_Unlock_();
            Sdy_ClearRequest(req);
            break;
        case 0x24:
            Sdy_SetAuxLevel(req);
            Sdy_ClearRequest(req);
            break;
        case 0x25:
            SetPanByHandle(req);
            Sdy_ClearRequest(req);
            break;
        }
    }
    Sdy_Lock_();
    /* one step of the sound library, then drop the requests whose sound has ended */
    nw4r_snd_SoundArchivePlayer_Update(&Sdy_SoundArchivePlayer);
    Sdy_Unlock_();
    Sdy_UpdatePlayingList();
    /* count how many sounds can still be started on players 1 and 9 */
    if (Sdy_GetState() == 1) {
        Sdy_Lock_();
        lbl_803B2848 = GetPlayerCounts(1)->playing;
        lbl_803B2844 = GetPlayerCounts(1)->playable;
        lbl_803B2844 -= lbl_803B2848;
        playing = GetPlayerCounts(9)->playing;
        lbl_803B284C = GetPlayerCounts(9)->playable - playing;
        Sdy_Unlock_();
    }
}
}
#pragma cplusplus reset
