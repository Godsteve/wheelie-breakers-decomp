/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r::snd;
using namespace nw4r::snd::detail;
using namespace nw4r;

/* Sets the volume on the TV, limited to 0 to 1. */
extern "C" void nw4r_snd_Voice_SetMainOutVolume(Voice* self, f32 volume) {
    volume = ut::Clamp(volume, 0.0f, 1.0f);

    if (volume == self->mMainOutVolume) {
        return;
    }

    self->mMainOutVolume = volume;
    self->mSyncFlag |= Voice::SYNC_AX_MIX;
}
