/* lib/libs/nw4r_snd_snd_strmplayer__8020F0E8.c: nw4r_snd_StrmPlayer_UpdateLoopAddress. Belongs to lib/libs/nw4r_snd_snd_strmplayer.c, kept apart because its declarations differ from its neighbours'. */
/* 8020F0E8 size 0x108 likely: vtable 802A33E8, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Sets the loop start and the loop end of all voices in the ring buffer. Both are counted in samples from the
 * start of the buffer. */
extern "C" void nw4r_snd_StrmPlayer_UpdateLoopAddress(StrmPlayer* self, u32 startSample, u32 endSample) {
    ut::LocalInterruptLock lock;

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
            StrmPlayer::StrmChannel* channel = self->ChannelOfTrack(self->mTracks[i], j);
            voice->SetLoopStart(j, channel->bufferAddress, startSample);
            voice->SetLoopEnd(j, channel->bufferAddress, endSample);
        }
        voice->SetLoopFlag(true);
    }
    lock.Unlock();
}
