/* lib/libs/nw4r_snd_snd_voice_2__8021218C.c: nw4r_snd_Voice_SetMainSend. Belongs to lib/libs/nw4r_snd_snd_voice_2.c, kept apart because its declarations differ from its neighbours'. */
/* 8021218C size 0x48 likely: vtable 802A34BC, up to 4x2 AxVoices, dirty flags at +0xA2 */
#include "wb/libs.h"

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
