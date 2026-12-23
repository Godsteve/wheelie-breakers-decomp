/* lib/libs/rvl_sdk_mix_mix__801DFB80.c: HBMMIXInitChannel. Belongs to lib/libs/rvl_sdk_mix_mix.c, kept apart because its declarations differ from its neighbours'. */
/* 801DFB80 size 0x950 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -sdata 0 -sdata2 0 */
/* A volume of the sound processor and how much it changes with every sample. */
struct AxRamp {
    u16 volume;
    u16 delta;                  /* signed: two's complement */
};

/* The part of a hardware voice (AX voice) that this file touches. */
struct AxVoice {
    u8  pad00[0x18];
    u32 indexKey;               /* 0x18: key into the voice index list */
    u32 syncFlags;              /* 0x1C: which parts have changed and must be sent to the sound processor */
    u8  pad20[0x14];
    u32 mixerControl;           /* 0x34: which outputs are used, and which of them change smoothly */
    u8  pad38[4];
    AxRamp mix[12];             /* 0x3C: volume of each output, see AxOutput */
    u8  pad6C[0x26];
    AxRamp envelope;            /* 0x92: volume of the voice itself */
    u8  pad96[0x6A];
    u16 remote;                 /* 0x100: 1 = also play on the Wii Remotes */
    u16 remoteMix[16];          /* 0x102 */
};

/* Outputs in the order the sound processor expects. */
enum AxOutput {
    OUT_LEFT, OUT_RIGHT,
    OUT_AUX_A_LEFT, OUT_AUX_A_RIGHT,
    OUT_AUX_B_LEFT, OUT_AUX_B_RIGHT,
    OUT_AUX_C_LEFT, OUT_AUX_C_RIGHT,
    OUT_SURROUND, OUT_AUX_A_SURROUND, OUT_AUX_B_SURROUND, OUT_AUX_C_SURROUND
};

/* Bits of mixerControl. A ..._RAMP bit lets the volumes change smoothly. */
enum {
    CTRL_LEFT = 0x00000001,
    CTRL_RIGHT = 0x00000002,
    CTRL_RAMP = 0x00000004,
    CTRL_SURROUND = 0x00000008,
    CTRL_SURROUND_RAMP = 0x00000010,
    CTRL_A_LEFT = 0x00010000,
    CTRL_A_RIGHT = 0x00020000,
    CTRL_A_RAMP = 0x00040000,
    CTRL_A_SURROUND = 0x00080000,
    CTRL_A_SURROUND_RAMP = 0x00100000,
    CTRL_B_LEFT = 0x00200000,
    CTRL_B_RIGHT = 0x00400000,
    CTRL_B_RAMP = 0x00800000,
    CTRL_B_SURROUND = 0x01000000,
    CTRL_B_SURROUND_RAMP = 0x02000000,
    CTRL_C_LEFT = 0x04000000,
    CTRL_C_RIGHT = 0x08000000,
    CTRL_C_RAMP = 0x10000000,
    CTRL_C_SURROUND = 0x20000000,
    CTRL_C_SURROUND_RAMP = 0x40000000,
    CTRL_DPL2 = 0x80000000
};

