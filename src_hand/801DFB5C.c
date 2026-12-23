/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -sdata 0 -sdata2 0 */
struct HBMMIXChannel;

extern "C" {
extern HBMMIXChannel* __MIXChannel;
extern s32 lbl_8030B6A0;           /* 1 = the mixer is initialized */

/* Shuts the mixer down. The channels are a fixed array, so there is no memory to free. */
void HBMMIXQuit(void) {
    __MIXChannel = NULL;
    lbl_8030B6A0 = 0;
}
}
