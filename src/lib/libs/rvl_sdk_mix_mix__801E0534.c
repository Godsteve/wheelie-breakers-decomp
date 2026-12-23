/* lib/libs/rvl_sdk_mix_mix__801E0534.c: HBMMIXSetAuxA. Belongs to lib/libs/rvl_sdk_mix_mix.c, kept apart because its declarations differ from its neighbours'. */
/* 801E0534 size 0x38 guess: field 0xC, flag 0x40000000 */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -sdata 0 -sdata2 0 */
/* The part of a hardware voice (AX voice) that this file touches. */
struct AxVoice {
    u8  pad00[0x18];
    u32 indexKey;               /* 0x18: key into the voice index list */
};

/* A volume on its way from one sound frame to the next. */
struct MixLevel {
    u16 current;
    u16 target;
};

/* Mixer settings of one voice. All settings are in tenths of a decibel (0 = unchanged). */
struct HBMMIXChannel {
    /* 0x00 */ AxVoice* voice;  /* NULL: channel is free */
    /* 0x04 */ u32 flags;       /* MIX_... */
    /* 0x08 */ s32 input;       /* volume of the voice itself */
    /* 0x0C */ s32 auxA;        /* share that goes to the effect bus A */
    /* 0x10 */ s32 pan;         /* 0 = left, 64 = middle, 127 = right */
    /* 0x14 */ s32 fader;       /* volume of all outputs together */
    /* 0x18 */ s32 panLeft;     /* what the pan position takes away from each speaker */
    /* 0x1C */ s32 panRight;
    /* 0x20 */ s32 panFront;
    /* 0x24 */ s32 panRear;
    /* 0x28 */ s32 panRearLeft; /* only used for Dolby Pro Logic II */
    /* 0x2C */ s32 panRearRight;
    /* 0x30 */ MixLevel inputLevel;
    /* 0x34 */ MixLevel left;
    /* 0x38 */ MixLevel right;
    /* 0x3C */ MixLevel surround;
    /* 0x40 */ MixLevel auxALeft;
    /* 0x44 */ MixLevel auxARight;
    /* 0x48 */ MixLevel auxASurround;
    /* 0x4C */ MixLevel auxBLeft;
    /* 0x50 */ MixLevel auxBRight;
    /* 0x54 */ MixLevel auxBSurround;
    /* 0x58 */ MixLevel auxCLeft;
    /* 0x5C */ MixLevel auxCRight;
    /* 0x60 */ MixLevel auxCSurround;
};

enum {
    MIX_INPUT_CHANGED = 0x10000000, /* a new input volume was set */
    MIX_INPUT_MOVING = 0x20000000,  /* the input volume is on its way to the target */
    MIX_LEVELS_CHANGED = 0x40000000,
    MIX_LEVELS_MOVING = 0x80000000
};

extern "C" {
extern s8 sId2IndexTable[];        /* which channel belongs to which voice */
extern HBMMIXChannel* __MIXChannel;
}

/* The mixer channel that belongs to a voice. */
static inline HBMMIXChannel* GetChannel(const AxVoice* voice) {
    return &__MIXChannel[sId2IndexTable[voice->indexKey]];
}

/* Sets the share of the voice that goes to effect bus A, in tenths of a decibel.
   HBMMIXUpdateSettings hands it to the sound processor with the next sound frame. */
extern "C" void HBMMIXSetAuxA(AxVoice* voice, s32 volume) {
    HBMMIXChannel* channel = GetChannel(voice);

    channel->auxA = volume;
    channel->flags |= MIX_LEVELS_CHANGED;
}