/* Bits of syncFlags. */
enum {
    SYNC_MIXER_CONTROL = 0x00000002,
    SYNC_MIX = 0x00000010,
    SYNC_ENVELOPE = 0x00000100,
    SYNC_REMOTE = 0x01000000,
    SYNC_REMOTE_MIX = 0x02000000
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

enum { SOUND_MODE_MONO, SOUND_MODE_STEREO, SOUND_MODE_DPL2 };

/* Factor for every volume from -90.4 dB to +6.0 dB in steps of 0.1 dB. */
extern "C" u16 __HBMMIXVolumeTable[];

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

extern "C" {
u32 OSDisableInterrupts(void);
void OSRestoreInterrupts(u32 enabled);
void* memset(void* target, int value, u32 size);
}
void __HBMMIXSetPan(HBMMIXChannel* channel);

/* Turns tenths of a decibel into a factor for the sound processor (32767 = unchanged). */
static inline u16 GetGain(s32 volume) {
    if (volume <= -904) {
        return 0;               /* too quiet to hear */
    }
    if (volume >= 60) {
        return 0xFF64;          /* +6 dB is the most the hardware can do */
    }
    return __HBMMIXVolumeTable[volume + 904];
}

/* Gives a voice its first mixer settings and hands them to the sound processor at once,
   without a smooth change. All volumes are in tenths of a decibel. */
extern "C" void HBMMIXInitChannel(AxVoice* voice, s32 input, s32 auxA, s32 pan, s32 fader) {
    u32 enabled;
    u16* mix;
    HBMMIXChannel* channel = &__MIXChannel[sId2IndexTable[voice->indexKey]];
    u32 control;

    channel->voice = voice;
    channel->flags = 0;
    channel->input = input;
    channel->auxA = auxA;
    channel->pan = pan;
    channel->fader = fader;
    __HBMMIXSetPan(channel);

    channel->inputLevel.current = GetGain(input);

    control = 0;
    switch (__MIXSoundMode) {
    case SOUND_MODE_MONO:
        channel->left.current = GetGain(channel->fader + channel->panFront);
        channel->right.current = GetGain(channel->fader + channel->panFront);
        channel->surround.current = GetGain(channel->fader + channel->panRear - 30);
        channel->auxALeft.current = GetGain(channel->panFront + (channel->fader + channel->auxA));
        channel->auxARight.current = GetGain(channel->panFront + (channel->fader + channel->auxA));
        channel->auxASurround.current = GetGain(channel->fader + channel->auxA + channel->panRear - 30);
        channel->auxBLeft.current = 0;
        channel->auxBRight.current = 0;
        channel->auxBSurround.current = 0;
        channel->auxCLeft.current = 0;
        channel->auxCRight.current = 0;
        channel->auxCSurround.current = 0;
        break;

    case SOUND_MODE_STEREO:
        channel->left.current = GetGain(channel->panFront + (channel->fader + channel->panLeft));
        channel->right.current = GetGain(channel->panFront + (channel->fader + channel->panRight));
        channel->surround.current = GetGain(channel->fader + channel->panRear - 30);
        channel->auxALeft.current = GetGain(channel->panFront + channel->panLeft + (channel->fader + channel->auxA));
        channel->auxARight.current = GetGain(channel->panFront + channel->panRight + (channel->fader + channel->auxA));
        channel->auxASurround.current = GetGain(channel->fader + channel->auxA + channel->panRear - 30);
        channel->auxBLeft.current = 0;
        channel->auxBRight.current = 0;
        channel->auxBSurround.current = 0;
        channel->auxCLeft.current = 0;
        channel->auxCRight.current = 0;
        channel->auxCSurround.current = 0;
        break;

    case SOUND_MODE_DPL2:
        /* surround and aux C now carry the left and the right rear speaker */
        channel->left.current = GetGain(channel->panFront + (channel->fader + channel->panLeft));
        channel->right.current = GetGain(channel->panFront + (channel->fader + channel->panRight));
        channel->surround.current = GetGain(channel->panRear + (channel->fader + channel->panRearLeft));
        channel->auxCLeft.current = GetGain(channel->panRear + (channel->fader + channel->panRearRight));
        channel->auxALeft.current = GetGain(channel->panFront + channel->panLeft + (channel->fader + channel->auxA));
        channel->auxARight.current = GetGain(channel->panFront + channel->panRight + (channel->fader + channel->auxA));
        channel->auxASurround.current = GetGain(channel->panRear + channel->panRearLeft + (channel->fader + channel->auxA));
        channel->auxCRight.current = GetGain(channel->panRear + channel->panRearRight + (channel->fader + channel->auxA));
        channel->auxBLeft.current = 0;
        channel->auxBRight.current = 0;
        channel->auxBSurround.current = 0;
        channel->auxCSurround.current = 0;
        control |= CTRL_DPL2;
        break;
    }

    /* the sound interrupt must not read a half-written voice */
    enabled = OSDisableInterrupts();

    voice->envelope.volume = channel->inputLevel.current;
    voice->envelope.delta = 0;

    /* Volume and change of every output, one after the other in the order of AxOutput.
       Outputs that are silent are switched off to save time. */
    mix = (u16*)voice->mix;
    if ((*mix++ = channel->left.current) != 0) {
        control |= CTRL_LEFT;
    }
    *mix++ = 0;
    if ((*mix++ = channel->right.current) != 0) {
        control |= CTRL_RIGHT;
    }
    *mix++ = 0;
    if ((*mix++ = channel->auxALeft.current) != 0) {
        control |= CTRL_A_LEFT;
    }
    *mix++ = 0;
    if ((*mix++ = channel->auxARight.current) != 0) {
        control |= CTRL_A_RIGHT;
    }
    *mix++ = 0;
    if ((*mix++ = channel->auxBLeft.current) != 0) {
        control |= CTRL_B_LEFT;
    }
    *mix++ = 0;
    if ((*mix++ = channel->auxBRight.current) != 0) {
        control |= CTRL_B_RIGHT;
    }
    *mix++ = 0;
    if ((*mix++ = channel->auxCLeft.current) != 0) {
        control |= CTRL_C_LEFT;
    }
    *mix++ = 0;
    if ((*mix++ = channel->auxCRight.current) != 0) {
        control |= CTRL_C_RIGHT;
    }
    *mix++ = 0;
    if ((*mix++ = channel->surround.current) != 0) {
        control |= CTRL_SURROUND;
    }
    *mix++ = 0;
    if ((*mix++ = channel->auxASurround.current) != 0) {
        control |= CTRL_A_SURROUND;
    }
    *mix++ = 0;
    if ((*mix++ = channel->auxBSurround.current) != 0) {
        control |= CTRL_B_SURROUND;
    }
    *mix++ = 0;
    if ((*mix++ = channel->auxCSurround.current) != 0) {
        control |= CTRL_C_SURROUND;
    }
    *mix++ = 0;

    voice->mixerControl = control;
    voice->syncFlags |= SYNC_MIXER_CONTROL | SYNC_MIX | SYNC_ENVELOPE;

    /* these sounds are never played on the Wii Remotes */
    memset(voice->remoteMix, 0, sizeof(voice->remoteMix));
    voice->remote = 0;
    voice->syncFlags |= SYNC_REMOTE | SYNC_REMOTE_MIX;

    OSRestoreInterrupts(enabled);
}
