/* lib/libs/nw4r_snd_snd_seqtrack__80204CFC.c: nw4r_snd_SeqTrack_ChannelCallbackFunc. Belongs to lib/libs/nw4r_snd_snd_seqtrack.c, kept apart because its declarations differ from its neighbours'. */
/* 80204CFC size 0xF8 likely: vtable 802A3268, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Called when a note of this track ends. Takes its channel out of the list of the track. */
extern "C" void nw4r_snd_SeqTrack_ChannelCallbackFunc(Channel* dropChannel, Channel::ChannelCallbackStatus status, u32 callbackArg) {
    SoundThreadLock lock;
    SeqTrack* self = reinterpret_cast<SeqTrack*>(callbackArg);

    switch (status) {
    /* the channel was stopped or has finished: it no longer reports to this track */
    case Channel::CALLBACK_STATUS_STOPPED:
    case Channel::CALLBACK_STATUS_FINISH:
        Channel::FreeChannel(dropChannel);
        break;
    default:
        break;
    }

    if (self->mPlayer != NULL) {
        self->mPlayer->ChannelCallback(dropChannel);
    }

    /* it is the first one in the list */
    if (self->mChannelList == dropChannel) {
        self->mChannelList = dropChannel->GetNextTrackChannel();
        lock.Unlock();
        return;
    }

    /* otherwise find the one before it */
    for (Channel* channel = self->mChannelList; channel->GetNextTrackChannel() != NULL; channel = channel->GetNextTrackChannel()) {
        if (channel->GetNextTrackChannel() == dropChannel) {
            channel->SetNextTrackChannel(dropChannel->GetNextTrackChannel());
            lock.Unlock();
            return;
        }
    }
    lock.Unlock();
}
