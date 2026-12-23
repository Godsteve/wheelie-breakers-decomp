/* lib/libs/nw4r_snd_snd_strmplayer__8020EF58.c: nw4r_snd_StrmPlayer_UpdateBuffer. Belongs to lib/libs/nw4r_snd_snd_strmplayer.c, kept apart because its declarations differ from its neighbours'. */
/* 8020EF58 size 0x190 likely: vtable 802A33E8, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Follows the play position. Each time a block has been played, the next one is ordered from the disc. When
 * loading is too slow, the stream is paused until the data is there. */
extern "C" void nw4r_snd_StrmPlayer_UpdateBuffer(StrmPlayer* self) {
    if (!self->mStartedFlag) {
        return;
    }
    if (!self->mTracks[0].activeFlag) {
        return;
    }
    Voice* voice = self->mTracks[0].voice;
    if (voice == NULL) {
        return;
    }

    /* for example the disc was taken out: wait */
    if (StrmPlayer::IsDiskError(self->mFileStream)) {
        self->mLoadWaitFlag = true;
        self->UpdatePauseStatus();
    }

    if (!self->mPlayFinishFlag && !self->mNoRealtimeLoadFlag && !self->mLoadWaitFlag) {
        /* block that is playing now */
        int block = voice->GetCurrentPlayingSample() / self->mStrmInfo.blockSamples;
        while (self->mPlayingBufferBlockIndex != block) {
            /* too many blocks are still missing: wait for them */
            if (!self->mLoadWaitFlag && !self->mStrmDataLoadTaskList.IsEmpty() && self->mLoadTaskCount >= self->mBufferBlockCountBase - 2) {
                self->mLoadingDelayFlag = true;
                self->mLoadWaitFlag = true;
                self->UpdatePauseStatus();
                return;
            }
            self->UpdatePlayingBlockIndex();
            self->UpdateLoadingBlockIndex();
        }
    }
}
