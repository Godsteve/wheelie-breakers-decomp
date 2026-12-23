/* lib/libs/sound_sdy_effect_3.c  0x801E61C0-0x801E72E0. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 801E61C0 size 0x84 likely: case 0x16 of accept table */
typedef struct SdyVec3 {
    f32 x, y, z;
} SdyVec3;

/* one slot of the ring that carries orders from the game threads to the sound thread; volatile because both use it */
typedef struct SdyCmd { /* size 0x144 */
    /* 0x000 */ volatile u32 type;
    /* 0x004 */ volatile u32 handle;
    /* 0x008 */ volatile u8 playerNo;
    /* 0x00C */ volatile s32 arg;            /* fade frames, group, mode ... depends on type */
    /* 0x010 */ volatile u32 soundId;
    /* 0x014 */ volatile f32 volume;
    /* 0x018 */ volatile char name[0x100];
    /* 0x118 */ SdyVec3 position;
    /* 0x124 */ SdyVec3 target;
    /* 0x130 */ SdyVec3 up;
    /* 0x13C */ volatile s32 extraArg;
    /* 0x140 */ volatile u8 auxLevel;
} SdyCmd;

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
    /* 0x1C */ struct NwBasicSound *sound; /* nw4r SoundHandle */
    /* 0x20 */ struct NwSound3DActor *actor;
    /* 0x24 */ SdyVec3 position;
    /* 0x30 */ SdyVec3 target;
    /* 0x3C */ SdyVec3 up;
    /* 0x48 */ volatile u32 flags;
    /* 0x4C */ volatile u8 auxLevel;
} SdyReq;

SdyReq *Sdy_GetRequestTable(void);
s32 Sdy_IsInvalidPointer(void *p);
s32 Sdy_FindFreeRequest(void);

/* Sound thread: turns the order "choose a reverb preset" into an entry of the request table. Returns 0, or -1
 * when there is no order or no free entry. */
s32 Sdy_AcceptSetEffectPreset(SdyCmd *cmd) {
    SdyReq *table;
    s32 i;
    if (Sdy_IsInvalidPointer(cmd) == -1) {
        return -1;
    }
    i = Sdy_FindFreeRequest();
    if (i == -1) {
        return -1;
    }
    table = Sdy_GetRequestTable();
    table[i].type = cmd->type;
    table[i].arg = cmd->arg;
    table[i].volume = cmd->volume;
    return 0;
}

/* 801E6244 size 0x1048 proven: own function-name string */
#if 0 /* draft, nearly the same, see docs/PATTERNS.md */
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define NULL 0
/* Settings of the system library's effects. What lies in front of them is their work state. */
typedef struct ReverbHi { /* size 0x148 */
    /* 0x000 */ u8 state[0x110];
    /* 0x110 */ s32 earlyMode;
    /* 0x114 */ f32 preDelayTimeMax;
    /* 0x118 */ f32 preDelayTime;
    /* 0x11C */ s32 fusedMode;
    /* 0x120 */ f32 fusedTime;
    /* 0x124 */ f32 coloration;
    /* 0x128 */ f32 damping;
    /* 0x12C */ f32 crosstalk;
    /* 0x130 */ f32 earlyGain;
    /* 0x134 */ f32 fusedGain;
    /* 0x138 */ void *busIn;
    /* 0x13C */ void *busOut;
    /* 0x140 */ f32 outGain;
    /* 0x144 */ f32 sendGain;
} ReverbHi;

typedef struct ReverbStd { /* size 0xE8 */
    /* 0x00 */ u8 state[0xB4];
    /* 0xB4 */ s32 earlyMode;
    /* 0xB8 */ f32 preDelayTimeMax;
    /* 0xBC */ f32 preDelayTime;
    /* 0xC0 */ s32 fusedMode;
    /* 0xC4 */ f32 fusedTime;
    /* 0xC8 */ f32 coloration;
    /* 0xCC */ f32 damping;
    /* 0xD0 */ f32 earlyGain;
    /* 0xD4 */ f32 fusedGain;
    /* 0xD8 */ void *busIn;
    /* 0xDC */ void *busOut;
    /* 0xE0 */ f32 outGain;
    /* 0xE4 */ f32 sendGain;
} ReverbStd;

