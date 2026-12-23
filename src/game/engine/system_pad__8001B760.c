/* game/engine/system_pad__8001B760.c: Pad_IsTrigAny. Belongs to game/engine/system_pad.c, kept apart because its declarations differ from its neighbours'. */
/* 8001B760 size 0x1BC proven: loop over four channels */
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

static inline s32 TestTrig(Pads *self, s32 pad, u32 buttons) {
    s32 result = 0;

    if (pad >= 0 && pad < 4) {
        if (buttons & 0xFFFF) {
            if (Pad_HasFeature(self, pad, PAD_CORE) && (buttons & ((PadState *)((u8 *)self + pad * sizeof(PadState)))->trig)) {
                result = 1;
            }
        } else if (buttons & 0xFFFF0000) {
            if (Pad_HasFeature(self, pad, PAD_CLASSIC) && ((buttons >> 16) & ((PadState *)((u8 *)self + pad * sizeof(PadState)))->classicTrig)) {
                result = 1;
            }
        }
    }
    return result;
}

static inline s32 TestTrigBoth(Pads *self, s32 pad, u32 buttons) {
    u32 converted = buttons;
    s32 result;

    if (Pad_HasFeature(self, pad, PAD_CLASSIC)) {
        converted = Pad_ConvertToClassic(self, buttons);
    }
    result = TestTrig(self, pad, converted);
    if (!result) {
        result = (result | TestTrig(self, pad, buttons)) != 0;
    }
    return result;
}

/* Returns 1 when any enabled pad has just pressed one of the buttons. */
s32 Pad_IsTrigAny(Pads *self, u32 buttons) {
    s32 pad;

    for (pad = 0; pad < 4; pad++) {
        if (self->enabled[pad] && TestTrigBoth(self, pad, buttons)) {
            return 1;
        }
    }
    return 0;
}
