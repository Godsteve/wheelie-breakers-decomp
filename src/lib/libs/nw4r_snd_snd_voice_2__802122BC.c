/* lib/libs/nw4r_snd_snd_voice_2__802122BC.c: nw4r_snd_Voice_SetRemoteFxSend. Belongs to lib/libs/nw4r_snd_snd_voice_2.c, kept apart because its declarations differ from its neighbours'. */
/* 802122BC size 0x4C likely: vtable 802A34BC, up to 4x2 AxVoices, dirty flags at +0xA2 */
#include "wb/libs.h"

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
