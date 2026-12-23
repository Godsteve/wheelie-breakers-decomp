/* lib/libs/nw4r_snd_snd_voice_2__8021206C.c: nw4r_snd_Voice_SetPan. Belongs to lib/libs/nw4r_snd_snd_voice_2.c, kept apart because its declarations differ from its neighbours'. */
/* 8021206C size 0x20 likely: vtable 802A34BC, up to 4x2 AxVoices, dirty flags at +0xA2 */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r::snd;
using namespace nw4r::snd::detail;
using namespace nw4r;

/* Sets the position between left and right. */
extern "C" void nw4r_snd_Voice_SetPan(Voice* self, f32 pan) {
    if (pan == self->mPan) {
        return;
    }

    self->mPan = pan;
    self->mSyncFlag |= Voice::SYNC_AX_MIX;
}
