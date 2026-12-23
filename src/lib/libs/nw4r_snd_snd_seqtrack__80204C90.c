/* lib/libs/nw4r_snd_snd_seqtrack__80204C90.c: nw4r_snd_SeqTrack_FreeAllChannel. Belongs to lib/libs/nw4r_snd_snd_seqtrack.c, kept apart because its declarations differ from its neighbours'. */
/* 80204C90 size 0x6C likely: vtable 802A3268, object order */
#include "wb/libs.h"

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
