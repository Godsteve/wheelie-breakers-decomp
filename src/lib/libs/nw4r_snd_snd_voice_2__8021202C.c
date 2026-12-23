/* lib/libs/nw4r_snd_snd_voice_2__8021202C.c: nw4r_snd_Voice_SetPanMode. Belongs to lib/libs/nw4r_snd_snd_voice_2.c, kept apart because its declarations differ from its neighbours'. */
/* 8021202C size 0x20 likely: vtable 802A34BC, up to 4x2 AxVoices, dirty flags at +0xA2 */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r::snd;
using namespace nw4r::snd::detail;
using namespace nw4r;

/* Chooses how stereo sound data is placed between left and right. */
extern "C" void nw4r_snd_Voice_SetPanMode(Voice* self, PanMode mode) {
    if (mode == self->mPanMode) {
        return;
    }

    self->mPanMode = mode;
    self->mSyncFlag |= Voice::SYNC_AX_MIX;
}
