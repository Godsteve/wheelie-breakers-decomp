/* lib/libs/sound_sdy_effect.c  0x801E5990-0x801E5C80. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 801E5990 size 0x2F0 proven: own function-name string */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma use_lmw_stmw off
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

typedef struct FxReverbHi { /* size 0x18C */
    /* 0x000 */ void *vtable;
    /* 0x004 */ u8 unk4[0x188];
} FxReverbHi;

/* nw4r::snd::FxReverbHi::ReverbHiParam */
typedef struct SdyReverbParam { /* size 0x2C */
    /* 0x00 */ f32 preDelayTime;
    /* 0x04 */ f32 fusedTime;
    /* 0x08 */ f32 coloration;
    /* 0x0C */ f32 damping;
    /* 0x10 */ f32 crosstalk;
    /* 0x14 */ f32 outGain;
    /* 0x18 */ s32 earlyMode;
    /* 0x1C */ f32 preDelayTimeMax;
    /* 0x20 */ s32 fusedMode;
    /* 0x24 */ f32 earlyGain;
    /* 0x28 */ f32 fusedGain;
} SdyReverbParam;

/* the one reverb of the driver */
typedef struct SdyEffect { /* size 0x1D0 */
    /* 0x000 */ volatile u8 active;
    /* 0x004 */ FxReverbHi reverb;
    /* 0x190 */ SdyReverbParam param;
    /* 0x1BC */ void *memory;
    /* 0x1C0 */ s32 bus;
    /* 0x1C4 */ s32 unk1C4;
    /* 0x1C8 */ u32 memorySize;
    /* 0x1CC */ s32 preset;
} SdyEffect;

#define SDY_SLEEP_MS(ms) OSSleepTicks((s64)(ms) * (*(u32 *)0x800000F8 / 4 / 1000))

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

#define TEXT_REVERB_NO_MEMORY (lbl_80262CB0 + 0xD) /* "SOUND ERROR: Sdy_InitEffectProcess_2. Can't Get Reverbmem\n" */

#define TEXT_REVERB_ASSIGN (lbl_80262CB0 + 0x48) /* "SOUND ERROR: Sdy_InitEffectProcess_2. AssignWorkBuffer miss!\n" */

#define TEXT_REVERB_APPEND (lbl_80262CB0 + 0x86) /* "SOUND ERROR: Sdy_InitEffectProcess_2. AppendEffect miss!\n" */

void Sdy_Lock(void);
void Sdy_Unlock(void);
extern SdyEffect lbl_80340328;
void *Sdy_AllocFromHeap_Align(u32 size, s32 align);
s32 Sdy_SetEffectPreset(SdyReq *req);
struct AxManager *GetInstance__Q44nw4r3snd6detail9AxManagerFv(void);
void ClearEffect__Q44nw4r3snd6detail9AxManagerFQ34nw4r3snd6AuxBusi(struct AxManager *self, s32 bus, s32 frames);
void DetachSound__Q34nw4r3snd11SoundHandleFv(SoundHandle *self);
void OSSleepTicks(s64 ticks);
void OSPanic(const char *file, int line, const char *format, ...);
extern const char lbl_80262CB0[]; /* string pool of this file: file name first */
void Panic__Q24nw4r2dbFPCciPCce(const char *file, int line, const char *format, ...);
void SetParam__Q34nw4r3snd10FxReverbHiFRCQ44nw4r3snd6detail15FxReverbHiParam(FxReverbHi *self, SdyReverbParam *param);
u32 nw4r_snd_FxReverbHi_GetRequiredMemSize(FxReverbHi *self);
bool AppendEffect__Q44nw4r3snd6detail9AxManagerFQ34nw4r3snd6AuxBusPQ34nw4r3snd6FxBase(struct AxManager *self, s32 bus, FxReverbHi *effect);

