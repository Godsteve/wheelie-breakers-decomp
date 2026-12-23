/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r::snd;
using namespace nw4r::snd::detail;
using namespace nw4r;

/* Sets the volume, limited to 0 to 1. The DSP gets it with the next update. */
extern "C" void nw4r_snd_Voice_SetVolume(Voice* self, f32 volume) {
    volume = ut::Clamp(volume, 0.0f, 1.0f);

    if (volume == self->mVolume) {
        return;
    }

    self->mVolume = volume;
    self->mSyncFlag |= Voice::SYNC_AX_VE;
}
