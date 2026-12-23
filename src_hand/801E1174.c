/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -sdata 0 -sdata2 0 */
extern "C" {
extern s8 sId2IndexTable[];        /* which channel belongs to a voice, -1 = none */

/* Returns the channel of a voice, or -1 if it has none. */
s32 HBMGetIndex(u32 voiceId) {
    return sId2IndexTable[voiceId];
}
}
