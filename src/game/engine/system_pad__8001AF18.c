/* game/engine/system_pad__8001AF18.c: Pad_IsRepeatRaw. Belongs to game/engine/system_pad.c, kept apart because its declarations differ from its neighbours'. */
/* 8001AF18 size 0xF0 proven: hold bits with KPAD repeat bit */
#include "wb/engine.h"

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
    /* 0x244 */ s32 unk244;
    /* 0x248 */ s32 repeatWait[4];
    /* 0x258 */ u32 repeatButtons[4];
    /* 0x268 */ s32 unk268;
    /* 0x26C */ s32 motionMode;
    /* 0x270 */ u8 enabled[4];
} Pads;
/* low half of a button mask: Wii Remote, high half: Classic Controller */
#define PAD_CORE 0x101
#define PAD_CLASSIC 0x104
s32 Pad_HasFeature(Pads *self, s32 pad, s32 feature);
#define PAD_REPEAT 0x80000000 /* set by KPAD when a held button repeats */
s32 Pad_IsRepeatRaw(Pads *self, u32 padNo, u32 buttons) {
    s32 pad = padNo;
    s32 result = 0;

    if (pad >= 0 && pad < 4) {
        if (buttons & 0xFFFF) {
            if (Pad_HasFeature(self, pad, PAD_CORE) && (buttons & self->pads[pad].hold) && (self->pads[pad].hold & PAD_REPEAT) && !(self->pads[pad].trig & ~buttons)) {
                result = 1;
            }
        } else if (buttons & 0xFFFF0000) {
            if (Pad_HasFeature(self, pad, PAD_CLASSIC) && ((buttons >> 16) & self->pads[pad].classicHold) && (self->pads[pad].classicHold & PAD_REPEAT) && !(self->pads[pad].classicTrig & ~(buttons >> 16))) {
                result = 1;
            }
        }
    }
    return result;
}
