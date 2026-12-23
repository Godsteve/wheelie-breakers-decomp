/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

extern "C" {
void __destroy_arr(void* block, void* destructor, u32 size, u32 count);
void* nw4r_snd_SoundPlayer_TmpList_dtor(void* self, int inCharge);
extern BasicSoundPlayerPrioList lbl_80377FB8[]; /* temporary lists for sorting by priority */
}
/* Destroys the lists used for sorting. Runs when the program ends. */
extern "C" void nw4r_snd_SoundPlayer_TmpListArray_atexit(void) {
    __destroy_arr(lbl_80377FB8, (void*)nw4r_snd_SoundPlayer_TmpList_dtor, sizeof(BasicSoundPlayerPrioList), BasicSound::PRIORITY_MAX + 1);
}
