/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r::snd;
using namespace nw4r::snd::detail;
using namespace nw4r;

/* Sets the low-pass filter, limited to 0 to 1. At 1 the sound is not changed. */
extern "C" void nw4r_snd_Voice_SetLpfFreq(Voice* self, f32 freq) {
    freq = ut::Clamp(freq, 0.0f, 1.0f);

    if (freq == self->mLpfFreq) {
        return;
    }

    self->mLpfFreq = freq;
    self->mSyncFlag |= Voice::SYNC_AX_LPF;
}