typedef struct Delay { /* size 0x58 */
    /* 0x00 */ u8 state[0x38];
    /* 0x38 */ f32 delayTimeMax;
    /* 0x3C */ f32 delayTime;
    /* 0x40 */ f32 feedback;
    /* 0x44 */ f32 lowPass;
    /* 0x48 */ void *busIn;
    /* 0x4C */ void *busOut;
    /* 0x50 */ f32 outGain;
    /* 0x54 */ f32 sendGain;
} Delay;

typedef struct Chorus { /* size 0xA0 */
    /* 0x00 */ u8 state[0x80];
    /* 0x80 */ f32 delayTime;
    /* 0x84 */ f32 depth;
    /* 0x88 */ f32 rate;
    /* 0x8C */ f32 feedback;
    /* 0x90 */ void *busIn;
    /* 0x94 */ void *busOut;
    /* 0x98 */ f32 outGain;
    /* 0x9C */ f32 sendGain;
} Chorus;

typedef struct FxReverbHi { /* size 0x18C */
    /* 0x000 */ void *vtable;
    /* 0x004 */ u8 unk4[0x188];
} FxReverbHi;

/* nw4r::snd::detail::FxReverbHiParam */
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


/* one of the 0x100 slots of the sound thread; the game threads look at them too, so the fields are volatile */
typedef struct SdyReq { /* size 0x50 */
    /* 0x00 */ volatile u32 type;
    /* 0x04 */ volatile u32 handle;
    /* 0x08 */ volatile u32 soundId;
    /* 0x0C */ volatile u8 playerNo;
    /* 0x0D */ volatile u8 state;
    /* 0x10 */ volatile u32 preset;             /* the general argument of a request */
    /* 0x14 */ volatile f32 volume;
    /* 0x18 */ u8 unk18[0x38];
} SdyReq;

/* a volume on its way to a new value */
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

/* The variables of this file, in the order in which they lie in memory. */
u8 sUnused[0x10] = {0};
SdyEffect sEffect = {0};
f32 sAuxLevels[4] = {0};
ReverbHi sReverbHi = {0};
u8 sUnused338[0x178] = {0};
ReverbStd sReverbStd = {0};
u8 sUnused598[0x108] = {0};
Delay sDelay = {0};
u8 sUnused6F8[0x60] = {0};
Chorus sChorus = {0};
extern const char lbl_80262CB0[];   /* the messages of this file, the file name first */
extern const char lbl_802A211C[];   /* "bus is out of bounds(%d)\n%d <= bus < %d not satisfied." */
extern const char lbl_802A2154[];   /* "AxManager.h" */
#define ALLOC_FAILED_MESSAGE (lbl_80262CB0 + 0xC0)  /* "SOUND ERROR: Sdy_SetEffectPreset, reverb hi Sdy_AllocFromHeap err..\n" */

void Sdy_Lock(void);
void Sdy_Unlock(void);
void Sdy_FreeToHeap(void *block);
void *Sdy_AllocFromHeap_Align(u32 size, s32 align);
void OSSleepTicks(s64 ticks);
void OSPanic(const char *file, int line, const char *message, ...);
void Panic__Q24nw4r2dbFPCciPCce(const char *file, int line, const char *message, ...);
AxManager *GetInstance__Q44nw4r3snd6detail9AxManagerFv(void);
s32 AppendEffect__Q44nw4r3snd6detail9AxManagerFQ34nw4r3snd6AuxBusPQ34nw4r3snd6FxBase(AxManager *self, s32 bus, FxReverbHi *effect);
void ClearEffect__Q44nw4r3snd6detail9AxManagerFQ34nw4r3snd6AuxBusi(AxManager *self, s32 bus, s32 time);
u32 nw4r_snd_FxReverbHi_GetRequiredMemSize(FxReverbHi *self);
s32 SetParam__Q34nw4r3snd10FxReverbHiFRCQ44nw4r3snd6detail15FxReverbHiParam(FxReverbHi *self, const SdyReverbParam *param);

