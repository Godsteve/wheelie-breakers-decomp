/* lib/libs/nw4r_snd_snd_voice_2__8021208C.c: nw4r_snd_Voice_SetSurroundPan. Belongs to lib/libs/nw4r_snd_snd_voice_2.c, kept apart because its declarations differ from its neighbours'. */
/* 8021208C size 0x20 likely: vtable 802A34BC, up to 4x2 AxVoices, dirty flags at +0xA2 */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r::snd;
using namespace nw4r::snd::detail;
using namespace nw4r;

/* Sets the position between front and back. */
extern "C" void nw4r_snd_Voice_SetSurroundPan(Voice* self, f32 pan) {
    if (pan == self->mSurroundPan) {
        return;
    }

    self->mSurroundPan = pan;
    self->mSyncFlag |= Voice::SYNC_AX_MIX;
}
