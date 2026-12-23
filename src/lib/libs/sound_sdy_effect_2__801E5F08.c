/* lib/libs/sound_sdy_effect_2__801E5F08.c: Sdy_ExecSetFxSend. Belongs to lib/libs/sound_sdy_effect_2.c, kept apart because its declarations differ from its neighbours'. */
/* 801E5F08 size 0x1BC likely: case 0x15 of execute table, calls BasicSound SetFxSend */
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

void nw4r_snd_SeqSoundHandle_DetachSound(void *self);
class SeqSoundHandle {
public:
    SeqSoundHandle() : sound(NULL) {}
    ~SeqSoundHandle() { nw4r_snd_SeqSoundHandle_DetachSound(this); }
    struct NwBasicSound *sound;
};

void nw4r_snd_StrmSoundHandle_DetachSound(void *self);
class StrmSoundHandle {
public:
    StrmSoundHandle() : sound(NULL) {}
    ~StrmSoundHandle() { nw4r_snd_StrmSoundHandle_DetachSound(this); }
    struct NwBasicSound *sound;
};

void nw4r_snd_WaveSoundHandle_DetachSound(void *self);
class WaveSoundHandle {
public:
    WaveSoundHandle() : sound(NULL) {}
    ~WaveSoundHandle() { nw4r_snd_WaveSoundHandle_DetachSound(this); }
    struct NwBasicSound *sound;
};

SdyReq *Sdy_GetRequestTable(void);
void Sdy_Lock(void);
void Sdy_Unlock(void);
void nw4r_snd_BasicSound_SetFxSend(struct NwBasicSound *self, s32 bus, f32 send);
extern SdyEffect lbl_80340328;

static inline void SoundHandle_SetFxSend(SoundHandle *self, s32 bus, f32 send) {
    if (self->sound != NULL) {
        nw4r_snd_BasicSound_SetFxSend(self->sound, bus, send);
    }
}

/* Sound thread: sets how much of a sound goes into the reverb. Only sounds whose flags contain 0x10 may use it.
 * Returns 0 when the sound was found, else -1. */
s32 Sdy_ExecSetFxSend(SdyReq *self) {
    WaveSoundHandle wave;
    StrmSoundHandle strm;
    SeqSoundHandle seq;
    SdyReq *table = Sdy_GetRequestTable();
    s32 i;
    /* no reverb set up */
    if (!lbl_80340328.active) {
        return -1;
    }
    for (i = 0; i < 0x100; i++) {
        if (self->handle == table[i].handle && table[i].state == 4 &&
            (table[i].type == 2 || table[i].type == 3 || table[i].type == 0xF || table[i].type == 0x10 || table[i].type == 0x11)) {
            /* arg 1 = nothing, 2 = half; other values change nothing */
            if (table[i].flags & 0x10) {
                switch (self->arg) {
                case 1:
                    Sdy_Lock();
                    SoundHandle_SetFxSend(&table[i].sound, lbl_80340328.bus, 0.0f);
                    Sdy_Unlock();
                    break;
                case 2:
                    Sdy_Lock();
                    SoundHandle_SetFxSend(&table[i].sound, lbl_80340328.bus, 0.5f);
                    Sdy_Unlock();
                    break;
                }
            }
            return 0;
        }
    }
    return -1;
}
}
#pragma cplusplus reset
