/* lib/libs/nw4r_snd_snd_voice_2__80211F68.c: nw4r_snd_Voice_SetVeVolume. Belongs to lib/libs/nw4r_snd_snd_voice_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80211F68 size 0xA4 likely: vtable 802A34BC, up to 4x2 AxVoices, dirty flags at +0xA2 */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r::snd;
using namespace nw4r::snd::detail;
using namespace nw4r;

/* Sets the volume curve for the next step: it goes from init to target. */
extern "C" void nw4r_snd_Voice_SetVeVolume(Voice* self, f32 target, f32 init) {
    target = ut::Clamp(target, 0.0f, 1.0f);
    init = ut::Clamp(init, 0.0f, 1.0f);

    /* never true, because init was limited to 0 to 1 just before */
    if (init < 0.0f) {
        if (target == self->mVeTargetVolume) {
            return;
        }

        self->mVeTargetVolume = target;
        self->mSyncFlag |= Voice::SYNC_AX_VE;
        return;
    }

    if (init == self->mVeInitVolume && target == self->mVeTargetVolume) {
        return;
    }

    self->mVeInitVolume = init;
    self->mVeTargetVolume = target;
    self->mSyncFlag |= Voice::SYNC_AX_VE;
}
