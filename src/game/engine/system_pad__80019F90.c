/* game/engine/system_pad__80019F90.c: Pad_Init. Belongs to game/engine/system_pad.c, kept apart because its declarations differ from its neighbours'. */
/* 80019F90 size 0xFC proven: KPADInit and callbacks */
#include "wb/engine.h"

#pragma use_lmw_stmw off
typedef struct PadState {
    /* 0x00 */ s32 probeResult;
    /* 0x04 */ s32 deviceState;
    /* 0x08 */ s32 connectTimer;
    /* 0x0C */ u32 hold;
    /* 0x10 */ u32 trig;
    /* 0x14 */ u32 release;
    /* 0x18 */ u8 unk18[0x54];
    /* 0x6C */ u32 classicHold;
    /* 0x70 */ u32 classicTrig;
    /* 0x74 */ u32 classicRelease;
    /* 0x78 */ u8 unk78[0x18];
} PadState;
typedef struct Pads {
    /* 0x000 */ PadState pads[4];
    /* 0x240 */ u8 ready;
    /* 0x244 */ f32 repeatDelay;
    /* 0x248 */ s32 repeatWait[4];
    /* 0x258 */ u32 repeatButtons[4];
    /* 0x268 */ f32 repeatPulse;
    /* 0x26C */ u32 motionMode; /* WPAD data format without extension */
    /* 0x270 */ u8 enabled[4];
    /* 0x274 */ void *unk274; /* 0x40 bytes */
    /* 0x278 */ s32 gameDataResult[4];
    /* 0x288 */ s32 gameDataError[4];
    /* 0x298 */ s32 gameDataState[4]; /* 1 check read, 2 read, 3 write, 4 verify read, 5 done */
    /* 0x2A8 */ s32 gameDataRetry[4];
    /* 0x2B8 */ u8 gameDataCheck[4][0xF30];
    /* 0x3F78 */ void *gameDataBuffer[4];
    /* 0x3F88 */ u16 gameDataSize[4];
} Pads;
/* low half of a button mask: Wii Remote, high half: Classic Controller */
#define PAD_CORE 0x101
#define PAD_CLASSIC 0x104
s32 Pad_HasFeature(Pads *self, s32 pad, s32 feature);
#define PAD_REPEAT 0x80000000 /* set by KPAD when a held button repeats */
void WPADRegisterAllocator(void *(*alloc)(u32), u8 (*free)(void *));
void *Memory_AllocMEM2(u32 size);
u8 Memory_FreeMEM2(void *p);
void KPADInitEx(void);
void KPADSetBtnRepeat(s32 channel, f32 delay, f32 pulse);
void *memset(void *dst, int value, u32 size);
void *operator_new(u32 size, s32 useMEM2);

/* Starts the Wii Remote library and clears the state of all four pads. The pads count as not connected (0xFD)
 * at first. */
void Pad_Init(Pads *self) {
    s32 i;

    WPADRegisterAllocator(Memory_AllocMEM2, Memory_FreeMEM2);
    KPADInitEx();
    /* Held buttons repeat after 0.6 s and then every 0.1 s. */
    self->repeatDelay = 0.6f;
    self->repeatPulse = 0.1f;
    for (i = 0; i < 4; i++) {
        memset(&self->pads[i], 0, sizeof(PadState));
        self->pads[i].deviceState = 0xFD;
        self->pads[i].connectTimer = 0;
        KPADSetBtnRepeat(i, self->repeatDelay, self->repeatPulse);
        self->gameDataState[i] = 0;
        self->enabled[i] = 0;
    }
    self->ready = 0;
    self->motionMode = 0;
    self->unk274 = operator_new(0x40, 0);
    memset(self->unk274, 0, 0x40);
    for (i = 0; i < 4; i++) {
        self->repeatWait[i] = 0;
        self->repeatButtons[i] = 0;
    }
}
