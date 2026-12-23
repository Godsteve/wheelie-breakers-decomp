/* lib/libs/nw4r_snd_snd_voice_2__8021226C.c: nw4r_snd_Voice_SetRemoteSend. Belongs to lib/libs/nw4r_snd_snd_voice_2.c, kept apart because its declarations differ from its neighbours'. */
/* 8021226C size 0x50 likely: vtable 802A34BC, up to 4x2 AxVoices, dirty flags at +0xA2 */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r::snd;
using namespace nw4r::snd::detail;
using namespace nw4r;

/* Sets how much goes directly to the speaker of one Wii Remote. 0 means everything, -1 nothing. */
extern "C" void nw4r_snd_Voice_SetRemoteSend(Voice* self, int remote, f32 send) {
    send += 1.0f;
    send = ut::Clamp(send, 0.0f, 1.0f);

    if (send == self->mRemoteSend[remote]) {
        return;
    }

    self->mRemoteSend[remote] = send;
    self->mSyncFlag |= Voice::SYNC_AX_MIX;
}
