/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Fades the sound in over the given number of frames. A sound that is already being stopped is left alone. */
extern "C" void nw4r_snd_BasicSound_FadeIn(BasicSound* self, int frames) {
    if (self->mFadeOutFlag) {
        return;
    }

    /* only the missing part of the volume needs time */
    int fadeFrames = frames * (1.0f - self->mFadeVolume.GetValue());
    self->mFadeVolume.SetTarget(1.0f, fadeFrames);
}
