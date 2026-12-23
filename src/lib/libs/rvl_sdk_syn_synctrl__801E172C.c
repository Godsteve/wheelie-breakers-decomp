/* lib/libs/rvl_sdk_syn_synctrl__801E172C.c: __HBMSYNNoteOn__FP11HBMSYNSYNTHUcUcUc. Belongs to lib/libs/rvl_sdk_syn_synctrl.c, kept apart because its declarations differ from its neighbours'. */
/* 801E172C size 0x22C likely: position in the library object order, behaviour and call structure */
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

#define TRUE  1
#define FALSE 0

enum {
    VOICE_COUNT = 16,
    CHANNEL_COUNT = 16,
    KEY_COUNT = 128
};

enum {
    NO_REGION = 0xFFFF,
    AX_SYNC_STATE = 4,
    AX_PRIORITY_HIGHEST = 31
};

extern "C" {
AxVoice* AXAcquireVoice(u32 priority, void (*onLost)(void* axVoice), HBMSYNSYNTH* owner);
void AXFreeVoice(AxVoice* axVoice);
s32 HBMAllocIndex(u32 key);
void HBMFreeIndex(s32 index);
void HBMMIXInitChannel(AxVoice* axVoice, s32 input, s32 auxA, s32 pan, s32 fader);
void HBMMIXReleaseChannel(AxVoice* axVoice);

void __HBMSYNClearVoiceReferences(void* axVoice);
void __HBMSYNSetVoiceToRelease(SynVoice* voice);
void __HBMSYNSetupPitch(SynVoice* voice);
void __HBMSYNSetupVolume(SynVoice* voice);
void __HBMSYNSetupPan(SynVoice* voice);
void __HBMSYNSetupVolumeEnvelope(SynVoice* voice);
s32 __HBMSYNGetVoiceFader(SynVoice* voice);
s32 __HBMSYNGetVoiceInput(SynVoice* voice);
void __HBMSYNSetupSample(SynVoice* voice);
void __HBMSYNSetupSrc(SynVoice* voice);

extern SynVoice* __SYNVoice;
}

/* Looks up everything the sound bank says about a key. Returns FALSE if it has no sound. */
static inline s32 FindSound(SynVoice* voice, HBMSYNSYNTH* synth, s32 channel, s32 key) {
    SynProgram* program = synth->channelProgram[channel];
    u16 regionIndex = program->regionOfKey[key];

    if (regionIndex == NO_REGION) {
        return FALSE;
    }
    voice->region = &synth->regions[regionIndex];
    voice->articulation = &synth->articulations[voice->region->envelopeIndex];
    voice->sample = &synth->samples[voice->region->waveformIndex];
    voice->adpcm = &synth->adpcms[voice->sample->codecIndex];
    return TRUE;
}

/* Lets go of the note that sounds on a key, if there is one. */
static inline void NoteOff(HBMSYNSYNTH* synth, u8 channel, u8 key) {
    SynVoice* voice = synth->playing[channel][key];
    if (voice != NULL) {
        __HBMSYNSetVoiceToRelease(voice);
        synth->playing[channel][key] = NULL;
    }
}

/* Starts a note. As usual in MIDI, a velocity of 0 means that the key is let go. */
void __HBMSYNNoteOn(HBMSYNSYNTH* synth, u8 channel, u8 key, u8 velocity) {
    AxVoice* axVoice;
    s32 index;
    SynVoice* voice;

    if (velocity != 0) {
        /* The key may still sound from an earlier note. */
        if (synth->playing[channel][key] != NULL) {
            __HBMSYNSetVoiceToRelease(synth->playing[channel][key]);
            synth->playing[channel][key] = NULL;
        }

        axVoice = AXAcquireVoice(AX_PRIORITY_HIGHEST, __HBMSYNClearVoiceReferences, synth);
        if (axVoice != NULL) {
            index = HBMAllocIndex(axVoice->indexKey);
            if (index >= 0) {
                voice = &__SYNVoice[index];
                voice->axVoice = axVoice;
                voice->synth = synth;
                voice->midiChannel = channel;
                voice->key = key;
                voice->velocity = velocity;

                if (FindSound(voice, synth, channel, key)) {
                    synth->playing[channel][key] = voice;
                    synth->activeVoices++;

                    __HBMSYNSetupPitch(voice);
                    __HBMSYNSetupVolume(voice);
                    __HBMSYNSetupPan(voice);
                    __HBMSYNSetupVolumeEnvelope(voice);

                    /* The mixer counts in whole tenths of a decibel. */
                    s32 fader = __HBMSYNGetVoiceFader(voice);
                    HBMMIXInitChannel(axVoice, __HBMSYNGetVoiceInput(voice),
                                      synth->channelAuxA[channel] >> 16, synth->channelPan[channel],
                                      fader);

                    __HBMSYNSetupSample(voice);
                    __HBMSYNSetupSrc(voice);

                    axVoice->state = 1;
                    axVoice->syncFlags |= AX_SYNC_STATE;
                } else {
                    /* nothing to play, so give everything back */
                    voice->synth = NULL;
                    HBMMIXReleaseChannel(axVoice);
                    HBMFreeIndex(index);
                    AXFreeVoice(axVoice);
                }
            } else {
                AXFreeVoice(axVoice);
            }
        }
    } else {
        NoteOff(synth, channel, key);
    }
}