/* 1 = the effect of this bus has faded out */
static inline s32 AxManager_IsFinishedClearEffect(AxManager *self, s32 bus) {
    s32 valid = 0;
    if (bus >= 0 && bus < 3) {
        valid = 1;
    }
    if (!valid) {
        Panic__Q24nw4r2dbFPCciPCce("AxManager.h", 0x6A, "bus is out of bounds(%d)\n%d <= bus < %d not satisfied.", bus, 0, 3);
    }
    return self->busFade[bus].counter >= self->busFade[bus].frames;
}
static inline void WaitEffectCleared(s32 bus) {
    while (!AxManager_IsFinishedClearEffect(GetInstance__Q44nw4r3snd6detail9AxManagerFv(), bus)) {
        SDY_SLEEP_MS(17);
    }
}
/* nw4r::snd::FxReverbHi::AssignWorkBuffer, virtual function 0x1C */
class FxReverbHiV {
public:
    virtual void f08();
    virtual void f0C();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual s32 AssignWorkBuffer(void *buffer, u32 size);
};
static inline s32 FxReverbHi_AssignWorkBuffer(FxReverbHi *self, void *buffer, u32 size) {
    return ((FxReverbHiV *)self)->AssignWorkBuffer(buffer, size);
}
/* a request made here (its destructor, built in like a static inline function, lets go of the sound) */
class EffectOrder : public SdyReq {
public:
    EffectOrder() {
        sound.sound = NULL;
    }
    ~EffectOrder() {
        DetachSound__Q34nw4r3snd11SoundHandleFv(&sound);
    }
};

/* Sets up the reverb effect of the sound driver: parameters, work memory and registration with the audio
 * system, then the start preset 14. Returns 0, or -1 after an error message. */
s32 Sdy_InitEffectProcess(void) {
    bool appended;
    lbl_80340328.active = 0;
    /* start values; the preset below sets the ones in use */
    lbl_80340328.param.earlyMode = 5;
    lbl_80340328.param.preDelayTimeMax = 0.14f;
    lbl_80340328.param.preDelayTime = 0.01f;
    lbl_80340328.param.fusedMode = 5;
    lbl_80340328.param.fusedTime = 1.6f;
    lbl_80340328.param.coloration = 0.6f;
    lbl_80340328.param.damping = 0.4f;
    lbl_80340328.param.crosstalk = 0.1f;
    lbl_80340328.param.earlyGain = 0.0f;
    lbl_80340328.param.fusedGain = 1.0f;
    lbl_80340328.param.outGain = 0.9f;
    Sdy_Lock();
    /* remove old effects from all three effect channels and wait until they are gone */
    ClearEffect__Q44nw4r3snd6detail9AxManagerFQ34nw4r3snd6AuxBusi(GetInstance__Q44nw4r3snd6detail9AxManagerFv(), 0, 0);
    WaitEffectCleared(0);
    ClearEffect__Q44nw4r3snd6detail9AxManagerFQ34nw4r3snd6AuxBusi(GetInstance__Q44nw4r3snd6detail9AxManagerFv(), 1, 0);
    WaitEffectCleared(1);
    ClearEffect__Q44nw4r3snd6detail9AxManagerFQ34nw4r3snd6AuxBusi(GetInstance__Q44nw4r3snd6detail9AxManagerFv(), 2, 0);
    WaitEffectCleared(2);
    Sdy_Unlock();
    lbl_80340328.unk1C4 = 0;
    lbl_80340328.bus = 0;
    Sdy_Lock();
    SetParam__Q34nw4r3snd10FxReverbHiFRCQ44nw4r3snd6detail15FxReverbHiParam(&lbl_80340328.reverb, &lbl_80340328.param);
    /* the effect says how much memory it needs */
    lbl_80340328.memorySize = nw4r_snd_FxReverbHi_GetRequiredMemSize(&lbl_80340328.reverb);
    Sdy_Unlock();
    lbl_80340328.memory = Sdy_AllocFromHeap_Align(lbl_80340328.memorySize, 0x20);
    if (lbl_80340328.memory == NULL) {
        OSPanic(lbl_80262CB0, 280, TEXT_REVERB_NO_MEMORY);
        return -1;
    }
    Sdy_Lock();
    if (!FxReverbHi_AssignWorkBuffer(&lbl_80340328.reverb, lbl_80340328.memory, lbl_80340328.memorySize)) {
        Sdy_Unlock();
        OSPanic(lbl_80262CB0, 288, TEXT_REVERB_ASSIGN);
        return -1;
    }
    /* attach the reverb to effect channel 0 */
    appended = AppendEffect__Q44nw4r3snd6detail9AxManagerFQ34nw4r3snd6AuxBusPQ34nw4r3snd6FxBase(GetInstance__Q44nw4r3snd6detail9AxManagerFv(), lbl_80340328.bus, &lbl_80340328.reverb);
    Sdy_Unlock();
    if (appended != true) {
        OSPanic(lbl_80262CB0, 297, TEXT_REVERB_APPEND);
        return -1;
    }
    {
        EffectOrder order;
        /* preset 14 with volume 0 */
        order.arg = 14;
        order.volume = 0.0f;
        lbl_80340328.preset = 14;
        Sdy_SetEffectPreset(&order);
        lbl_80340328.active = 1;
    }
    return 0;
}
}
#pragma cplusplus reset
#pragma pop
