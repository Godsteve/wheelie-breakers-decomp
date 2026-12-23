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
