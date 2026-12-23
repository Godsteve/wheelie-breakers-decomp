/* lib/libs/sound_sdy_effect_3__801E7420.c: __sinit_sdy_effect_cpp. Belongs to lib/libs/sound_sdy_effect_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801E7420 size 0xA8 proven: listed in the .ctors table at 80243414; static initialiser */
#include "wb/libs.h"

#pragma cplusplus on
extern "C" {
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

/* AX reverb of high quality */
typedef struct AXFX_REVERBHI_EXP { /* size 0x148 */
    u8 work[0x110];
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
} AXFX_REVERBHI_EXP;

/* AX standard reverb */
typedef struct AXFX_REVERBSTD_EXP { /* size 0xE8 */
    u8 work[0xB4];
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
} AXFX_REVERBSTD_EXP;

/* AX delay */
typedef struct AXFX_DELAY_EXP { /* size 0x58 */
    u8 work[0x38];
    /* 0x38 */ f32 maxDelay;
    /* 0x3C */ f32 delay;
    /* 0x40 */ f32 feedback;
    /* 0x44 */ f32 lpf;
    /* 0x48 */ void *busIn;
    /* 0x4C */ void *busOut;
    /* 0x50 */ f32 outGain;
    /* 0x54 */ f32 sendGain;
} AXFX_DELAY_EXP;

/* AX chorus */
typedef struct AXFX_CHORUS_EXP { /* size 0xA0 */
    u8 work[0x80];
    /* 0x80 */ f32 delay;
    /* 0x84 */ f32 depth;
    /* 0x88 */ f32 rate;
    /* 0x8C */ f32 feedback;
    /* 0x90 */ void *busIn;
    /* 0x94 */ void *busOut;
    /* 0x98 */ f32 outGain;
    /* 0x9C */ f32 sendGain;
} AXFX_CHORUS_EXP;

void *__ct__Q34nw4r3snd10FxReverbHiFv(FxReverbHi *self);
void nw4r_snd_FxReverbHi_dtorWrapper(void *self, s16 flags);
void *__register_global_object(void *object, void *destructor, void *registration);
/* the zero-filled data of sound/sdy_effect.c, in its original order */
static u32 sReverbGuard[4] = {0}; /* entry in the list of objects to destroy */
static SdyEffect lbl_80340328 = {0}; /* the only effect in use */
static f32 Sdy_AuxLevels[4] = {0};
static AXFX_REVERBHI_EXP sReverbHi = {0};
static u8 sReverbHiDpl2[0x178] = {0}; /* never used */
static AXFX_REVERBSTD_EXP sReverbStd = {0};
static u8 sReverbStdDpl2[0x104] = {0}; /* never used */
static AXFX_DELAY_EXP sDelay = {0};
static u8 sDelayDpl2[0x60] = {0}; /* never used */
static AXFX_CHORUS_EXP sChorus = {0};

/* Start-up code of the file: constructs the reverb effect, fills the parameter block behind it with default
 * values, and registers the destructor. */
void __sinit_sdy_effect_cpp(void) {
    FxReverbHi *reverb = &lbl_80340328.reverb;
    SdyReverbParam *param = (SdyReverbParam *)(reverb + 1); /* lies right behind the effect */
    __ct__Q34nw4r3snd10FxReverbHiFv(reverb);
    param->preDelayTime = 0.02f;
    param->fusedTime = 3.0f;
    param->coloration = 0.6f;
    param->damping = 0.4f;
    param->crosstalk = 0.1f;
    param->outGain = 1.0f;
    param->earlyMode = 5;
    param->preDelayTimeMax = 0.02f;
    param->fusedMode = 0;
    param->earlyGain = 0.0f;
    param->fusedGain = 1.0f;
    __register_global_object(&lbl_80340328, (void *)nw4r_snd_FxReverbHi_dtorWrapper, sReverbGuard);
}
}
#pragma cplusplus reset
