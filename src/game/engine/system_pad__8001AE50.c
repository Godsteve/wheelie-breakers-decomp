/* game/engine/system_pad__8001AE50.c: Pad_IsNotHoldRaw. Belongs to game/engine/system_pad.c, kept apart because its declarations differ from its neighbours'. */
/* 8001AE50 size 0xC8 tested: inverted test | live: all 16 buttons 1 with nothing held; exactly the held button became 0 */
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
/* Returns 1 when none of the buttons is held and the needed device is there. Without the device it returns 0.
 * Low 16 bits: remote buttons, high 16 bits: Classic Controller buttons. */
s32 Pad_IsNotHoldRaw(Pads *self, u32 padNo, u32 buttons) {
    s32 result = 0;
    s32 pad = padNo;

    if (pad >= 0 && pad < 4) {
        /* Remote buttons. */
        if (buttons & 0xFFFF) {
            if (Pad_HasFeature(self, pad, PAD_CORE) && !(buttons & self->pads[pad].hold)) {
                result = 1;
            }
        /* Classic Controller buttons. */
        } else if (buttons & 0xFFFF0000) {
            if (Pad_HasFeature(self, pad, PAD_CLASSIC) && !((buttons >> 16) & self->pads[pad].classicHold)) {
                result = 1;
            }
        }
    }
    return result;
}
