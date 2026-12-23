/* lib/libs/nw4r_snd_snd_axvoice_4__801F7DB8.c: nw4r_snd_AxVoice_EnableRemote. Belongs to lib/libs/nw4r_snd_snd_axvoice_4.c, kept apart because its declarations differ from its neighbours'. */
/* 801F7DB8 size 0x60 likely: wraps one AXVPB, object order, AX register writes */
#include "wb/libs.h"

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
