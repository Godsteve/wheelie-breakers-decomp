/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Passes the voice type to the DSP voice. */
extern "C" void nw4r_snd_AxVoice_SetVoiceType(AxVoice* self, AxVoice::VoiceType type) {
    self->mVpb.SetVoiceType(type);
}
