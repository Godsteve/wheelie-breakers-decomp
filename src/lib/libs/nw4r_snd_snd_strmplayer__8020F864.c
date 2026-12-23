/* lib/libs/nw4r_snd_snd_strmplayer__8020F864.c: nw4r_snd_StrmPlayer_UpdatePauseStatus. Belongs to lib/libs/nw4r_snd_snd_strmplayer.c, kept apart because its declarations differ from its neighbours'. */
/* 8020F864 size 0xB4 likely: vtable 802A33E8, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Pauses the voices when the game wants a pause or when data is missing, and lets them go on when neither is
 * true. */
extern "C" void nw4r_snd_StrmPlayer_UpdatePauseStatus(StrmPlayer* self) {
    ut::InterruptLock lock;

    bool pauseStatus = false;
    if (self->mPauseFlag) {
        pauseStatus = true;
    }
    if (self->mLoadWaitFlag) {
        pauseStatus = true;
    }
    /* only when something has changed */
    if (pauseStatus != self->mPauseStatus) {
        for (int i = 0; i < self->mTrackCount; i++) {
            if (self->mTracks[i].activeFlag && self->mTracks[i].voice != NULL) {
                self->mTracks[i].voice->Pause(pauseStatus);
            }
        }
        self->mPauseStatus = pauseStatus;
    }
    lock.Unlock();
}
