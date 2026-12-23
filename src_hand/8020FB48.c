/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Returns a track of the stream, or NULL when the number is too large. */
extern "C" StrmPlayer::StrmTrack* nw4r_snd_StrmPlayer_GetPlayerTrack(StrmPlayer* self, int trackNo) {
    if (trackNo > StrmPlayer::STRM_TRACK_MAX - 1) {
        return NULL;
    }
    return &self->mTracks[trackNo];
}
