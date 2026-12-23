/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r::snd;
using namespace nw4r::snd::detail;
using namespace nw4r;

/* Sets how much goes directly to the TV without effects. 0 means everything, -1 nothing. */
extern "C" void nw4r_snd_Voice_SetMainSend(Voice* self, f32 send) {
    send += 1.0f;
    send = ut::Clamp(send, 0.0f, 1.0f);

    if (send == self->mMainSend) {
        return;
    }

    self->mMainSend = send;
    self->mSyncFlag |= Voice::SYNC_AX_MIX;
}
