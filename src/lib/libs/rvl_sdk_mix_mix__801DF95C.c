/* lib/libs/rvl_sdk_mix_mix__801DF95C.c: HBMMIXInit. Belongs to lib/libs/rvl_sdk_mix_mix.c, kept apart because its declarations differ from its neighbours'. */
/* 801DF95C size 0x200 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -sdata 0 -sdata2 0 */
struct AxVoice;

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

enum { SOUND_MODE_MONO, SOUND_MODE_STEREO, SOUND_MODE_DPL2 };

#define CHANNEL_COUNT 16
#define VOICE_COUNT 96

/* Variables of the mixer. They lie one behind the other and are reached from one base address. */
extern "C" {
s8 sIndex2IdTable[CHANNEL_COUNT];  /* which voice uses a channel, -1 = none */
s8 sId2IndexTable[VOICE_COUNT];    /* which channel belongs to a voice, -1 = none */
u32 __MIXSoundMode;
HBMMIXChannel* __MIXChannel;
}
static HBMMIXChannel sChannels[CHANNEL_COUNT];
static s32 sInitialized;

extern "C" s32 AXIsInit(void);
void __HBMMIXSetPan(HBMMIXChannel* channel);

/* Prepares the mixer for stereo with all channels free and silent. The sound driver must run
   already; a second call does nothing. */
extern "C" void HBMMIXInit(void) {
    int i;

    if (AXIsInit() && !sInitialized) {
        for (i = 0; i < CHANNEL_COUNT; i++) {
            sIndex2IdTable[i] = -1;
        }
        for (i = 0; i < VOICE_COUNT; i++) {
            sId2IndexTable[i] = -1;
        }

        __MIXChannel = sChannels;

        for (i = 0; i < CHANNEL_COUNT; i++) {
            __MIXChannel[i].voice = NULL;

            HBMMIXChannel* channel = &__MIXChannel[i];
            channel->flags = MIX_LEVELS_CHANGED | MIX_INPUT_CHANGED;
            channel->input = 0;
            channel->auxA = -960;
            channel->fader = 0;
            channel->pan = 64;

            channel->auxCSurround.current = 0;
            channel->auxCRight.current = 0;
            channel->auxCLeft.current = 0;
            channel->auxBSurround.current = 0;
            channel->auxBRight.current = 0;
            channel->auxBLeft.current = 0;
            channel->auxASurround.current = 0;
            channel->auxARight.current = 0;
            channel->auxALeft.current = 0;
            channel->surround.current = 0;
            channel->right.current = 0;
            channel->left.current = 0;
            channel->inputLevel.current = 0;

            __HBMMIXSetPan(channel);
        }

        __MIXSoundMode = SOUND_MODE_STEREO;
        sInitialized = 1;
    }
}
