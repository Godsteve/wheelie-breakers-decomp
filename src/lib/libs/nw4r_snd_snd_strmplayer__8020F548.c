/* lib/libs/nw4r_snd_snd_strmplayer__8020F548.c: nw4r_snd_StrmPlayer_SetLoopEndToZeroBuffer. Belongs to lib/libs/nw4r_snd_snd_strmplayer.c, kept apart because its declarations differ from its neighbours'. */
/* 8020F548 size 0xF0 guess: StopAtPoint / loop context for all voices */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Lets all voices stop at the end of the last block of data, which lies in block endBlock of the ring buffer.
 * After that they play silence. */
extern "C" void nw4r_snd_StrmPlayer_SetLoopEndToZeroBuffer(StrmPlayer* self, int endBlock) {
    {
        ut::InterruptLock lock;
        for (int i = 0; i < self->mTrackCount; i++) {
            StrmPlayer::StrmTrack& track = self->mTracks[i];
            if (!track.activeFlag) {
                continue;
            }
            Voice* voice = track.voice;
            if (voice == NULL) {
                continue;
            }
            for (int j = 0; j < track.info.channelCount; j++) {
                StrmPlayer::StrmChannel* channel = self->ChannelOfTrack(track, j);
                /* the last block is usually shorter than the others */
                voice->StopAtPoint(j, channel->bufferAddress, self->mStrmInfo.lastBlockSamples + endBlock * self->mStrmInfo.blockSamples);
            }
        }
        lock.Unlock();
    }
    self->mPlayFinishFlag = true;
}