#define AUX_BUS_NUM        3
#define FIRST_OTHER_PRESET 15           /* the presets below use ReverbHi, the only effect that is really started */
#define TIMER_CLOCK        (*(u32 *)0x800000F8 / 4)
#define MS_TO_TICKS(ms)    ((s64)(ms) * (TIMER_CLOCK / 1000))

static inline void SetReverbHi(ReverbHi *effect, s32 earlyMode, f32 preDelayTimeMax, f32 preDelayTime, s32 fusedMode, f32 fusedTime,
                               f32 coloration, f32 damping, f32 crosstalk, f32 earlyGain, f32 fusedGain) {
    effect->earlyMode = earlyMode;
    effect->preDelayTimeMax = preDelayTimeMax;
    effect->preDelayTime = preDelayTime;
    effect->fusedMode = fusedMode;
    effect->fusedTime = fusedTime;
    effect->coloration = coloration;
    effect->damping = damping;
    effect->crosstalk = crosstalk;
    effect->earlyGain = earlyGain;
    effect->fusedGain = fusedGain;
    effect->busIn = NULL;
    effect->busOut = NULL;
    effect->outGain = 1.0f;
    effect->sendGain = 0.0f;
}

static inline void SetReverbStd(ReverbStd *effect, s32 earlyMode, f32 preDelayTimeMax, f32 preDelayTime, s32 fusedMode, f32 fusedTime,
                                f32 coloration, f32 damping, f32 earlyGain, f32 fusedGain) {
    effect->earlyMode = earlyMode;
    effect->preDelayTimeMax = preDelayTimeMax;
    effect->preDelayTime = preDelayTime;
    effect->fusedMode = fusedMode;
    effect->fusedTime = fusedTime;
    effect->coloration = coloration;
    effect->damping = damping;
    effect->earlyGain = earlyGain;
    effect->fusedGain = fusedGain;
    effect->busIn = NULL;
    effect->busOut = NULL;
    effect->outGain = 1.0f;
    effect->sendGain = 0.0f;
}

/* times in milliseconds */
static inline void SetDelay(Delay *effect, f32 delayTimeMax, f32 delayTime, f32 feedback, f32 lowPass) {
    effect->delayTime = delayTime;
    effect->delayTimeMax = delayTimeMax;
    effect->feedback = feedback;
    effect->lowPass = lowPass;
    effect->busIn = NULL;
    effect->busOut = NULL;
    effect->outGain = 1.0f;
    effect->sendGain = 0.0f;
}

static inline void SetChorus(Chorus *effect, f32 delayTime, f32 depth, f32 rate, f32 feedback) {
    effect->delayTime = delayTime;
    effect->depth = depth;
    effect->rate = rate;
    effect->feedback = feedback;
    effect->busIn = NULL;
    effect->busOut = NULL;
    effect->outGain = 1.0f;
    effect->sendGain = 0.0f;
}

/* The one preset that is a little quieter than the others. It leaves the bus pointers and the send level alone. */
static inline void SetReverbHiStage(ReverbHi *effect, SdyReq *request) {
    switch (request->preset) {
    case 14:
        effect->earlyMode = 5;
        effect->preDelayTimeMax = 0.14f;
        effect->preDelayTime = 0.01f;
        effect->fusedMode = 5;
        effect->fusedTime = 1.6f;
        effect->coloration = 0.6f;
        effect->damping = 0.4f;
        effect->crosstalk = 0.1f;
        effect->earlyGain = 0.0f;
        effect->fusedGain = 1.0f;
        effect->outGain = 0.9f;
        break;
    }
}

/* A check of the sound library, built into every caller */
static inline s32 IsBusFadeFinished(AxManager *self, s32 bus) {
    s32 valid = 0;

    if (bus >= 0 && bus < AUX_BUS_NUM) {
        valid = 1;
    }
    if (!valid) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_802A2154, 0x6A, lbl_802A211C, bus, 0, AUX_BUS_NUM);
    }
    return self->busFade[bus].counter >= self->busFade[bus].frames;
}

