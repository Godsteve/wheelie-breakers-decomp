/* lib/libs/nw4r_snd_snd_axvoice_7__801F93D8.c: CalcOffsetAdpcmParam__Q44nw4r3snd6detail7AxVoiceFPUsPUsPUsUlPCvRCQ34nw4r3snd10AdpcmParam. Belongs to lib/libs/nw4r_snd_snd_axvoice_7.c, kept apart because its declarations differ from its neighbours'. */
/* 801F93D8 size 0x13C exact match: wraps one AXVPB, object order, AX register writes */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"

inline void* OSPhysicalToCached(u32 address) { return (void*)(address + 0x80000000); }
/* the SDK's own name of the structure, it is part of the names of the functions */
struct _AXPBADPCM : AXPBADPCM {};
namespace nw4r { namespace snd { namespace detail {
void DecodeDspAdpcm(_AXPBADPCM* adpcm, u8 nibble);
} } }
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Finds the ADPCM decoder state at a given sample by decoding everything before it. Needed to start a sound in
 * the middle. */
void AxVoice::CalcOffsetAdpcmParam(u16* predScale, u16* yn1, u16* yn2, ulong offset, const void* data, const AdpcmParam& param) {
    _AXPBADPCM adpcm;

    /* start with the state at the beginning of the sound */
    memcpy(adpcm.a, param.coef, sizeof(adpcm.a));
    adpcm.gain = param.gain;
    adpcm.pred_scale = param.pred_scale;
    adpcm.yn1 = param.yn1;
    adpcm.yn2 = param.yn2;

    /* addresses count half bytes, each one is a sample */
    u32 addr = GetDspAddressBySample(data, 0, FORMAT_ADPCM);
    u32 end = GetDspAddressBySample(data, offset, FORMAT_ADPCM);

    while (addr < end) {
        /* every ADPCM block starts with one byte of predictor and scale */
        if (addr % AX_ADPCM_NIBBLES_PER_FRAME == 0) {
            adpcm.pred_scale = *static_cast<u8*>(OSPhysicalToCached(addr / sizeof(u16)));
            addr += sizeof(u16);
        }
        u8 byte = *static_cast<u8*>(OSPhysicalToCached(addr / sizeof(u16)));
        u8 nibble;
        /* the upper half of a byte comes first */
        if (addr % sizeof(u16) != 0) {
            nibble = byte & 0x0F;
        } else {
            nibble = byte >> 4;
        }

        DecodeDspAdpcm(&adpcm, nibble);
        addr++;
    }
    *predScale = adpcm.pred_scale;
    *yn1 = adpcm.yn1;
    *yn2 = adpcm.yn2;
}
