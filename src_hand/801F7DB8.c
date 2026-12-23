/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Switches the output to the Wii Remote speaker on or off for this voice. */
extern "C" void nw4r_snd_AxVoice_EnableRemote(AxVoice* self, bool enable) {
    self->mVpb.SetVoiceRmtOn(enable);
}
