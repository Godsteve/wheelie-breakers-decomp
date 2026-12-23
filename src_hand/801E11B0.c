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
