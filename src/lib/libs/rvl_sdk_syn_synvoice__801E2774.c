/* lib/libs/rvl_sdk_syn_synvoice__801E2774.c: __HBMSYNServiceVoice. Belongs to lib/libs/rvl_sdk_syn_synvoice.c, kept apart because its declarations differ from its neighbours'. */
/* 801E2774 size 0xF0 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 */
/* The part of a hardware voice (AX voice) that this file touches.
   "block" is the parameter block that is handed to the DSP. */
typedef struct AxVoice {
    u8  links[0x14];
    void* userContext;          /* 0x14: the synthesizer that owns the voice */
    u32 indexKey;               /* 0x18: key into the voice index list */
    u32 syncFlags;              /* 0x1C: which parts of the block have changed */
    u8  pad20[0x10];
    u16 srcSelect;              /* 0x30: which resampler the DSP uses */
    u8  pad32[6];
    u16 state;                  /* 0x38: 0 = stopped, 1 = running */
    u8  pad3A[0x5C];
    u16 loopFlag;               /* 0x96 */
    u16 sampleFormat;           /* 0x98 */
    u16 loopAddress[2];         /* 0x9A: all addresses are high half, low half */
    u16 endAddress[2];          /* 0x9E */
    u16 currentAddress[2];      /* 0xA2 */
    u16 adpcmCoefs[16];         /* 0xA6 */
    u16 adpcmGain;              /* 0xC6 */
    u16 adpcmPredScale;         /* 0xC8 */
    u16 adpcmHistory[2];        /* 0xCA */
    u16 srcRatio[2];            /* 0xCE: playback speed, 16.16 fixed point */
    u16 srcAddressFraction;     /* 0xD2 */
    u16 srcLastSamples[4];      /* 0xD4 */
    u16 loopPredScale;          /* 0xDC */
    u16 loopHistory[2];         /* 0xDE */
} AxVoice;

/* How a region of keys plays its sample. */
typedef struct SynRegion {
    u8  baseNote;              /* 0x00: key at which the sample sounds unchanged */
    s16 tuneCents;               /* 0x02: in cents */
    s32 attenuation;            /* 0x04 */
    u32 loopStart;              /* 0x08: in samples */
    u32 loopLength;             /* 0x0C: in samples */
} SynRegion;

typedef struct SynSample {
    u16 format;                 /* 0x00 */
    u16 sampleRate;             /* 0x02: in Hz */
    u32 offset;                 /* 0x04: from the start of the sample memory */
    u32 length;                 /* 0x08: in samples */
} SynSample;

/* Decoder state of a compressed sample. */
typedef struct SynAdpcm {
    u16 coefs[16];              /* 0x00 */
    u16 gain;                   /* 0x20 */
    u16 predScale;              /* 0x22 */
    u16 history[2];             /* 0x24 */
    u16 loopPredScale;          /* 0x28 */
    u16 loopHistory[2];         /* 0x2A */
} SynAdpcm;

struct Synth;

/* One sounding note. */
typedef struct SynVoice {
    void* next;                 /* 0x00 */
    AxVoice* axVoice;           /* 0x04 */
    struct Synth* synth;        /* 0x08 */
    u8  midiChannel;            /* 0x0C */
    u8  key;                    /* 0x0D */
    u8  velocity;               /* 0x0E */
    SynRegion* region;          /* 0x10 */
    void* articulation;         /* 0x14 */
    SynSample* sample;          /* 0x18 */
    SynAdpcm* adpcm;            /* 0x1C */
    s32 isLooped;               /* 0x20 */
    f32 sampleRateRatio;        /* 0x24: sample rate against the output rate */
    s32 cents;                  /* 0x28: distance to the unity note, 16.16 fixed point */
    s32 attenuation;            /* 0x2C */
    u32 envelopeState;          /* 0x30 */
    u8  pad34[0x18];
} SynVoice;                     /* 0x4C bytes */

/* A software synthesizer with its 16 MIDI channels. */
typedef struct Synth {
    u8  pad00[0x1C];
    u32 pcm16Base;              /* 0x1C: sample memory, counted in 16-bit samples */
    u32 pcm8Base;               /* 0x20: the same in bytes */
    u32 adpcmBase;              /* 0x24: the same in nibbles */
    u8  pad28[0x3DC];
    s32 activeVoices;           /* 0x404 */
    SynVoice* playing[16][128]; /* 0x408: voice for each channel and key */
} Synth;

extern SynVoice* __SYNVoice;

void __HBMSYNRunVolumeEnvelope(SynVoice* voice);
void HBMMIXReleaseChannel(AxVoice* axVoice);
void HBMFreeIndexByKey(u32 key);
void AXFreeVoice(AxVoice* axVoice);
void __HBMSYNUpdateMix(SynVoice* voice);
void __HBMSYNUpdateSrc(SynVoice* voice);

enum { ENVELOPE_FINISHED = 4 };

/* Moves one note forward by one sound frame, and frees it once it has died away. */
void __HBMSYNServiceVoice(int index) {
    SynVoice* voice = &__SYNVoice[index];
    Synth* synth = voice->synth;

    if (synth != NULL) {
        /* A sample without a loop ends by itself when the DSP reaches its last sample. */
        if (voice->isLooped == 0 && voice->axVoice->state == 0) {
            if (synth->playing[voice->midiChannel][voice->key] == voice) {
                synth->playing[voice->midiChannel][voice->key] = NULL;
            }
            voice->envelopeState = ENVELOPE_FINISHED;
        }

        __HBMSYNRunVolumeEnvelope(voice);

        if (voice->envelopeState == ENVELOPE_FINISHED) {
            voice->synth = NULL;
            HBMMIXReleaseChannel(voice->axVoice);
            HBMFreeIndexByKey(voice->axVoice->indexKey);
            AXFreeVoice(voice->axVoice);
            synth->activeVoices--;
        } else {
            __HBMSYNUpdateMix(voice);
            __HBMSYNUpdateSrc(voice);
        }
    }
}
