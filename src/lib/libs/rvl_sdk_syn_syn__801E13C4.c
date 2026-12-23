/* lib/libs/rvl_sdk_syn_syn__801E13C4.c: HBMSYNInitSynth. Belongs to lib/libs/rvl_sdk_syn_syn.c, kept apart because its declarations differ from its neighbours'. */
/* 801E13C4 size 0x188 likely: parses wavetable offsets */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -sdata 0 -sdata2 0 */
/* The part of a hardware voice (AX voice) that this file touches. */
struct AxVoice {
    u8  pad00[0x18];
    u32 indexKey;               /* 0x18: key into the voice index list */
    u32 syncFlags;              /* 0x1C: which parts of the voice have changed */
    u8  pad20[0x18];
    u16 state;                  /* 0x38: 0 = stopped, 1 = running */
};

/* How a region of keys plays its sample. 0x18 bytes. */
struct SynRegion {
    u8  baseNote;              /* 0x00: key at which the sample sounds unchanged */
    s16 tuneCents;               /* 0x02: in cents */
    s32 attenuation;            /* 0x04 */
    u32 loopStart;              /* 0x08: in samples */
    u32 loopLength;             /* 0x0C: in samples */
    u32 envelopeIndex;      /* 0x10 */
    u32 waveformIndex;            /* 0x14 */
};

/* How a note swells and dies away. Times are in time cents: 1200 * log2(seconds) as 16.16 fixed
   point, with TIME_NONE for "no time at all". 0x50 bytes. */
struct SynArticulation {
    u8  pad00[0x18];
    s32 attackTime;             /* 0x18 */
    s32 decayTime;              /* 0x1C */
    s32 sustainAttenuation;     /* 0x20: level that a held note settles at */
    s32 releaseRate;            /* 0x24: change per sound frame after the key is let go */
    s32 velocityToAttack;       /* 0x28: how much the velocity changes the attack time */
    s32 keyToDecay;             /* 0x2C: how much the key changes the decay time */
    u8  pad30[0x20];
};

/* 0x10 bytes. */
struct SynSample {
    u16 format;                 /* 0x00 */
    u16 sampleRate;             /* 0x02: in Hz */
    u32 offset;                 /* 0x04: from the start of the sample memory */
    u32 length;                 /* 0x08: in samples */
    u16 codecIndex;             /* 0x0C */
};

/* Decoder state of a compressed sample. 0x2E bytes. */
struct SynAdpcm {
    u16 coefs[16];              /* 0x00 */
    u16 gain;                   /* 0x20 */
    u16 predScale;              /* 0x22 */
    u16 history[2];             /* 0x24 */
    u16 loopPredScale;          /* 0x28 */
    u16 loopHistory[2];         /* 0x2A */
};

/* For every key the index of its region, or NO_REGION. */
struct SynProgram {
    u16 regionOfKey[128];
};

struct HBMSYNSYNTH;

/* One sounding note. Attenuations are tenths of a decibel in 16.16 fixed point; 0 is full volume. */
struct SynVoice {
    void* next;                 /* 0x00 */
    AxVoice* axVoice;           /* 0x04 */
    HBMSYNSYNTH* synth;         /* 0x08: NULL when the voice is free */
    u8  midiChannel;            /* 0x0C */
    u8  key;                    /* 0x0D */
    u8  velocity;               /* 0x0E */
    u8  pan;                    /* 0x0F */
    SynRegion* region;          /* 0x10 */
    SynArticulation* articulation; /* 0x14 */
    SynSample* sample;          /* 0x18 */
    SynAdpcm* adpcm;            /* 0x1C */
    s32 isLooped;               /* 0x20 */
    f32 sampleRateRatio;        /* 0x24 */
    s32 cents;                  /* 0x28 */
    s32 attenuation;            /* 0x2C */
    u32 envelopeState;          /* 0x30 */
    s32 envelope;               /* 0x34: attenuation that the envelope adds */
    s32 attackPosition;         /* 0x38: place in the attack table, 16.16 fixed point */
    s32 attackStep;             /* 0x3C: added to it every sound frame */
    s32 decayRate;              /* 0x40: change per sound frame */
    s32 sustainAttenuation;     /* 0x44 */
    s32 releaseRate;            /* 0x48 */
};                              /* 0x4C bytes */

