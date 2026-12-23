/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r::snd;
using namespace nw4r::snd::detail;
using namespace nw4r;

/* Sets how much goes to the effect output of one Wii Remote, limited to 0 to 1. */
extern "C" void nw4r_snd_Voice_SetRemoteFxSend(Voice* self, int remote, f32 send) {
    send = ut::Clamp(send, 0.0f, 1.0f);

    if (send == self->mRemoteFxSend[remote]) {
        return;
    }

    self->mRemoteFxSend[remote] = send;
    self->mSyncFlag |= Voice::SYNC_AX_MIX;
}
