/* game/engine/system_pad__8001A8E0.c: Pad_OnExtension. Belongs to game/engine/system_pad.c, kept apart because its declarations differ from its neighbours'. */
/* 8001A8E0 size 0x110 proven: stores device type and selects data format */
#include "wb/engine.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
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
s32 WPADSetDataFormat(s32 channel, s32 format);
void KPADEnableDPD(s32 channel);
void KPADDisableDPD(s32 channel);

static inline s32 Pad_SetFormat(Pads *self, s32 pad, s32 device) {
    switch (device) {
    case 0:
        WPADSetDataFormat(pad, self->motionMode);
        return 1;
    case 1:
        WPADSetDataFormat(pad, self->motionMode + 3);
        self->pads[pad].connectTimer = 0;
        return 1;
    case 2:
        WPADSetDataFormat(pad, self->motionMode + 6);
        self->pads[pad].connectTimer = 0;
        return 1;
    default:
        WPADSetDataFormat(pad, self->motionMode);
        return 1;
    }
}

/* Called when an extension is plugged in or out. It notes the new device and switches the data format. pad is 0
 * to 3. */
void Pad_OnExtension(Pads *self, s32 pad, s32 device) {
    if (pad >= 0 && pad < 4) {
        self->pads[pad].deviceState = device;
        if (Pad_SetFormat(self, pad, device)) {
            /* Mode 2 also needs the pointer; the two calls switch a KPAD flag on or off, probably for the pointer. */
            if (self->motionMode == 2) {
                KPADEnableDPD(pad);
            } else {
                KPADDisableDPD(pad);
            }
        }
    }
}
