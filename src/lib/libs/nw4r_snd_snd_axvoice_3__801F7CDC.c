/* lib/libs/nw4r_snd_snd_axvoice_3__801F7CDC.c: nw4r_snd_AxVoice_GetSampleByDspAddress. Belongs to lib/libs/nw4r_snd_snd_axvoice_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801F7CDC size 0x68 likely: wraps one AXVPB, object order, AX register writes */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Converts a DSP address to the number of samples from base, the start of the sound data. The address counts in
 * nibbles, bytes or 16-bit words, depending on the format. */
extern "C" u32 nw4r_snd_AxVoice_GetSampleByDspAddress(const void* base, u32 addr, AxVoice::Format format) {
    if (base != NULL) {
        base = OSCachedToPhysical(base);
    }

    u32 start = reinterpret_cast<u32>(base);
    u32 samples = 0;
    switch (format) {
    case AxVoice::FORMAT_ADPCM: {
        u32 nibbles = addr - start * 2;
        samples = nibbles % AX_ADPCM_NIBBLES_PER_FRAME + nibbles / AX_ADPCM_NIBBLES_PER_FRAME * AX_ADPCM_SAMPLES_PER_FRAME - 2;
        break;
    }
    case AxVoice::FORMAT_PCM8:
        samples = addr - start;
        break;
    case AxVoice::FORMAT_PCM16:
        samples = addr - start / 2;
        break;
    }
    return samples;
}
