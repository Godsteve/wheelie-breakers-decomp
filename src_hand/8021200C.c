/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r::snd;
using namespace nw4r::snd::detail;
using namespace nw4r;

/* Sets the pitch factor. */
extern "C" void nw4r_snd_Voice_SetPitch(Voice* self, f32 pitch) {
    if (pitch == self->mPitch) {
        return;
    }

    self->mPitch = pitch;
    self->mSyncFlag |= Voice::SYNC_AX_SRC;
}
