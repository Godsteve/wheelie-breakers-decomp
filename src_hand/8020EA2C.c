/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Update once for each audio frame. Stops the stream after errors, ends a waiting pause and passes the sound
 * values to the voices. */
extern "C" void nw4r_snd_StrmPlayer_Update(StrmPlayer* self) {
    if (!self->mActiveFlag) {
        return;
    }
    /* loading has failed */
    if (self->mTaskErrorFlag && !self->mTaskCancelFlag) {
        self->Stop();
        return;
    }
    if (self->mStartedFlag) {
        for (int i = 0; i < self->mTrackCount; i++) {
            StrmPlayer::StrmTrack& track = self->mTracks[i];
            /* a voice was taken away, so the stream cannot go on */
            if (track.activeFlag && track.voice == NULL) {
                self->Stop();
                return;
            }
        }
    }

    /* all ordered blocks are there and the disc is fine: play on */
    if (self->mLoadWaitFlag && self->mStrmDataLoadTaskList.IsEmpty() && !StrmPlayer::IsDiskError(self->mFileStream)) {
        self->mLoadWaitFlag = false;
        self->UpdatePauseStatus();
    }
    if (self->mLoadingDelayFlag) {
        self->mLoadingDelayFlag = false;
    }
    for (int i = 0; i < self->mTrackCount; i++) {
        self->UpdateVoiceParam(&self->mTracks[i]);
    }
}