/* The caller has the lock already unless the volume of the request is zero. */
static inline void LockForRequest(SdyReq *request) {
    if (request->volume == 0.0f) {
        Sdy_Lock();
    }
}
static inline void UnlockForRequest(SdyReq *request) {
    if (request->volume == 0.0f) {
        Sdy_Unlock();
    }
}

/* The sound library has its own form of the settings. */
static inline void CopyReverbHi(SdyEffect *effect, ReverbHi *settings) {
    effect->param.preDelayTime = settings->preDelayTime;
    effect->param.fusedTime = settings->fusedTime;
    effect->param.coloration = settings->coloration;
    effect->param.damping = settings->damping;
    effect->param.crosstalk = settings->crosstalk;
    effect->param.outGain = settings->outGain;
    effect->param.earlyMode = settings->earlyMode;
    effect->param.preDelayTimeMax = settings->preDelayTimeMax;
    effect->param.fusedMode = settings->fusedMode;
    effect->param.earlyGain = settings->earlyGain;
    effect->param.fusedGain = settings->fusedGain;
}

/* Returns the bus that is becoming free. */
static inline s32 RemoveEffect(SdyEffect *effect) {
    ClearEffect__Q44nw4r3snd6detail9AxManagerFQ34nw4r3snd6AuxBusi(GetInstance__Q44nw4r3snd6detail9AxManagerFv(), effect->bus, 0);
    return effect->bus;
}

static inline void WaitForFade(s32 bus) {
    while (!IsBusFadeFinished(GetInstance__Q44nw4r3snd6detail9AxManagerFv(), bus)) {
        OSSleepTicks(MS_TO_TICKS(17));
    }
}

/* Returns how much memory the effect needs with its new settings. */
static inline u32 ApplyParam(SdyEffect *effect) {
    SetParam__Q34nw4r3snd10FxReverbHiFRCQ44nw4r3snd6detail15FxReverbHiParam(&effect->reverb, &effect->param);
    return nw4r_snd_FxReverbHi_GetRequiredMemSize(&effect->reverb);
}

static inline s32 AppendEffect(SdyEffect *effect) {
    return AppendEffect__Q44nw4r3snd6detail9AxManagerFQ34nw4r3snd6AuxBusPQ34nw4r3snd6FxBase(GetInstance__Q44nw4r3snd6detail9AxManagerFv(), effect->bus, &effect->reverb);
}

/* Switches the reverb of the driver to one of its presets. Preset 1 only turns the
   effect off. Presets from 15 up fill in the settings of the other effects, but
   nothing here starts those. Returns -1 when the new effect cannot be started, otherwise 0.
   Not finished: the memory size of the reverb is in register r21 instead of r30. */
