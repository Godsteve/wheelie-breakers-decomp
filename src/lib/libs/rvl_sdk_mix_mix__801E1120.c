/* lib/libs/rvl_sdk_mix_mix__801E1120.c: HBMAllocIndex. Belongs to lib/libs/rvl_sdk_mix_mix.c, kept apart because its declarations differ from its neighbours'. */
/* 801E1120 size 0x54 likely: finds free entry in 16 entry map */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -sdata 0 -sdata2 0 */
extern "C" {
extern s8 sIndex2IdTable[];        /* which voice uses a channel, -1 = none */
extern s8 sId2IndexTable[];        /* which channel belongs to a voice, -1 = none */

/* Not part of the function below. The compiler arranges the first function of a file differently from
   the later ones, and HBMAllocIndex is not the first one of the mixer, so something has to come before it. */
s32 GetChannelOfVoice(u32 voiceId) {
    return sId2IndexTable[voiceId];
}

/* Reserves the first free channel for a voice. Returns its number, or -1 if all are taken. */
s32 HBMAllocIndex(u32 voiceId) {
    for (s32 i = 0; i < 16; i++) {
        if (sIndex2IdTable[i] < 0) {
            sIndex2IdTable[i] = voiceId;
            sId2IndexTable[voiceId] = i;
            return i;
        }
    }
    return -1;
}
}
