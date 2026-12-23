/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Sets the volume of the chosen tracks. Each bit in trackFlags stands for one track. */
extern "C" void nw4r_snd_StrmPlayer_SetTrackVolume(StrmPlayer* self, u32 trackFlags, f32 volume) {
    ut::InterruptLock lock;

    for (int i = 0; i < self->mTrackCount && trackFlags != 0; trackFlags >>= 1, i++) {
        if (trackFlags & 1) {
            self->mTracks[i].volume = volume;
        }
    }
    lock.Unlock();
}
