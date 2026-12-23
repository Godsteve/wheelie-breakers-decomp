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
