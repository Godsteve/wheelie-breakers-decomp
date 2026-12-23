/* lib/libs/nw4r_snd_snd_voice_2__80211DF8.c: nw4r_snd_Voice_Start. Belongs to lib/libs/nw4r_snd_snd_voice_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80211DF8 size 0x20 likely: vtable 802A34BC, up to 4x2 AxVoices, dirty flags at +0xA2 */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r::snd;
using namespace nw4r::snd::detail;
using namespace nw4r;

/* Marks the voice to start with the next update. */
extern "C" void nw4r_snd_Voice_Start(Voice* self) {
    self->mIsStarting = true;
    self->mIsPause = false;
    self->mSyncFlag |= Voice::SYNC_AX_SRC_INITIAL;
}
