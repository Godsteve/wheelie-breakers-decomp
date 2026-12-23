/* lib/libs/sound_sdy_effect_2_part2.c  0x801E5D80-0x801E5E84. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 801E5D80 size 0x104 likely: case 0x14 of execute table */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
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

void Sdy_Lock(void);
void Sdy_Unlock(void);
extern SdyEffect lbl_80340328;
void Sdy_FreeToHeap(void *p);
struct AxManager *GetInstance__Q44nw4r3snd6detail9AxManagerFv(void);
void ClearEffect__Q44nw4r3snd6detail9AxManagerFQ34nw4r3snd6AuxBusi(struct AxManager *self, s32 bus, s32 frames);
void OSSleepTicks(s64 ticks);
void Panic__Q24nw4r2dbFPCciPCce(const char *file, int line, const char *format, ...);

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

/* Sound thread: takes the reverb out of the audio system, waits until it is gone and frees its memory. Always
 * returns 0. */
s32 Sdy_ExecClearEffect(void) {
    lbl_80340328.active = 0;
    Sdy_Lock();
    ClearEffect__Q44nw4r3snd6detail9AxManagerFQ34nw4r3snd6AuxBusi(GetInstance__Q44nw4r3snd6detail9AxManagerFv(), lbl_80340328.bus, 0);
    Sdy_Unlock();
    WaitEffectCleared(lbl_80340328.bus);
    Sdy_FreeToHeap(lbl_80340328.memory);
    return 0;
}
#pragma pop
