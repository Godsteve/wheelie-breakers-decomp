/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -sdata 0 -sdata2 0 */
extern "C" {
extern u32 __MIXSoundMode;

/* Chooses the speakers: 0 = mono, 1 = stereo, 2 = Dolby Pro Logic II.
   Channels take it over the next time their volumes are worked out. */
void HBMMIXSetSoundMode(u32 mode) {
    __MIXSoundMode = mode;
}
}
