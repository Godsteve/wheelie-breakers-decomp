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
