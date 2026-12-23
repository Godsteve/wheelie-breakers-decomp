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
