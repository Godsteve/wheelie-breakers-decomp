/* lib/libs/nw4r_snd_snd_voice_2__802121D4.c: nw4r_snd_Voice_SetFxSend. Belongs to lib/libs/nw4r_snd_snd_voice_2.c, kept apart because its declarations differ from its neighbours'. */
/* 802121D4 size 0x4C likely: vtable 802A34BC, up to 4x2 AxVoices, dirty flags at +0xA2 */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r::snd;
using namespace nw4r::snd::detail;
using namespace nw4r;

/* Sets how much goes to one of the effect buses, limited to 0 to 1. */
extern "C" void nw4r_snd_Voice_SetFxSend(Voice* self, AuxBus bus, f32 send) {
    send = ut::Clamp(send, 0.0f, 1.0f);

    if (send == self->mFxSend[bus]) {
        return;
    }

    self->mFxSend[bus] = send;
    self->mSyncFlag |= Voice::SYNC_AX_MIX;
}
