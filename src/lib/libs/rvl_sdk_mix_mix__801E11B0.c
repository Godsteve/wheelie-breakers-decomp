/* lib/libs/rvl_sdk_mix_mix__801E11B0.c: HBMFreeIndexByKey. Belongs to lib/libs/rvl_sdk_mix_mix.c, kept apart because its declarations differ from its neighbours'. */
/* 801E11B0 size 0x2C likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -sdata 0 -sdata2 0 */
extern "C" {
extern s8 sIndex2IdTable[];        /* which voice uses a channel, -1 = none */
extern s8 sId2IndexTable[];        /* which channel belongs to a voice, -1 = none */

/* Gives a channel free, starting from the voice. Does nothing if the voice has no channel. */
void HBMFreeIndexByKey(u32 voiceId) {
    s32 index = sId2IndexTable[voiceId];

    if (index >= 0) {
        sId2IndexTable[voiceId] = -1;
        sIndex2IdTable[index] = -1;
    }
}
}
