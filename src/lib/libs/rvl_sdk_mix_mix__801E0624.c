/* lib/libs/rvl_sdk_mix_mix__801E0624.c: HBMMIXUpdateSettings. Belongs to lib/libs/rvl_sdk_mix_mix.c, kept apart because its declarations differ from its neighbours'. */
/* 801E0624 size 0xAFC likely: runs every audio frame over 16 channels */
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
HBMMIXChannel sChannels[CHANNEL_COUNT];
static s32 sInitialized;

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

/* The sound processor works on 96 samples per sound frame. */
#define SAMPLES_PER_FRAME 96

/* Hands changed volumes to the sound processor; called once per sound frame (3 ms).
   A volume never jumps, which would click: it moves to its target within one frame.
   In the frame after that the target becomes the current volume and the movement stops. */
extern "C" void HBMMIXUpdateSettings(void) {
    int i;

    if (!sInitialized) {
        return;
    }

    for (i = 0; i < CHANNEL_COUNT; i++) {
        s32 levelsDirty;
        s32 inputDirty;
        HBMMIXChannel* channel = &__MIXChannel[i];
        AxVoice* voice = channel->voice;
        u32 control;

        inputDirty = 0;
        levelsDirty = 0;

        if (voice == NULL) {
            continue;
        }
        control = 0;

        /* the input volume */
        if (channel->flags & MIX_INPUT_MOVING) {
            channel->inputLevel.current = channel->inputLevel.target;
            inputDirty = 1;
            channel->flags &= ~MIX_INPUT_MOVING;
        }
        if (channel->flags & MIX_INPUT_CHANGED) {
            channel->inputLevel.target = GetGain(channel->input);
            inputDirty = 1;
            channel->flags &= ~MIX_INPUT_CHANGED;
            channel->flags |= MIX_INPUT_MOVING;
        }

        /* the volumes of all outputs */
        if (channel->flags & MIX_LEVELS_MOVING) {
            levelsDirty = 1;
            channel->left.current = channel->left.target;
            channel->right.current = channel->right.target;
            channel->surround.current = channel->surround.target;
            channel->auxALeft.current = channel->auxALeft.target;
            channel->auxARight.current = channel->auxARight.target;
            channel->auxASurround.current = channel->auxASurround.target;
            channel->auxBLeft.current = channel->auxBLeft.target;
            channel->auxBRight.current = channel->auxBRight.target;
            channel->auxBSurround.current = channel->auxBSurround.target;
            channel->auxCLeft.current = channel->auxCLeft.target;
            channel->auxCRight.current = channel->auxCRight.target;
            channel->auxCSurround.current = channel->auxCSurround.target;
            channel->flags &= ~MIX_LEVELS_MOVING;
        }
        if (channel->flags & MIX_LEVELS_CHANGED) {
            switch (__MIXSoundMode) {
            case SOUND_MODE_MONO:
                channel->left.target = GetGain(channel->fader + channel->panFront);
                channel->right.target = GetGain(channel->fader + channel->panFront);
                channel->surround.target = GetGain(channel->fader + channel->panRear - 30);
                channel->auxALeft.target = GetGain(channel->panFront + (channel->fader + channel->auxA));
                channel->auxARight.target = GetGain(channel->panFront + (channel->fader + channel->auxA));
                channel->auxASurround.target = GetGain(channel->fader + channel->auxA + channel->panRear - 30);
                channel->auxBLeft.target = 0;
                channel->auxBRight.target = 0;
                channel->auxBSurround.target = 0;
                channel->auxCLeft.target = 0;
                channel->auxCRight.target = 0;
                channel->auxCSurround.target = 0;
                break;

            case SOUND_MODE_STEREO:
                channel->left.target = GetGain(channel->panFront + (channel->fader + channel->panLeft));
                channel->right.target = GetGain(channel->panFront + (channel->fader + channel->panRight));
                channel->surround.target = GetGain(channel->fader + channel->panRear - 30);
                channel->auxALeft.target = GetGain(channel->panFront + channel->panLeft + (channel->fader + channel->auxA));
                channel->auxARight.target = GetGain(channel->panFront + channel->panRight + (channel->fader + channel->auxA));
                channel->auxASurround.target = GetGain(channel->fader + channel->auxA + channel->panRear - 30);
                channel->auxBLeft.target = 0;
                channel->auxBRight.target = 0;
                channel->auxBSurround.target = 0;
                channel->auxCLeft.target = 0;
                channel->auxCRight.target = 0;
                channel->auxCSurround.target = 0;
                break;

            case SOUND_MODE_DPL2:
                /* surround and aux C now carry the left and the right rear speaker */
                channel->left.target = GetGain(channel->panFront + (channel->fader + channel->panLeft));
                channel->right.target = GetGain(channel->panFront + (channel->fader + channel->panRight));
                channel->surround.target = GetGain(channel->panRear + (channel->fader + channel->panRearLeft));
                channel->auxCLeft.target = GetGain(channel->panRear + (channel->fader + channel->panRearRight));
                channel->auxALeft.target = GetGain(channel->panFront + channel->panLeft + (channel->fader + channel->auxA));
                channel->auxARight.target = GetGain(channel->panFront + channel->panRight + (channel->fader + channel->auxA));
                channel->auxASurround.target = GetGain(channel->panRear + channel->panRearLeft + (channel->fader + channel->auxA));
                channel->auxCRight.target = GetGain(channel->panRear + channel->panRearRight + (channel->fader + channel->auxA));
                channel->auxBLeft.target = 0;
                channel->auxBRight.target = 0;
                channel->auxBSurround.target = 0;
                channel->auxCSurround.target = 0;
                control |= CTRL_DPL2;
                break;
            }
            levelsDirty = 1;
            channel->flags &= ~MIX_LEVELS_CHANGED;
            channel->flags |= MIX_LEVELS_MOVING;
        }

        if (inputDirty) {
            voice->envelope.volume = channel->inputLevel.current;
            voice->envelope.delta = (channel->inputLevel.target - channel->inputLevel.current) / SAMPLES_PER_FRAME;
            voice->syncFlags |= SYNC_ENVELOPE;
        }

        if (levelsDirty) {
            /* outputs that are silent are switched off to save time */
            if ((voice->mix[OUT_LEFT].volume = channel->left.current) != 0) {
                control |= CTRL_LEFT;
            }
            if ((voice->mix[OUT_LEFT].delta = (channel->left.target - channel->left.current) / SAMPLES_PER_FRAME) != 0) {
                control |= CTRL_RAMP;
            }
            if ((voice->mix[OUT_RIGHT].volume = channel->right.current) != 0) {
                control |= CTRL_RIGHT;
            }
            if ((voice->mix[OUT_RIGHT].delta = (channel->right.target - channel->right.current) / SAMPLES_PER_FRAME) != 0) {
                control |= CTRL_RAMP;
            }
            if ((voice->mix[OUT_AUX_A_LEFT].volume = channel->auxALeft.current) != 0) {
                control |= CTRL_A_LEFT;
            }
            if ((voice->mix[OUT_AUX_A_LEFT].delta = (channel->auxALeft.target - channel->auxALeft.current) / SAMPLES_PER_FRAME) != 0) {
                control |= CTRL_A_RAMP;
            }
            if ((voice->mix[OUT_AUX_A_RIGHT].volume = channel->auxARight.current) != 0) {
                control |= CTRL_A_RIGHT;
            }
            if ((voice->mix[OUT_AUX_A_RIGHT].delta = (channel->auxARight.target - channel->auxARight.current) / SAMPLES_PER_FRAME) != 0) {
                control |= CTRL_A_RAMP;
            }
            if ((voice->mix[OUT_AUX_B_LEFT].volume = channel->auxBLeft.current) != 0) {
                control |= CTRL_B_LEFT;
            }
            if ((voice->mix[OUT_AUX_B_LEFT].delta = (channel->auxBLeft.target - channel->auxBLeft.current) / SAMPLES_PER_FRAME) != 0) {
                control |= CTRL_B_RAMP;
            }
            if ((voice->mix[OUT_AUX_B_RIGHT].volume = channel->auxBRight.current) != 0) {
                control |= CTRL_B_RIGHT;
            }
            if ((voice->mix[OUT_AUX_B_RIGHT].delta = (channel->auxBRight.target - channel->auxBRight.current) / SAMPLES_PER_FRAME) != 0) {
                control |= CTRL_B_RAMP;
            }
            if ((voice->mix[OUT_AUX_C_LEFT].volume = channel->auxCLeft.current) != 0) {
                control |= CTRL_C_LEFT;
            }
            if ((voice->mix[OUT_AUX_C_LEFT].delta = (channel->auxCLeft.target - channel->auxCLeft.current) / SAMPLES_PER_FRAME) != 0) {
                control |= CTRL_C_RAMP;
            }
            if ((voice->mix[OUT_AUX_C_RIGHT].volume = channel->auxCRight.current) != 0) {
                control |= CTRL_C_RIGHT;
            }
            if ((voice->mix[OUT_AUX_C_RIGHT].delta = (channel->auxCRight.target - channel->auxCRight.current) / SAMPLES_PER_FRAME) != 0) {
                control |= CTRL_C_RAMP;
            }
            if ((voice->mix[OUT_SURROUND].volume = channel->surround.current) != 0) {
                control |= CTRL_SURROUND;
            }
            if ((voice->mix[OUT_SURROUND].delta = (channel->surround.target - channel->surround.current) / SAMPLES_PER_FRAME) != 0) {
                control |= CTRL_SURROUND_RAMP;
            }
            if ((voice->mix[OUT_AUX_A_SURROUND].volume = channel->auxASurround.current) != 0) {
                control |= CTRL_A_SURROUND;
            }
            if ((voice->mix[OUT_AUX_A_SURROUND].delta = (channel->auxASurround.target - channel->auxASurround.current) / SAMPLES_PER_FRAME) != 0) {
                control |= CTRL_A_SURROUND_RAMP;
            }
            if ((voice->mix[OUT_AUX_B_SURROUND].volume = channel->auxBSurround.current) != 0) {
                control |= CTRL_B_SURROUND;
            }
            if ((voice->mix[OUT_AUX_B_SURROUND].delta = (channel->auxBSurround.target - channel->auxBSurround.current) / SAMPLES_PER_FRAME) != 0) {
                control |= CTRL_B_SURROUND_RAMP;
            }
            if ((voice->mix[OUT_AUX_C_SURROUND].volume = channel->auxCSurround.current) != 0) {
                control |= CTRL_C_SURROUND;
            }
            if ((voice->mix[OUT_AUX_C_SURROUND].delta = (channel->auxCSurround.target - channel->auxCSurround.current) / SAMPLES_PER_FRAME) != 0) {
                control |= CTRL_C_SURROUND_RAMP;
            }

            voice->mixerControl = control;
            voice->syncFlags |= SYNC_MIXER_CONTROL | SYNC_MIX;
        }
    }
}
