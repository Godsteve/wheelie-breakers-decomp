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
