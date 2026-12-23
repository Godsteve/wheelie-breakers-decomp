/* lib/libs/rvl_sdk_syn_synpitch__801E1FE4.c: __HBMSYNGetRelativePitch. Belongs to lib/libs/rvl_sdk_syn_synpitch.c, kept apart because its declarations differ from its neighbours'. */
/* 801E1FE4 size 0x110 likely: cents tables */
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

/* Frequency factors. One octave is 1200 cents, one semitone is 100. */
/* 0 to 99 cents up */
static f32 centsUp[100] = {
    1.0f, 1.000578f, 1.001156f, 1.001734f, 1.002313f, 1.002892f,
    1.003472f, 1.004052f, 1.004632f, 1.005212f, 1.005793f, 1.006374f,
    1.006956f, 1.007537f, 1.00812f, 1.008702f, 1.009285f, 1.009868f,
    1.010451f, 1.011035f, 1.011619f, 1.012204f, 1.012789f, 1.013374f,
    1.013959f, 1.014545f, 1.015132f, 1.015718f, 1.016305f, 1.016892f,
    1.01748f, 1.018068f, 1.018656f, 1.019244f, 1.019833f, 1.020423f,
    1.021012f, 1.021602f, 1.022192f, 1.022783f, 1.023374f, 1.023965f,
    1.024557f, 1.025149f, 1.025741f, 1.026334f, 1.026927f, 1.02752f,
    1.028114f, 1.028708f, 1.029302f, 1.029897f, 1.030492f, 1.031087f,
    1.031683f, 1.032279f, 1.032876f, 1.033472f, 1.03407f, 1.034667f,
    1.035265f, 1.035863f, 1.036462f, 1.03706f, 1.03766f, 1.038259f,
    1.038859f, 1.039459f, 1.04006f, 1.040661f, 1.041262f, 1.041864f,
    1.042466f, 1.043068f, 1.043671f, 1.044274f, 1.044877f, 1.045481f,
    1.046085f, 1.046689f, 1.047294f, 1.047899f, 1.048505f, 1.049111f,
    1.049717f, 1.050323f, 1.05093f, 1.051537f, 1.052145f, 1.052753f,
    1.053361f, 1.05397f, 1.054579f, 1.055188f, 1.055798f, 1.056408f,
    1.057018f, 1.057629f, 1.05824f, 1.058851f,
};

/* 0 to 11 octaves up */
static f32 octavesUp[12] = {
    1.0f, 2.0f, 4.0f, 8.0f, 16.0f, 32.0f,
    64.0f, 128.0f, 256.0f, 512.0f, 1024.0f, 2048.0f,
};

/* 0 to 11 semitones up */
static f32 semitonesUp[12] = {
    1.0f, 1.059463f, 1.122462f, 1.189207f, 1.259921f, 1.33484f,
    1.414214f, 1.498307f, 1.587401f, 1.681793f, 1.781797f, 1.887749f,
};

/* 0 to 127 semitones down */
static f32 semitonesDown[128] = {
    1.0f, 0.943874f, 0.890899f, 0.840896f, 0.793701f, 0.749154f,
    0.707107f, 0.66742f, 0.629961f, 0.594604f, 0.561231f, 0.529732f,
    0.5f, 0.471937f, 0.445449f, 0.420448f, 0.39685f, 0.374577f,
    0.353553f, 0.33371f, 0.31498f, 0.297302f, 0.280616f, 0.264866f,
    0.25f, 0.235969f, 0.222725f, 0.210224f, 0.198425f, 0.187288f,
    0.176777f, 0.166855f, 0.15749f, 0.148651f, 0.140308f, 0.132433f,
    0.125f, 0.117984f, 0.111362f, 0.105112f, 0.099213f, 0.093644f,
    0.088388f, 0.083427f, 0.078745f, 0.074325f, 0.070154f, 0.066216f,
    0.0625f, 0.058992f, 0.055681f, 0.052556f, 0.049606f, 0.046822f,
    0.044194f, 0.041714f, 0.039373f, 0.037163f, 0.035077f, 0.033108f,
    0.03125f, 0.029496f, 0.027841f, 0.026278f, 0.024803f, 0.023411f,
    0.022097f, 0.020857f, 0.019686f, 0.018581f, 0.017538f, 0.016554f,
    0.015625f, 0.014748f, 0.01392f, 0.013139f, 0.012402f, 0.011706f,
    0.011049f, 0.010428f, 0.009843f, 0.009291f, 0.008769f, 0.008277f,
    0.007813f, 0.007374f, 0.00696f, 0.00657f, 0.006201f, 0.005853f,
    0.005524f, 0.005214f, 0.004922f, 0.004645f, 0.004385f, 0.004139f,
    0.003906f, 0.003687f, 0.00348f, 0.003285f, 0.0031f, 0.002926f,
    0.002762f, 0.002607f, 0.002461f, 0.002323f, 0.002192f, 0.002069f,
    0.001953f, 0.001844f, 0.00174f, 0.001642f, 0.00155f, 0.001463f,
    0.001381f, 0.001304f, 0.00123f, 0.001161f, 0.001096f, 0.001035f,
    0.000977f, 0.000922f, 0.00087f, 0.000821f, 0.000775f, 0.000732f,
    0.000691f, 0.000652f,
};

/* Turns the pitch distance of a note into a factor for its playback speed. */
f32 __HBMSYNGetRelativePitch(SynVoice* voice) {
    s32 cents = voice->cents;
    s32 semitones;
    s32 octaves;

    cents /= 65536;
    if (cents > 0) {
        octaves = cents / 1200;
        semitones = cents % 1200 / 100;
        cents = cents % 100;
        return centsUp[cents] * (octavesUp[octaves] * semitonesUp[semitones]);
    }

    if (cents < 0) {
        /* Go down to the next lower semitone, then up again by the remaining cents. */
        semitones = cents / 100;
        cents %= 100;
        if (cents != 0) {
            cents += 100;
            semitones--;
        }
        /* the distance in bytes: with semitonesDown[-semitones] the compiler negates at another place */
        return *(f32*)((u8*)semitonesDown + -(semitones * 4)) * centsUp[cents];
    }

    return 1.0f;
}