s32 Sdy_SetEffectPreset(SdyReq *request) {
    /* Presets 2 to 14: settings of the good reverb. */
    switch (request->preset) {
    case 2:
        SetReverbHi(&sReverbHi, 5, 0.05f, 0.03f, 0, 1.5f, 0.5f, 0.5f, 0.1f, 0.0f, 0.5f);
        break;
    case 3:
        SetReverbHi(&sReverbHi, 7, 0.05f, 0.05f, 0, 3.0f, 0.5f, 0.7f, 0.1f, 0.4f, 0.5f);
        break;
    case 4:
        SetReverbHi(&sReverbHi, 0, 0.05f, 0.0f, 1, 0.5f, 0.5f, 0.9f, 0.1f, 0.2f, 0.3f);
        break;
    case 5:
        SetReverbHi(&sReverbHi, 6, 0.05f, 0.03f, 1, 3.0f, 0.5f, 0.8f, 0.1f, 0.25f, 0.3f);
        break;
    case 6:
        SetReverbHi(&sReverbHi, 4, 0.05f, 0.01f, 2, 0.5f, 0.6f, 0.4f, 0.1f, 0.3f, 0.3f);
        break;
    case 7:
        SetReverbHi(&sReverbHi, 5, 0.05f, 0.02f, 2, 1.0f, 0.6f, 0.4f, 0.1f, 0.3f, 0.3f);
        break;
    case 8:
        SetReverbHi(&sReverbHi, 7, 0.05f, 0.03f, 3, 1.5f, 0.6f, 0.4f, 0.1f, 0.25f, 0.35f);
        break;
    case 9:
        SetReverbHi(&sReverbHi, 3, 0.05f, 0.02f, 3, 2.0f, 0.6f, 0.4f, 0.1f, 0.3f, 0.45f);
        break;
    case 10:
        SetReverbHi(&sReverbHi, 4, 0.05f, 0.01f, 4, 2.0f, 0.6f, 0.4f, 0.1f, 0.35f, 0.45f);
        break;
    case 11:
        SetReverbHi(&sReverbHi, 6, 0.05f, 0.02f, 4, 3.0f, 0.6f, 0.3f, 0.1f, 0.3f, 0.45f);
        break;
    case 12:
        SetReverbHi(&sReverbHi, 7, 0.05f, 0.05f, 5, 4.0f, 0.6f, 0.7f, 0.1f, 0.5f, 0.5f);
        break;
    case 13:
        SetReverbHi(&sReverbHi, 7, 0.05f, 0.05f, 5, 5.0f, 0.6f, 0.3f, 0.1f, 0.35f, 0.5f);
        break;
    case 14:
        SetReverbHiStage(&sReverbHi, request);
        break;

    /* Presets 18 to 29: the simple reverb, nearly the same values as 2 to 13. */
    case 18:
        SetReverbStd(&sReverbStd, 5, 0.05f, 0.03f, 0, 1.5f, 0.5f, 0.5f, 0.0f, 0.5f);
        break;
    case 19:
        SetReverbStd(&sReverbStd, 7, 0.05f, 0.05f, 0, 3.0f, 0.5f, 0.7f, 0.4f, 0.5f);
        break;
    case 20:
        SetReverbStd(&sReverbStd, 0, 0.05f, 0.0f, 1, 0.5f, 0.5f, 0.9f, 0.2f, 0.3f);
        break;
    case 21:
        SetReverbStd(&sReverbStd, 6, 0.05f, 0.03f, 1, 3.0f, 0.5f, 0.8f, 0.25f, 0.3f);
        break;
    case 22:
        SetReverbStd(&sReverbStd, 4, 0.05f, 0.01f, 2, 0.5f, 0.6f, 0.4f, 0.3f, 0.3f);
        break;
    case 23:
        SetReverbStd(&sReverbStd, 5, 0.05f, 0.02f, 2, 1.0f, 0.6f, 0.4f, 0.3f, 0.3f);
        break;
    case 24:
        SetReverbStd(&sReverbStd, 7, 0.05f, 0.03f, 3, 1.5f, 0.6f, 0.4f, 0.25f, 0.35f);
        break;
    case 25:
        SetReverbStd(&sReverbStd, 3, 0.05f, 0.02f, 3, 2.0f, 0.6f, 0.4f, 0.3f, 0.45f);
        break;
    case 26:
        SetReverbStd(&sReverbStd, 4, 0.05f, 0.02f, 4, 2.0f, 0.6f, 0.4f, 0.35f, 0.45f);
        break;
    case 27:
        SetReverbStd(&sReverbStd, 6, 0.05f, 0.03f, 4, 3.0f, 0.6f, 0.3f, 0.3f, 0.45f);
        break;
    case 28:
        SetReverbStd(&sReverbStd, 7, 0.05f, 0.05f, 5, 4.0f, 0.6f, 0.7f, 0.5f, 0.5f);
        break;
    case 29:
        SetReverbStd(&sReverbStd, 7, 0.05f, 0.05f, 5, 5.0f, 0.6f, 0.3f, 0.35f, 0.5f);
        break;

    /* Presets 33 to 36: echo. */
    case 33:
        SetDelay(&sDelay, 100.0f, 80.0f, 0.6f, 1.0f);
        break;
    case 34:
        SetDelay(&sDelay, 100.0f, 40.0f, 0.5f, 0.4f);
        break;
    case 35:
        SetDelay(&sDelay, 100.0f, 0.1f, 0.6f, 1.0f);
        break;
    case 36:
        SetDelay(&sDelay, 100.0f, 0.5f, 0.6f, 0.7f);
        break;

    /* Presets 40 to 48: chorus. */
    case 40:
        SetChorus(&sChorus, 20.0f, 0.6f, 0.1f, 0.0f);
        break;
    case 41:
        SetChorus(&sChorus, 30.0f, 0.3f, 0.5f, 0.1f);
        break;
    case 42:
        sChorus.busIn = NULL;      /* done again in the next line */
        sChorus.busOut = NULL;
        SetChorus(&sChorus, 40.0f, 0.1f, 1.5f, 0.0f);
        break;
    case 43:
        SetChorus(&sChorus, 0.8f, 0.9f, 0.5f, 0.9f);
        break;
    case 44:
        SetChorus(&sChorus, 0.3f, 0.9f, 2.0f, 0.8f);
        break;
    case 45:
        SetChorus(&sChorus, 30.0f, 0.1f, 0.5f, 0.7f);
        break;
    case 46:
        SetChorus(&sChorus, 40.0f, 0.8f, 1.0f, 0.8f);
        break;
    case 47:
        SetChorus(&sChorus, 40.0f, 0.8f, 1.5f, 0.0f);
        break;
    case 48:
        SetChorus(&sChorus, 50.0f, 1.0f, 2.0f, 0.3f);
        break;
    }

    /* Only presets 1 to 14 change what is heard. */
    if (request->preset != 0 && request->preset < FIRST_OTHER_PRESET) {
        u32 memorySize;

        CopyReverbHi(&sEffect, &sReverbHi);
        sEffect.preset = request->preset;

        LockForRequest(request);

        /* Take the old effect off the bus and wait, one picture at a time, until it is gone. */
        WaitForFade(RemoveEffect(&sEffect));

        /* Preset 1 stops here. For the others the reverb gets its new settings. */
        if (request->preset != 1) {
            memorySize = ApplyParam(&sEffect);
            UnlockForRequest(request);

            /* The memory block only grows. */
            if (sEffect.memorySize < memorySize) {
                Sdy_FreeToHeap(sEffect.memory);
                sEffect.memorySize = memorySize;
                sEffect.memory = Sdy_AllocFromHeap_Align(memorySize, 32);
                if (sEffect.memory == NULL) {
                    OSPanic(lbl_80262CB0, 0x3A9, ALLOC_FAILED_MESSAGE);
                    return -1;
                }
            }

            LockForRequest(request);
            /* Put the effect on its bus again. */
            if (!AppendEffect(&sEffect)) {
                UnlockForRequest(request);
                return -1;
            }
        }
        UnlockForRequest(request);
    }
    return 0;
}
#endif

/* 801E728C size 0x54 likely: sdy effect process, jump table entry */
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

void Sdy_Lock(void);
void Sdy_Unlock(void);
extern SdyEffect lbl_80340328;
struct AxManager *GetInstance__Q44nw4r3snd6detail9AxManagerFv(void);
void ClearEffect__Q44nw4r3snd6detail9AxManagerFQ34nw4r3snd6AuxBusi(struct AxManager *self, s32 bus, s32 frames);

/* Fades the reverb out within 250 ms, if it is active. Used before a pause for the HOME menu. Always returns 0. */
s32 Sdy_FadeOutEffect(void) {
    if (lbl_80340328.active == 1) {
        Sdy_Lock();
        ClearEffect__Q44nw4r3snd6detail9AxManagerFQ34nw4r3snd6AuxBusi(GetInstance__Q44nw4r3snd6detail9AxManagerFv(), lbl_80340328.bus, 250);
        Sdy_Unlock();
    }
    return 0;
}
