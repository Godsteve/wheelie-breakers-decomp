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
