/* lib/libs/nw4r_snd_snd_axvoice_4__801F7D58.c: nw4r_snd_AxVoice_SetVoiceType. Belongs to lib/libs/nw4r_snd_snd_axvoice_4.c, kept apart because its declarations differ from its neighbours'. */
/* 801F7D58 size 0x60 likely: wraps one AXVPB, object order, AX register writes */
#include "wb/libs.h"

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
