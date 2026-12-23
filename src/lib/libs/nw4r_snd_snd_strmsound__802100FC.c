/* lib/libs/nw4r_snd_snd_strmsound__802100FC.c: nw4r_snd_StrmSound_InitParam. Belongs to lib/libs/nw4r_snd_snd_strmsound.c, kept apart because its declarations differ from its neighbours'. */
/* 802100FC size 0x134 likely: vtable 802A3460, StrmPlayer at +0x100 */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Resets the sound before a new stream. Each track goes from silence to full volume within one frame. */
extern "C" void nw4r_snd_StrmSound_InitParam(StrmSound* self) {
    nw4r_snd_BasicSound_InitParam(self);

    for (int i = 0; i < StrmPlayer::STRM_TRACK_MAX; i++) {
        self->trackLoudness_[i].InitValue(0.0f);
        self->trackLoudness_[i].SetTarget(1.0f, 1);
    }
}
