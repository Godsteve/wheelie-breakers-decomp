/* lib/libs/rvl_sdk_syn_synctrl__801E1958.c: __HBMSYNMidiIn__FP11HBMSYNSYNTHPUc. Belongs to lib/libs/rvl_sdk_syn_synctrl.c, kept apart because its declarations differ from its neighbours'. */
/* 801E1958 size 0x128 likely: MIDI status switch */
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

/* The upper half of the first byte of a MIDI message. */
enum {
    MIDI_NOTE_OFF = 0x8,
    MIDI_NOTE_ON = 0x9,
    MIDI_CONTROL_CHANGE = 0xB,
    MIDI_PROGRAM_CHANGE = 0xC
};

/* Controllers that the synthesizer knows. */
enum {
    CONTROLLER_VOLUME = 7,
    CONTROLLER_PAN = 10,
    CONTROLLER_EFFECT = 91
};

extern "C" {
void __HBMSYNSetVoiceToRelease(SynVoice* voice);

/* Attenuation for each MIDI volume from 0 to 127. */
extern s32 __HBMSYNVolumeAttenuation[];
}

void __HBMSYNNoteOn(HBMSYNSYNTH* synth, u8 channel, u8 key, u8 velocity);

/* Lets go of the note that sounds on a key, if there is one. */
static inline void NoteOff(HBMSYNSYNTH* synth, u8 channel, u8 key) {
    SynVoice* voice = synth->playing[channel][key];
    if (voice != NULL) {
        __HBMSYNSetVoiceToRelease(voice);
        synth->playing[channel][key] = NULL;
    }
}

/* Stores a new setting of a MIDI channel. Volumes are turned into attenuations. */
static inline void ControlChange(HBMSYNSYNTH* synth, u8 channel, u8 controller, u8 value) {
    switch (controller) {
    case CONTROLLER_VOLUME:
        synth->channelVolume[channel] = __HBMSYNVolumeAttenuation[value];
        break;
    case CONTROLLER_PAN:
        synth->channelPan[channel] = value;
        break;
    case CONTROLLER_EFFECT:
        synth->channelAuxA[channel] = __HBMSYNVolumeAttenuation[value];
        break;
    }
}

/* Chooses the instrument of a MIDI channel. */
static inline void ProgramChange(HBMSYNSYNTH* synth, u8 channel, u8 program) {
    synth->channelProgram[channel] = &synth->programs[program];
}

/* Carries out one MIDI message. Kinds that the synthesizer does not know are skipped. */
void __HBMSYNMidiIn(HBMSYNSYNTH* synth, u8* message) {
    u8 status = message[0];
    u8 data = message[1];           /* key, controller or program */
    u8 channel = status & 0xF;

    switch (status >> 4) {
    case MIDI_NOTE_OFF:
        NoteOff(synth, channel, data);
        break;
    case MIDI_NOTE_ON:
        __HBMSYNNoteOn(synth, channel, data, message[2]);
        break;
    case MIDI_CONTROL_CHANGE:
        ControlChange(synth, channel, data, message[2]);
        break;
    case MIDI_PROGRAM_CHANGE:
        ProgramChange(synth, channel, data);
        break;
    }
}
