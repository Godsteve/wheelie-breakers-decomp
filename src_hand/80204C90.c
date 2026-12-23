/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Gives up all channels of the track. They go on alone and no longer report to it. */
extern "C" void nw4r_snd_SeqTrack_FreeAllChannel(SeqTrack* self) {
    SoundThreadLock lock;

    for (Channel* channel = self->mChannelList; channel != NULL; channel = channel->GetNextTrackChannel()) {
        Channel::FreeChannel(channel);
    }
    self->mChannelList = NULL;
    lock.Unlock();
}
