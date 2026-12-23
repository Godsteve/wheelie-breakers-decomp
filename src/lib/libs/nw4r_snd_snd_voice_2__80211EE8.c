/* lib/libs/nw4r_snd_snd_voice_2__80211EE8.c: nw4r_snd_Voice_Pause. Belongs to lib/libs/nw4r_snd_snd_voice_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80211EE8 size 0x20 likely: vtable 802A34BC, up to 4x2 AxVoices, dirty flags at +0xA2 */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r::snd;
using namespace nw4r::snd::detail;
using namespace nw4r;

/* Pauses or continues the voice with the next update. */
extern "C" void nw4r_snd_Voice_Pause(Voice* self, bool flag) {
    if (self->mIsPause == flag) {
        return;
    }

    self->mIsPause = flag;
    self->mSyncFlag |= Voice::SYNC_AX_VOICE;
}