/* A software synthesizer with its 16 MIDI channels. */
struct HBMSYNSYNTH {
    HBMSYNSYNTH* next;          /* 0x000 */
    SynProgram* firstPrograms;  /* 0x004: first block of the sound bank, not used by the player */
    SynProgram* programs;       /* 0x008 */
    SynRegion* regions;         /* 0x00C */
    SynArticulation* articulations; /* 0x010 */
    SynSample* samples;         /* 0x014 */
    SynAdpcm* adpcms;           /* 0x018 */
    u32 pcm16Base;              /* 0x01C: sample memory, counted in 16-bit samples */
    u32 pcm8Base;               /* 0x020: the same in bytes */
    u32 adpcmBase;              /* 0x024: the same in nibbles */
    SynProgram* channelProgram[16]; /* 0x028 */
    s32 masterVolume;           /* 0x068 */
    s32 channelVolume[16];      /* 0x06C */
    s32 channelAuxA[16];        /* 0x0AC: how much goes to the first effect */
    u8  channelPan[16];         /* 0x0EC: 0 = left, 64 = middle, 127 = right */
    u8  input[256][3];          /* 0x0FC: MIDI messages waiting for the next sound frame */
    u8* inputEnd;               /* 0x3FC: where the next message goes */
    u32 inputCount;            /* 0x400 */
    s32 activeVoices;           /* 0x404 */
    SynVoice* playing[16][128]; /* 0x408: voice for each channel and key */
};

enum {
    VOICE_COUNT = 16,
    CHANNEL_COUNT = 16,
    KEY_COUNT = 128
};

/* A sound bank starts with the places of its tables, counted from its own start. */
struct SoundBank {
    u32 firstPrograms;
    u32 programs;
    u32 regions;
    u32 articulations;
    u32 samples;
    u32 adpcms;
};

extern "C" {
u32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(u32 enabled);
void __HBMSYNResetAllControllers(HBMSYNSYNTH* synth);

extern HBMSYNSYNTH* __SYNSynthList;

/* Prepares a synthesizer that plays the given sound bank, and adds it to the list.
   samples is the address of the sample data in main memory. */
void HBMSYNInitSynth(HBMSYNSYNTH* synth, SoundBank* bank, u32 samples) {
    u32 physical;
    u32 channel;
    u32 key;
    u32 enabled;
    u8* start = (u8*)bank;

    synth->firstPrograms = (SynProgram*)(start + bank->firstPrograms);
    synth->programs = (SynProgram*)(start + bank->programs);
    synth->regions = (SynRegion*)(start + bank->regions);
    synth->articulations = (SynArticulation*)(start + bank->articulations);
    synth->samples = (SynSample*)(start + bank->samples);
    synth->adpcms = (SynAdpcm*)(start + bank->adpcms);

    /* The DSP wants physical addresses, counted in the unit of each sample format. */
    physical = samples - 0x80000000;
    synth->pcm16Base = physical / 2;
    synth->pcm8Base = physical;
    synth->adpcmBase = physical * 2;

    synth->masterVolume = 0;
    __HBMSYNResetAllControllers(synth);

    synth->inputEnd = &synth->input[0][0];
    synth->inputCount = 0;
    synth->activeVoices = 0;

    for (channel = 0; channel < CHANNEL_COUNT; channel++) {
        for (key = 0; key < KEY_COUNT; key++) {
            synth->playing[channel][key] = NULL;
        }
    }

    /* the sound interrupt walks this list */
    enabled = OSDisableInterrupts();
    if (__SYNSynthList != NULL) {
        synth->next = __SYNSynthList;
    } else {
        synth->next = NULL;
    }
    __SYNSynthList = synth;
    OSRestoreInterrupts(enabled);
}
}
