/* lib/libs/nw4r_snd_snd_strmsound__8021038C.c: nw4r_snd_StrmSound_UpdateParam. Belongs to lib/libs/nw4r_snd_snd_strmsound.c, kept apart because its declarations differ from its neighbours'. */
/* 8021038C size 0xE0 likely: vtable 802A3460, StrmPlayer at +0x100 */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Passes the values of the sound to its player, then the current volume of each track. */
extern "C" void nw4r_snd_StrmSound_UpdateParam(StrmSound* self) {
    nw4r_snd_BasicSound_UpdateParam(self);

    for (int i = 0; i < StrmPlayer::STRM_TRACK_MAX; i++) {
        if (self->mStrmPlayer.GetPlayerTrack(i) != NULL) {
            nw4r_snd_StrmPlayer_SetTrackVolume(&self->mStrmPlayer, 1 << i, self->trackLoudness_[i].GetValue());
        }
    }
}
