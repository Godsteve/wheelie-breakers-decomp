/* game/engine/system_pad__8001B524.c: Pad_IsRepeat. Belongs to game/engine/system_pad.c, kept apart because its declarations differ from its neighbours'. */
/* 8001B524 size 0x23C proven: same with repeat, used for menu cursors */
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
u32 Pad_ConvertToClassic(Pads *self, u32 buttons);

s32 Pad_IsRepeatRaw(Pads *self, s32 pad, u32 buttons);

static inline s32 TestHold(Pads *self, s32 pad, u32 buttons) {
    s32 result = 0;

    if (pad >= 0 && pad < 4) {
        if (buttons & 0xFFFF) {
            if (Pad_HasFeature(self, pad, PAD_CORE) && (buttons & self->pads[pad].hold)) {
                result = 1;
            }
        } else if (buttons & 0xFFFF0000) {
            if (Pad_HasFeature(self, pad, PAD_CLASSIC) && ((buttons >> 16) & self->pads[pad].classicHold)) {
                result = 1;
            }
        }
    }
    return result;
}

/* Returns 1 when a button was pressed or repeats because it is held. Used for moving through menus. After each
 * hit the pad waits 4 frames before the next one. */
s32 Pad_IsRepeat(Pads *self, s32 pad, u32 buttons) {
    s32 isClassic = 0;
    u32 converted = buttons;
    s32 result;

    if (Pad_HasFeature(self, pad, PAD_CLASSIC)) {
        converted = Pad_ConvertToClassic(self, buttons);
        isClassic = 1;
    }
    /* down (4) and left (1) do not repeat while the opposite direction is held, too */
    /* 4 = down and 8 = up; on the Classic Controller up is 1 in the high half. */
    if (buttons & 4) {
        if (TestHold(self, pad, 8)) {
            return 0;
        }
        if (isClassic && TestHold(self, pad, 1 << 16)) {
            return 0;
        }
    /* 1 = left and 2 = right; on the Classic Controller right is 0x8000 in the high half. */
    } else if (buttons & 1) {
        if (TestHold(self, pad, 2)) {
            return 0;
        }
        if (isClassic && TestHold(self, pad, 0x8000 << 16)) {
            return 0;
        }
    }
    /* Test the converted buttons first, then the value as it was given. */
    result = Pad_IsRepeatRaw(self, pad, converted);
    if (!result) {
        result = (result | Pad_IsRepeatRaw(self, pad, buttons)) != 0;
    }
    if (result) {
        /* Allow the hit only when the waiting time of the last one is over. */
        if (self->repeatWait[pad] == 0) {
            self->repeatWait[pad] = 4;
            self->repeatButtons[pad] = buttons;
        } else {
            result = 0;
        }
    }
    return result;
}
